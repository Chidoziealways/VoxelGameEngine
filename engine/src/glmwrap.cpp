//
// Created by Hanzo on 5/27/2026.
//
module;
#define GLM_FORCE_LEFT_HANDED
#include <glm/glm.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/vec2.hpp>
#include <glm/mat4x4.hpp>
#include <glm/gtc/matrix_transform.hpp>
export module engine.glm;

export namespace glm {
    using ::glm::vec3;
    using ::glm::vec4;
    using ::glm::vec2;
    using ::glm::ivec3;
    using ::glm::ivec2;
    using ::glm::ivec4;
    using ::glm::mat4;
    using ::glm::translate;
    using ::glm::rotate;
    using ::glm::scale;
    using ::glm::normalize;
}