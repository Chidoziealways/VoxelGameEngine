//
// Created by Hanzo on 5/23/2026.
//

export module mod.blocks;

import engine.registry.BlockRegistry;
import engine.block.Block;
import engine.resources.ResourceID;

namespace mod::blocks {
    export class ModBlocks {
        public:
        static inline block::Block* TEMP = nullptr;
        static void init() {
            TEMP = registry::BlockRegistry::registerBlock(
                "temp",
                [] {
                    return new block::Block(block::BlockProperties().set_id("temp").set_res_id(resources::ResourceID::using_path_and_namespace("temp", "temp")));
                }
            );
        }
    };
}