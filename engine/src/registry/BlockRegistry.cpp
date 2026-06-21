//
// Created by Hanzo on 5/26/2026.
//

export module engine.registry.BlockRegistry;
#include "VoxelGameExports.h"
import engine.block.Block;
import std.compat;
import engine.registry.Registry;
import engine.registry.ItemRegistry;
import engine.item.BlockItem;
import engine.item.Item;
import engine.resources.ResourceID;

namespace registry {
    export class VOXELGAME_API BlockRegistry {
    public:
        static Registry<block::Block>& registry() {
            static Registry<block::Block> instance;
            return instance;
        }
        template<typename Factory>
        static block::Block* registerBlock(const std::string& id, Factory factory) {
            auto block = registry().registerObject(id, factory, [](block::Block* block, uint16_t id) {
                block->intId = id;
            });
            if (block.properties.has_item) {
                ItemRegistry::register_item(id, [block, id] {
                    return new item::BlockItem(item::ItemProperties()
                    .set_id(resources::ResourceID::using_original_namespace(id), block)
                });
            }
            return block;
        }
        static inline block::Block* getBlock(uint16_t id) {
            auto& vec = registry().idRegistry();
            if (id >= vec.size()) return nullptr;
            return vec[id];
        }
        static inline block::Block* getBlock(const std::string& id) {
            auto& re = registry().registry();
            auto it = re.find(id);
            if (it == re.end()) return nullptr;
            return it->second.get();
        }
    };
}
