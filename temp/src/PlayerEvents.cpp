//
// Created by Hanzo on 5/28/2026.
//

export module mod.PlayerEvents;

export import engine.events.PlayerJoinEvent;
export import engine.events.PlayerLeaveEvent;
import std;

namespace mod {
    export class PlayerEvents {
    public:
        static void on_player_join(const engine::events::PlayerJoinEvent& event) {
            auto* player = event.player;
            std::cout << "From TEMP MOD JOINED: " << player->id << std::endl;
        }

        static void on_player_left(const engine::events::PlayerLeaveEvent& event) {
            auto* player = event.player;
            std::cout << "From TEMP MOD LEFT: " << player->id << std::endl;
        }
    };
}