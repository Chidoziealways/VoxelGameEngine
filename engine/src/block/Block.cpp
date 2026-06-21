//
// Created by Hanzo on 4/9/2026.
//

export module engine.block.Block;
#include "VoxelGameExports.h"
import std.compat;
import engine.player.interact.InteractionResult;
import engine.world.Level;
import engine.world.BlockPos;
import engine.resources.ResourceID;
import engine.player.Player;

namespace block {
    export class VOXELGAME_API BlockProperties {
        std::string id;
        resources::ResourceID res_id = resources::ResourceID::using_original_namespace("air");
    public:
        bool is_solid = true;
        bool has_item = true;
        BlockProperties() {}
        ~BlockProperties() {
        }
        std::string& get_id() {
            return id;
        }
        resources::ResourceID& get_res_id() {
            return res_id;
        }
        bool solid() {
            return is_solid;
        }
        BlockProperties& set_id(std::string id) {
            this->id = id;
            return *this;
        }
        BlockProperties& set_res_id(resources::ResourceID res_id) {
            this->res_id = res_id;
            return *this;
        }
        BlockProperties& set_is_solid(bool is) {
            this->is_solid = is;
            return *this;
        }
        BlockProperties& set_has_item(bool has) {
            this->has_item = has;
            return *this;
        }
    };

    export class VOXELGAME_API Block {
    public:
        uint16_t intId;
        BlockProperties properties;
        Block(BlockProperties properties) : properties(properties) {}
        virtual ~Block() {}
        virtual player::interact::InteractionResult use(world::Level* level, world::BlockPos& pos, player::Player* player) {
            std::cout << "Block Used at: " << pos.x << ", " << pos.y << ", " << pos.z << std::endl;
            return player::interact::InteractionResult::SUCCESS;
        }
        virtual bool can_exist(world::BlockPos& pos, world::Level* level) {
            if (level->get_block(pos.x, pos.y-1, pos.z) != 0) return true;
            for (int x = 1; x < 4; x++) {
                for (int z = 1; z < 4; z++) {
                    if (level->get_block(pos.x-x, pos.y, pos.z-z) != 0) return true;
                }
            }
            return false;
        }
        virtual void check(world::BlockPos& pos, world::Level* level) {
            if (level->get_block(pos.x, pos.y-1, pos.z) == 0) {
                level->set_block(pos.x, pos.y, pos.z, 0);
                return;
            }
            for (int x = 1; x < 4; x++) {
                for (int z = 1; z < 4; z++) {
                    if (level->get_block(pos.x-x, pos.y, pos.z-z) == 0) {
                        level->set_block(pos.x, pos.y, pos.z, 0);
                        return;
                    }
                }
            }
        }
    };
}
