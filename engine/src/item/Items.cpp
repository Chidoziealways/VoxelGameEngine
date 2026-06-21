//
// Created by Hanzo on 5/26/2026.
//

export module engine.item.Items;

#include "VoxelGameExports.h"

import engine.item.Item;
import engine.registry.ItemRegistry;
import engine.resources.ResourceID;

namespace item {
    export class VOXELGAME_API Items {
    public:
        static inline Item* AIR = nullptr;
        static inline void init() {
            AIR = registry::ItemRegistry::register_item("air", [] {
                return new Item(
                    ItemProperties()
                    .set_id(resources::ResourceID::using_original_namespace("air"))
                );
            });
        }
    };
}