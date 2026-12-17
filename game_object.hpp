#pragma once

#include "model.hpp"

#include <memory>
#include <glm/gtc/matrix_transform.hpp>
#include<unordered_map>

namespace vw
{

    struct TransformComponent
    {
        glm::vec3 translation{};
        glm::vec3 scale{1.f,1.f, 1.f};
        glm::vec3 rotation;
        glm::mat4 mat4();
        glm::mat3 normalMatrix();
    };
    
    struct PoinLightComponent
    {
        float lightIntensity = 1.f;

    };
    

    class GameObject
    {

        public:

        using id_t = unsigned int;
        using Map = std::unordered_map<id_t, GameObject>;

        std::unique_ptr<PoinLightComponent> pointLight = nullptr;
        
        static GameObject creatGameObject()
        {
            static id_t current_id = 0;
            return GameObject(current_id++);
        };

        static GameObject makePointLight(float intens=10, float radius = 0.1f, glm::vec3 color = glm::vec3(1.f));

        GameObject(const GameObject &) = delete;
        GameObject &operator=(const GameObject &) = delete;
        GameObject(GameObject &&) = default;
        GameObject &operator=(GameObject &&) = default;

        id_t getId(){return id;};

        TransformComponent transform{};

        GameObject(id_t objId) :id{objId}{};

        id_t id;

        std::shared_ptr<Model> model{};
        glm::vec3 color{};

    };
};