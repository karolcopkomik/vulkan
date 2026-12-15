#pragma once 

#include "device.hpp"
#include "utils.hpp"

#define GLM_ENABLE_EXPERIMENTAL
#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtx/hash.hpp>
#include <vector>
#include <memory>
#include <unordered_map>

namespace vw
{
    class Model
    {
        public:

        struct Vertex
        {
            glm::vec3 pos;
            glm::vec3 color;
            glm::vec3 normal{};
            glm::vec2 uv{};

            static std::vector<VkVertexInputBindingDescription> getBindingDescriptions()
            {
                std::vector<VkVertexInputBindingDescription> bindingDescriptions(1);
                bindingDescriptions[0].binding = 0;
                bindingDescriptions[0].stride = sizeof(Vertex);
                bindingDescriptions[0].inputRate = VK_VERTEX_INPUT_RATE_VERTEX;

                return bindingDescriptions;
            }

            static std::vector<VkVertexInputAttributeDescription> getAttributeDescriptions()
            {
                std::vector<VkVertexInputAttributeDescription> attributeDescriptions(2);
                attributeDescriptions[0].binding = 0;
                attributeDescriptions[0].location = 0;
                attributeDescriptions[0].format = VK_FORMAT_R32G32B32_SFLOAT;
                attributeDescriptions[0].offset = offsetof(Vertex, pos);

                attributeDescriptions[1].binding = 0;
                attributeDescriptions[1].location = 1;
                attributeDescriptions[1].format = VK_FORMAT_R32G32B32_SFLOAT;
                attributeDescriptions[1].offset = offsetof(Vertex, color);

                return attributeDescriptions;
            }

            bool operator==(const Vertex &other) const
            {
                return pos == other.pos && color == other.color && normal == other.normal && uv == other.uv;
            };

        };


            struct Builder
            {
                std::vector<Vertex> vertices{};
                std::vector<uint32_t> indices{};

                void LoadModel(const std::string &fileName);

            };

            static std::unique_ptr<Model> creatModelFomeFile(Device &device, const std::string &filePath);
            


            void CreateVertexBuffers(const std::vector<Vertex>& vertices);
            void CreateIndexBuffers(const std::vector<uint32_t>& indices);

            Model(Device& device, const Model::Builder &builder);
            ~Model();
            Model(const Model&) = delete;
            Model& operator=(const Model&) = delete;

            void bind(VkCommandBuffer commandBuffer);
            void Draw(VkCommandBuffer commandBuffer);

        private:

            Device& device;
            VkBuffer vertexBuffer;
            VkDeviceMemory vertexBufferMemory;
            uint32_t vertexCount;

            bool hasIndexBuffer = false;
            VkBuffer indexBuffer;
            VkDeviceMemory indexBufferMemory;
            uint32_t indexCount;
    };
};

namespace std
{
    template<>
    struct hash<vw::Model::Vertex>
    {
        size_t operator()(const vw::Model::Vertex& vert) const
        {
            size_t seed = 0;
            vw::hashCombine(seed, vert.pos, vert.color, vert.normal, vert.uv);
            return seed;
        }
    };
}