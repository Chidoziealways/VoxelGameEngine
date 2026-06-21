//
// Created by Hanzo on 4/8/2026.
//

module;
#include <glm/glm.hpp>
#include "TextureManager.hpp"
export module vgclient.world.WorldModelGenerator;

import vgclient.world.RenderChunk;
import engine.block.Block;
import world.WorldVertex;
import engine.Side;
#include "Blocks.hpp"

namespace world {
    export class WorldModelGenerator {
    public:
        static void processChunk(world::RenderChunk* chunk, std::vector<WorldVertex>& worldVertices, std::vector<uint32_t>& indices) {
            block::Block* mask[4096];
            bool done[4096] = {};

            block::Block* block;

            glm::ivec3 pos;
            int y, z;
            int w = 0, h = 0;
            int sum;
            int i, j;
            int k;
            int q;
            bool donea;

            for (i = 0; i < 4096; i++) {
                /*instance = chunk->getBlock(i);
    
                if (instance == nullptr) mask[i] = block::Blocks::AIR;
                else if (!instance->visible) mask[i] = block::Blocks::AIR;
                else mask[i] = instance->block;*/
                auto id = chunk->blocks[i];
                block = block::Blocks::getBlock(id);
                if (block == nullptr || block == block::Blocks::AIR) mask[i] = block::Blocks::AIR;
                else mask[i] = block;
            }
            for (i = 0; i < 6; i++) {
                for (j = 0; j < 4096; j++) {
                    /*instance = chunk->getBlock(j);
                    if (mask[j] == block::Blocks::AIR) done[j] = true;
                    else if (instance->isVisible(i) == false) done[j] = true;
                    else done[j] = false;*/
                    auto id = chunk->blocks[j];
                    block = block::Blocks::getBlock(id);
                    if (mask[j] == block::Blocks::AIR) done[j] = true;
                    else done[j] = false;
                }
                for (pos.y = 0; pos.y < 16; pos.y++) {
                    y = pos.y << 8;
                    for (pos.z = 0; pos.z < 16; pos.z++) {
                        z = (pos.z << 4) + y;
                        for (pos.x = 0; pos.x < 16; pos.x++) {
                            sum = pos.x + z;
                            if (done[sum]) continue;
                            block = mask[sum];

                            donea = false;
                            if (i == Top || i == Bottom) {
                                for (w = 0; w < 15 - pos.x && mask[sum + 1 + w] == block && !done[sum + 1 + w]; w++) {}
                                for (h = 0; h < 15 - pos.z; h++) {
                                    q = sum + 16 + (h << 4);
                                    for (k = 0; k <= w; k++) {
                                        if (mask[q+k] != block) {
                                            donea = true;
                                            break;
                                        }
                                    }

                                    if (donea) break;

                                    w = std::min(w, 15 - pos.x);
                                    h = std::min(h, 15 - pos.z);

                                    for (j = 0; j <= h; j++) {
                                        q = sum + (j << 4);
                                        for (k = 0; k <= w; k++) {}
                                    }
                                }
                            } else if (i == Front || i == Back) {
                                for (w = 0; w < 15 - pos.x && mask[sum + 1 + w] == block && !done[sum + 1 + w]; w++) {}
                                for (h = 0; h < 15 - pos.y; h++) {
                                    q = sum + 256 + (h << 8);
                                    for (k = 0; k <= w; k++) {
                                        if (mask[q + k] != block) {
                                            donea = true;
                                            break;
                                        }
                                    }

                                    if (donea) break;
                                }

                                w = std::min(w, 15 - pos.x);
                                h = std::min(h, 15 - pos.y);

                                for (j = 0; j <= h; j++) {
                                    q = sum + (j << 8);
                                    for (k = 0; k <= w; k++) {

                                    }
                                }
                            } else if (i == Left || i == Right) {
                                for (w = 0; w < 15 - pos.z && mask[sum + 16 + (w << 4)] == block && !done[sum + 16 + (w << 4)]; w++) {}

                                for (h = 0; h < 15 - pos.y; h++) {
                                    q = sum + 256 + (h << 8);
                                    for (k = 0; k <= w; k++) {
                                        if (mask[q+k] != block) {
                                            donea = true;
                                            break;
                                        }
                                    }

                                    if (donea) break;
                                }

                                w = std::min(w, 15 - pos.x);
                                h = std::min(h, 15 - pos.y);

                                for (j = 0; j <= h; j++) {
                                    q = sum + ( j << 8);
                                }
                            }

                            if (block == nullptr || !block->properties.is_solid) continue;
                            int texId = textures::TextureManager::get_block(block->properties.get_res_id());
                            addVertices(i, pos, glm::vec4 {1.0f, 1.0f, 1.0f, 1.0f}, texId, worldVertices, w, h, indices);
                        }
                    }
                }
            }
        }

        static inline glm::vec3 normals[] = {
            {0.0f,1.0f,0.0f},
            {0.0f,-1.0f,0.0f},
            {0.0f,0.0f,-1.0f},
            {0.0f,0.0f,1.0f},
            {-1.0f,0.0f,0.0f},
            {1.0f,0.0f,0.0f}
        };
        
