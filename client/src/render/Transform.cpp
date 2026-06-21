//
// Created by Hanzo on 5/21/2026.
//

module;
#include <glm/glm.hpp>
export module vgclient.render.Transform;

namespace render {
    export struct Transform {
        glm::mat4 world;
        glm::mat4 view;
        glm::mat4 projection;
    };
}
