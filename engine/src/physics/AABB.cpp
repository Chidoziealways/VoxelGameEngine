//
// Created by Hanzo on 5/26/2026.
//


module;
#include <glm/vec3.hpp>
export module engine.AABB;

export struct AABB {
    glm::vec3 min;
    glm::vec3 max;
};