    private:
        static void addVertices(int side, glm::ivec3 pos, glm::vec4 color, int texID, std::vector<WorldVertex> &vertices, int w, int h, std::vector<uint32_t>& indices) {
            glm::vec2 uv0(0.0f,0.0f);
            glm::vec2 uv1(1.0f + w,0.0f);
            glm::vec2 uv2(1.0f + w,1.0f + h);
            glm::vec2 uv3(0.0f,1.0f + h);

            switch (side) {
                case Top:
                    vertices.emplace_back(WorldVertex(glm::vec3(pos.x, pos.y + 1.0f, pos.z), color, normals[side], uv0, texID));
                    vertices.emplace_back(WorldVertex(glm::vec3(pos.x, pos.y + 1.0f, pos.z + 1.0f +h), color, normals[side], uv3, texID));
                    vertices.emplace_back(WorldVertex(glm::vec3(pos.x + 1.0f + w, pos.y + 1.0f, pos.z + 1.0f + h), color, normals[side], uv2, texID));
                    vertices.emplace_back(WorldVertex(glm::vec3(pos.x + 1.0f + w, pos.y + 1.0f, pos.z), color, normals[side], uv1, texID));
                    break;
                case Bottom:
                    vertices.emplace_back(WorldVertex(glm::vec3(pos.x, pos.y, pos.z), color, normals[side], uv0, texID));
                    vertices.emplace_back(WorldVertex(glm::vec3(pos.x + 1.0f + w, pos.y, pos.z), color, normals[side], uv1, texID));
                    vertices.emplace_back(WorldVertex(glm::vec3(pos.x + 1.0f + w, pos.y, pos.z + 1.0f + h), color, normals[side], uv2, texID));
                    vertices.emplace_back(WorldVertex(glm::vec3(pos.x, pos.y, pos.z + 1.0f + h), color, normals[side], uv3, texID));
                    break;
                case Front:
                    vertices.emplace_back(WorldVertex(glm::vec3(pos.x + 1.0f + w, pos.y + 1.0f + h, pos.z), color, normals[side], uv2, texID));
                    vertices.emplace_back(WorldVertex(glm::vec3(pos.x + 1.0f + w, pos.y + 1.0f, pos.z), color, normals[side], uv1, texID));
                    vertices.emplace_back(WorldVertex(glm::vec3(pos.x, pos.y, pos.z), color, normals[side], uv0, texID));
                    vertices.emplace_back(WorldVertex(glm::vec3(pos.x, pos.y + 1.0f + h, pos.z), color, normals[side], uv3, texID));
                    break;
                case Back:
                    vertices.emplace_back(WorldVertex(glm::vec3(pos.x + 1.0f + w, pos.y + 1.0f + h, pos.z + 1.0f), color, normals[side], uv2, texID));
                    vertices.emplace_back(WorldVertex(glm::vec3(pos.x, pos.y + 1.0f + h, pos.z + 1.0f), color, normals[side], uv3, texID));
                    vertices.emplace_back(WorldVertex(glm::vec3(pos.x, pos.y, pos.z + 1.0f), color, normals[side], uv0, texID));
                    vertices.emplace_back(WorldVertex(glm::vec3(pos.x + 1.0f + w, pos.y, pos.z + 1.0f), color, normals[side], uv1, texID));
                    break;
                case Left:
                    vertices.emplace_back(WorldVertex(glm::vec3(pos.x, pos.y + 1.0f + h, pos.z + 1.0f + w), color, normals[side], uv2, texID));
                    vertices.emplace_back(WorldVertex(glm::vec3(pos.x, pos.y + 1.0f + h, pos.z), color, normals[side], uv3, texID));
                    vertices.emplace_back(WorldVertex(glm::vec3(pos.x, pos.y, pos.z), color, normals[side], uv0, texID));
                    vertices.emplace_back(WorldVertex(glm::vec3(pos.x, pos.y, pos.z + 1.0f + w), color, normals[side], uv1, texID));
                    break;
                case Right:
                    vertices.emplace_back(WorldVertex(glm::vec3(pos.x + 1.0f, pos.y + 1.0f + h, pos.z + 1.0f + w), color, normals[side], uv2, texID));
                    vertices.emplace_back(WorldVertex(glm::vec3(pos.x + 1.0f, pos.y, pos.z + 1.0f + w), color, normals[side], uv1, texID));
                    vertices.emplace_back(WorldVertex(glm::vec3(pos.x + 1.0f, pos.y, pos.z), color, normals[side], uv0, texID));
                    vertices.emplace_back(WorldVertex(glm::vec3(pos.x + 1.0f, pos.y + 1.0f + h, pos.z), color, normals[side], uv3, texID));
                    break;
            }

            indices.push_back(vertices.size() - 4);
            indices.push_back(vertices.size() - 3);
            indices.push_back(vertices.size() - 2);

            indices.push_back(vertices.size() - 2);
            indices.push_back(vertices.size() - 1);
            indices.push_back(vertices.size() - 4);
        }
    };
}
