-include .env

BUILD_DIR ?= build
CMAKE ?= cmake
CMAKE_GENERATOR ?= Ninja
CMAKE_BUILD_TYPE ?= Release
GLSLANG_VALIDATOR ?= glslangValidator

SHADER_SOURCES := $(wildcard shaders/*.vert shaders/*.frag)
SHADER_BINARIES := $(addsuffix .spv,$(SHADER_SOURCES))

.PHONY: all configure build shaders run clean

all: build

configure:
	$(CMAKE) -S . -B "$(BUILD_DIR)" -G "$(CMAKE_GENERATOR)" -DCMAKE_BUILD_TYPE="$(CMAKE_BUILD_TYPE)"

build: shaders configure
	$(CMAKE) --build "$(BUILD_DIR)"

shaders: $(SHADER_BINARIES)

shaders/%.spv: shaders/%
	$(GLSLANG_VALIDATOR) -V --target-env vulkan1.0 -o "$@" "$<"

run: build
	./$(BUILD_DIR)/VulkanProject.exe

clean:
	$(CMAKE) -E rm -rf "$(BUILD_DIR)"
