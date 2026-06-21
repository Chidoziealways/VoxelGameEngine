//
// Created by Hanzo on 5/19/2026.
//

module;
export module engine.entity.Entity;
#include "VoxelGameExports.h"
import engine.glm;
import std.compat;
import engine.AABB;
import engine.world.ILevel;
export import engine.resources.ResourceID;

using namespace resources;

namespace entity {
    export class VOXELGAME_API Entity {
    public:
        glm::vec3 position {};
        std::string strId;
        uint16_t intId;
        ResourceID id = ResourceID::using_original_namespace("air");
        float width = 0.6f;
        float height = 1.8f;
        const glm::vec3 &get_position() const {
            return this->position;
        }

        virtual void tick(float delta_time) {
            /*// gravity
            velocity.y -= 20.0f * delta_time;

            auto next_pos = position;

            // apply movement
            next_pos.x += velocity.x * delta_time;
            next_pos.y += velocity.y * delta_time;
            next_pos.z += velocity.z * delta_time;

            // build AABB for NEXT position (IMPORTANT)
            AABB box = get_aabb(next_pos);

            int minX = (int)floor(box.min.x);
            int minY = (int)floor(box.min.y);
            int minZ = (int)floor(box.min.z);

            int maxX = (int)floor(box.max.x);
            int maxY = (int)floor(box.max.y);
            int maxZ = (int)floor(box.max.z);

            grounded = false;

            // check all overlapping blocks (not just one)
            for (int x = minX; x <= maxX; x++) {
                for (int y = minY; y <= maxY; y++) {
                    for (int z = minZ; z <= maxZ; z++) {

                        if (level->get_block(x, y, z) != 0) {

                            // SIMPLE Y resolution (landing case)
                            if (velocity.y < 0) {
                                velocity.y = 0.0f;
                                grounded = true;

                                next_pos.y = y + 1.0f;
                            }
                        }
                    }
                }
            }

            position = next_pos;*/
        }

        Entity(ResourceID id, world::ILevel* level) : id(id), level(level) {

        }

        virtual ~Entity() {

        }

        AABB get_aabb(glm::vec3 position) const {
            AABB box;
            float halfw = width * 0.5f;
            box.min = {
                position.x - halfw,
                position.y,
                position.z - halfw
            };

            box.max = {
                position.x + halfw,
                position.y + height,
                position.z + halfw
            };
            return box;
        }

    protected:
        glm::vec3 direction {};
        glm::vec3 velocity {};
        world::ILevel* level;
        bool grounded = false;
    };
}
