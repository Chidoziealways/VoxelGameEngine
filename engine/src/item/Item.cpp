//
// Created by Hanzo on 5/26/2026.
//

export module engine.item:Item;

#include "VoxelGameExports.h"

import std.compat;
import engine.resources.ResourceID;
import engine.player.interact.InteractionResult;
namespace world {
    class Level;
}

namespace player {
    class Player;
}
namespace item {
    export class VOXELGAME_API ItemProperties {
        resources::ResourceID id = resources::ResourceID::using_original_namespace("");
    public:
        ItemProperties() {}
        ItemProperties& set_id(resources::ResourceID id) {
            this->id = id;
            return *this;
        }
    };

    export class VOXELGAME_API Item {
        ItemProperties properties;
    public:
        uint16_t intId = 0;
        Item(ItemProperties properties) : properties(properties) {}
        virtual ~Item() {}
        virtual player::interact::InteractionResult use(world::Level* level, player::Player* player) {
            return player::interact::InteractionResult::PASS;
        }
    };
}