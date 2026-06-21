//
// Created by Hanzo on 5/28/2026.
//

export module engine.events.PlayerLeaveEvent;
#include "VoxelGameExports.h"
import engine.events.Event;
import engine.player.Player;

namespace engine::events {
    export struct VOXELGAME_API PlayerLeaveEvent : Event {
        player::Player* player;
        PlayerLeaveEvent(player::Player* player) : player(player) {}
    };
}
