//
// Created by Hanzo on 5/26/2026.
//

export module engine.player.Inventory;

#include "VoxelGameExports.h"

import std.compat;
import engine.item.Item;
import engine.registry.ItemRegistry;

namespace player {
    export class VOXELGAME_API Inventory {
        std::vector<uint32_t> items {};
        int current_item = 0;
    public:
        item::Item* get_item(uint32_t index) {
            auto itemId = items[index];
            return registry::ItemRegistry::get_item(itemId);
        }

        item::Item* get_current_item() {
            return get_item(current_item);
        }

        void add_item(item::Item* item) {
            auto id = item->intId;
            items.push_back(id);
        }

        void select_item(uint32_t index) {
            current_item = items[index];
        }

        void remove_item() {
            remove_item(current_item);
        }

        void set_items(std::vector<uint32_t> items) {
            this->items = items;
        }

        void remove_item(uint32_t index) {
            items[index] = 0;
        }
    };
}