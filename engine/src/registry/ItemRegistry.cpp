//
// Created by Hanzo on 5/26/2026.
//

export module engine.registry.ItemRegistry;

#include "VoxelGameExports.h"

import engine.item.Item;
import std.compat;
import engine.registry.Registry;

namespace registry {
    export class VOXELGAME_API ItemRegistry {
    public:
        static inline Registry<item::Item> registry = Registry<item::Item>();
        template<typename Factory>
        static item::Item* register_item(const std::string& id, Factory factory) {
            auto item = registry.registerObject(id, factory, [](item::Item* item, uint16_t id) {
                item->intId = id;
            });
            return item;
        }
        static item::Item* get_item(uint16_t id) {
            auto& vec = registry.idRegistry();
            if (id >= vec.size()) return nullptr;
            return vec[id];
        }
        static item::Item* get_item(const std::string& id) {
            auto& re = registry.registry();
            auto it = re.find(id);
            if (it == re.end()) return nullptr;
            return it->second.get();
        }
    };
}