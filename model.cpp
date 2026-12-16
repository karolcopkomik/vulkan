#include "model.hpp"
#define TINYOBJLOADER_IMPLEMENTATION
#include "tiny_obj_loader.h"

namespace vw
{

    Model::Model(Device& device, const Model::Builder &builder) : device{device}
    {
        CreateVertexBuffers(builder.vertices);
        CreateIndexBuffers(builder.indices);

    }

    Model::~Model()
    {

    }

    void Model::CreateVertexBuffers(const std::vector<Vertex>& vertices)
    {
        vertexCount = static_cast<uint32_t>(vertices.size());
        assert(vertexCount >= 3 && "Vertex count must be at least 3");

        VkDeviceSize bufferSize = sizeof(vertices[0]) * vertexCount;

        uint32_t vertexSize = sizeof(vertices[0]);

        Buffer stagingBuffer{device,vertexSize,vertexCount,VK_BUFFER_USAGE_TRANSFER_SRC_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT};

        stagingBuffer.map();
        stagingBuffer.writeToBuffer((void *)vertices.data());

        vertexBuffer = std::make_unique<Buffer>(device,vertexSize,vertexCount,VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

        device.copyBuffer(stagingBuffer.getBuffer(), vertexBuffer->getBuffer(), bufferSize);

    }

    void Model::CreateIndexBuffers(const std::vector<uint32_t>& indices)
    {
        indexCount = static_cast<uint32_t>(indices.size());

        hasIndexBuffer = indexCount > 0;

        if(!hasIndexBuffer)return;

        assert(indexCount >= 3 && "Index count must be at least 3");

        VkDeviceSize bufferSize = sizeof(indices[0]) * indexCount;

        uint32_t indexSize = sizeof(indices[0]);

        Buffer stagingBuffer
        {
            device,
            indexSize,
            indexCount,
            VK_BUFFER_USAGE_TRANSFER_SRC_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT
        };

        stagingBuffer.map();
        stagingBuffer.writeToBuffer((void *) indices.data());

        indexBuffer = std::make_unique<Buffer>(device,indexSize,indexCount,VK_BUFFER_USAGE_INDEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

        device.copyBuffer(stagingBuffer.getBuffer(), indexBuffer->getBuffer(), bufferSize);

    }

    void Model::Draw(VkCommandBuffer commandBuffer)
    {
        if(hasIndexBuffer)
        {
            vkCmdDrawIndexed(commandBuffer, indexCount, 1, 0 , 0 , 0);
        }else
        {
            vkCmdDraw(commandBuffer, vertexCount, 1, 0, 0);
        }
    }

    void Model::bind(VkCommandBuffer commandBuffer)
    {
        VkBuffer buffers[] = {vertexBuffer->getBuffer()};
        VkDeviceSize offsets[] = {0};
        vkCmdBindVertexBuffers(commandBuffer, 0, 1, buffers, offsets);

        if(hasIndexBuffer)
        {
            vkCmdBindIndexBuffer(commandBuffer, indexBuffer->getBuffer(), 0, VK_INDEX_TYPE_UINT32);
        }
    }

    std::unique_ptr<Model> Model::creatModelFomeFile(Device &device, const std::string &filePath)
    {
        Builder builder{};
        builder.LoadModel(filePath);
        return std::make_unique<Model>(device,builder);
    };


    void Model::Builder::LoadModel(const std::string &fileName)
    {
        tinyobj::attrib_t attrib;
        std::vector<tinyobj::shape_t> shapes;
        std::vector<tinyobj::material_t> materials;
        std::string warn,err;

        if(!tinyobj::LoadObj(&attrib,&shapes,&materials, &err, fileName.c_str()))
        {
            throw std::runtime_error(err);
        }

        vertices.clear();
        indices.clear();

        std::unordered_map<Vertex, uint32_t> uniqueVertices{0};

        for (const auto &shape : shapes)
        {
            for(const auto &index : shape.mesh.indices)
            {
                Vertex vert{};

                if(index.vertex_index >= 0 )
                {
                    vert.pos = {
                        attrib.vertices[3*index.vertex_index + 0],
                        attrib.vertices[3*index.vertex_index + 1],
                        attrib.vertices[3*index.vertex_index + 2]
                    };

                    vert.color = {1.0f,1.0f,1.0f};

                }

                

                if(index.normal_index >= 0 )
                {
                    vert.normal = {
                        attrib.normals[3*index.normal_index + 0],
                        attrib.normals[3*index.normal_index + 1],
                        attrib.normals[3*index.normal_index + 2]
                    };
                }

                if(index.texcoord_index >= 0 )
                {
                    vert.uv = {
                        attrib.texcoords[2*index.texcoord_index + 0],
                        attrib.texcoords[2*index.texcoord_index + 1]
                    };
                }

                if(uniqueVertices.count(vert) == 0)
                {
                    uniqueVertices[vert] =static_cast<uint32_t>(vertices.size());
                    vertices.push_back(vert);
                }
                indices.push_back(uniqueVertices[vert]);

            }
        }

    };

};