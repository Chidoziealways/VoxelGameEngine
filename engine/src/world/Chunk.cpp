//
// Created by Hanzo on 4/7/2026.
//
module;
export module engine.world.Chunk;

#include "VoxelGameExports.h"
#include "Blocks.hpp"

import engine.block.Block;
import engine.world.ChunkPos;
import engine.world.BlockPos;
import engine.world.Level;
import std.compat;

namespace world {
    export class VOXELGAME_API Chunk {
    public:
        ChunkPos pos;
        uint16_t blocks[4096] = {0};
        bool dirty;
        Chunk(ChunkPos pos) : pos(pos) {}
        Chunk(int x, int y, int z) : pos({x, y, z}) {}

        block::Block* getBlock(int i) {
            return block::Blocks::getBlock(blocks[i]);
        }

        block::Block* getBlock(BlockPos pos) {
            if (pos.x < 0 || pos.x > 15 || pos.y < 0 || pos.y > 15 || pos.z < 0 || pos.z > 15) return nullptr;
            return block::Blocks::getBlock(blocks[pos.x + (pos.z << 4) + (pos.y << 8)]);
        }

        void setBlock(BlockPos pos, block::Block* block, Level* level, bool matters) {
            if (block->can_exist(pos, level) || !matters) {
                blocks[pos.x + (pos.z << 4) + (pos.y << 8)] = block->intId;
                block->check(pos, level);
            }
            //updateBlockVisibility(pos);
        }

        /*void Chunk::updateBlockVisibility(XMINT3 pos) {
            /*auto block = getBlock(pos);

            auto top = getBlock(pos + XMINT3{0,1,0});
            auto bot = getBlock(pos - XMINT3{0,1,0});
            auto front = getBlock(pos - XMINT3{0,0,1});
            auto back = getBlock(pos + XMINT3{0,0,1});
            auto left = getBlock(pos - XMINT3{1,0,0});
            auto right = getBlock(pos + XMINT3{1,0,0});

            if (block == nullptr) {
                if (top != nullptr) top->setVisibility(Bottom, true);
                if (bot != nullptr) bot->setVisibility(Top, true);
                if (front != nullptr) front->setVisibility(Back, true);
                if (back != nullptr) back->setVisibility(Front, true);
                if (left != nullptr) left->setVisibility(Right, true);
                if (right != nullptr) right->setVisibility(Left, true);
                return;
            }

            bool sides[6];

            if (top == nullptr) {
                sides[Top] = true;
            } else {
                sides[Top] = false;
                top->setVisibility(Bottom, false);
            }
            if (bot == nullptr) {
                sides[Bottom] = true;
            } else {
                sides[Bottom] = false;
                bot->setVisibility(Top, false);
            }
            if (front == nullptr) {
                sides[Front] = true;
            } else {
                sides[Front] = false;
                front->setVisibility(Back, false);
            }
            if (back == nullptr) {
                sides[Back] = true;
            } else {
                sides[Back] = false;
                back->setVisibility(Front, false);
            }
            if (left == nullptr) {
                sides[Left] = true;
            } else {
                sides[Left] = false;
                left->setVisibility(Right, false);
            }
            if (right == nullptr) {
                sides[Right] = true;
            } else {
                sides[Right] = false;
                right->setVisibility(Left, false);
            }

            for (int i = 0; i < 6; ++i) {
                block->visibility[i] = sides[i];
            }
        }*/
    };
}
