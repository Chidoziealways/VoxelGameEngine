//
// Created by Hanzo on 5/28/2026.
//

export module engine.events.PlayerJoinEvent;
#include "VoxelGameExports.h"
import engine.events.Event;
import engine.player.Player;

namespace engine::events {
    export struct VOXELGAME_API PlayerJoinEvent : Event {
        player::Player* player;
        PlayerJoinEvent(player::Player* player) : player(player) {}
    };
}