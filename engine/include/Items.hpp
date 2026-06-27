//
// Created by Hanzo on 5/26/2026.
//
#pragma once
#include "Blocks.hpp"

#include "VoxelGameExports.h"

import engine.item.Item;
import engine.item.BlockItem;
import engine.registry.ItemRegistry;
import engine.resources.ResourceID;

namespace item {
    class Items {
    public:
        static inline Item* AIR = nullptr;
        static inline BlockItem* GRASS = nullptr;
        static inline BlockItem* DIRT = nullptr;
        static inline BlockItem* STONE = nullptr;
        static inline void init() {
            AIR = registry::ItemRegistry::register_item("air", [] {
                return new Item(
                    ItemProperties()
                    .set_id(resources::ResourceID::using_original_namespace("air"))
                );
            });

            GRASS = registry::ItemRegistry::register_item("grass", [] {
                return new BlockItem(
                ItemProperties().set_id(resources::ResourceID::using_original_namespace("grass")),
                    block::Blocks::GRASS
                    );
            });
            DIRT = registry::ItemRegistry::register_item("dirt", [] {
                return new BlockItem(
                    ItemProperties().set_id(resources::ResourceID::using_original_namespace("dirt")),
                    block::Blocks::DIRT
                    );
            });
            STONE = registry::ItemRegistry::register_item("stone", [] {
                return new BlockItem(
                    ItemProperties().set_id(resources::ResourceID::using_original_namespace("stone")),
                    block::Blocks::STONE
                    );
            });
        }
    };
}