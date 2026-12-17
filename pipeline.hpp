#pragma once

#include "Window.hpp"
#include <fstream>
#include <stdexcept>
#include "device.hpp"

namespace vw
{
    struct PipelineConfigInfo {


    PipelineConfigInfo() = default;
    PipelineConfigInfo(const PipelineConfigInfo&) = delete;
    PipelineConfigInfo& operator=(const PipelineConfigInfo&) = delete;
    PipelineConfigInfo(PipelineConfigInfo&&) noexcept = default;
    PipelineConfigInfo& operator=(PipelineConfigInfo&&) noexcept = default;

  VkPipelineInputAssemblyStateCreateInfo inputAssemblyInfo;
  VkPipelineRasterizationStateCreateInfo rasterizationInfo;
  VkPipelineMultisampleStateCreateInfo multisampleInfo;
  VkPipelineColorBlendAttachmentState colorBlendAttachment;
  VkPipelineColorBlendStateCreateInfo colorBlendInfo;
  VkPipelineDepthStencilStateCreateInfo depthStencilInfo;
  std::vector<VkDynamicState> dynamicStateEnables;
  VkPipelineDynamicStateCreateInfo dynamicStateInfo;
  VkPipelineLayout pipelineLayout = nullptr;
  VkRenderPass renderPass = nullptr;
  uint32_t subpass = 0;
};

    class Pipeline
    {
        public:
            Pipeline(Device* device, std::string vertShaderPath, std::string fragShaderPath, const PipelineConfigInfo& configInfo);
            ~Pipeline();

            Pipeline(const Pipeline&) = delete;
            Pipeline& operator=(const Pipeline&) = delete;

            static PipelineConfigInfo defaultPipelineConfigInfo();
            static void EnableAlphaBlending(PipelineConfigInfo& configInfo);

            void bind(VkCommandBuffer commandBuffer);

        private:
            static std::vector<char> readFile(const std::string& filename);
            void CreateGraphicsPipeline(std::string vertShaderPath, std::string fragShaderPath, const PipelineConfigInfo& configInfo);

            void createShaderModule(const std::vector<char>& code, VkShaderModule* shaderModule);

            Device* device;
            VkPipeline graphicsPipeline;
            VkShaderModule vertShaderModule;
            VkShaderModule fragShaderModule;
    };
};