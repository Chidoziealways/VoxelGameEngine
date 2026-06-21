//
// Created by Hanzo on 6/21/2026.
//
module;
#include <glm/glm.hpp>
export module engine.item.BlockItem;

#include "VoxelGameExports.h"

import std;
import engine.item.Item;
import engine.block.Block;
import engine.player.interact.InteractionResult;
import engine.world.Level;
import engine.player.Player;
import engine;
import engine.world.BlockPos;

namespace item {
    export class VOXELGAME_API BlockItem : public Item {
        block::Block* block;
    public:
        BlockItem(ItemProperties props, block::Block* block) : Item(props), block(block) {

        }

        player::interact::InteractionResult use(world::Level *level, player::Player *player) override {
            if (!level->isClient()) {
                auto hit = raycast(player->position, {0.0f, 0.0f, 1.0f}, 5.0f, level);
                auto pos = world::BlockPos {hit.x,hit.y,hit.z};
                auto place_pos = world::BlockPos {pos.x + hit.nx, pos.y + hit.ny + pos.z + hit.nz};
                level->set_block(place_pos.x, place_pos.y, place_pos.z, this->block->intId);
            }
            return player::interact::InteractionResult::SUCCESS;
        }
    };
}