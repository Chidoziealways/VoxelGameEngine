//
// Created by Hanzo on 4/6/2026.
//

module;
#include <glm/glm.hpp>
export module Vertex;

export struct Vertex {
    glm::vec3 position;
    glm::vec4 normal;
    glm::vec2 uv;
};