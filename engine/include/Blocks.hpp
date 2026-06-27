//
// Created by Hanzo on 4/7/2026.
//

//export module engine.block.Blocks;
//#include "VoxelGameExports.h"
#pragma once
import engine.registry.BlockRegistry;
import engine.block.Block;
import std.compat;
import engine.resources.ResourceID;

using namespace registry;

namespace block {
    /**
     * Global Static Registry of & for all core-blocks
     */
    class Blocks {
    public:
        static inline Block* AIR = nullptr;
        static inline Block* GRASS = nullptr;
        static inline Block* DIRT = nullptr;
        static inline Block* STONE = nullptr;
        static inline void init() {
            AIR = BlockRegistry::registerBlock("air", [] {
                return new Block(
                    BlockProperties()
                    .set_id("air")
                    .set_res_id(resources::ResourceID::using_original_namespace("air"))
                    .set_is_solid(false)
                    );
            });
            GRASS = BlockRegistry::registerBlock("grass", [] {
                return new Block(
                    BlockProperties()
                    .set_id("grass")
                    .set_res_id(resources::ResourceID::using_original_namespace("grass"))
                    );
            });
            DIRT = BlockRegistry::registerBlock("dirt", [] {
                return new Block(
                    BlockProperties()
                    .set_id("dirt")
                    .set_res_id(resources::ResourceID::using_original_namespace("dirt"))
                    );
            });
            STONE = BlockRegistry::registerBlock("stone", [] {
                return new Block(
                    BlockProperties()
                    .set_id("stone")
                    .set_res_id(resources::ResourceID::using_original_namespace("stone"))
                    );
            });
        }
        static inline Block* getBlock(uint16_t id) {
            return BlockRegistry::getBlock(id);
        }
        static inline Block* getBlock(const std::string& id) {
            return BlockRegistry::getBlock(id);
        }
        static inline void clear() {

        }
    };
}
