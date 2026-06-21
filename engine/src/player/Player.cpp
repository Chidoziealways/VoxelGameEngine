//
// Created by Hanzo on 5/6/2026.
//

module;
#include <cstdlib>
export module engine.player.Player;

#include "VoxelGameExports.h"
import engine.glm;
import engine.world.ILevel;
import engine.entity.LivingEntity;
import net.Buffer;
import engine.player.Inventory;
import engine.net.INetwork;

namespace player {
    export class VOXELGAME_API Player : public entity::LivingEntity {
    public:
        net::INetwork* network;
        net::NetTarget id;
        net::Buffer buffer;
        Inventory* inventory;
        Player(glm::vec3 pos, world::ILevel* level, net::INetwork* network) : entity::LivingEntity(resources::ResourceID::using_original_namespace("player"), 20, level), inventory(new Inventory()), network(network), id(std::rand()) {
            this->position.x = pos.x;
            this->position.y = pos.y;
            this->position.z = pos.z;
        }

        virtual ~Player() {
            delete inventory;
        }

        virtual void update() {

        }
        [[nodiscard]] world::ILevel* get_level() const {
            return (this->level);
        }

        virtual void move(glm::vec3 direction) {
            float speed = isSprinting ? 1.0f : 0.5f;
            this->position.x += direction.x * speed;
            this->position.y += direction.y * speed;
            this->position.z += direction.z * speed;
        }

    protected:
        bool isSprinting = false;
    };
}