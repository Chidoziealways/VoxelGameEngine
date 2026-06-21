//
// Created by Hanzo on 4/7/2026.
//

module;
#include <glm/glm.hpp>
export module world.WorldVertex;

#include "VoxelGameExports.h"

export namespace world {
    struct VOXELGAME_API WorldVertex {
        glm::vec3 pos;
        glm::vec4 color;
        glm::vec3 normal;
        glm::vec2 uv;
        int texID;

        WorldVertex(glm::vec3 pos, glm::vec4 color, glm::vec3 normal, glm::vec2 uv, int texID) : pos(pos), color(color), normal(normal), uv(uv), texID(texID) {}
    };
}