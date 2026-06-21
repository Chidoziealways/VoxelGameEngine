//
// Created by Hanzo on 5/23/2026.
//

import mod.blocks;
import mod.PlayerEvents;
import std;
import engine.events.EventBus;

extern "C" __declspec(dllexport)
void entry() {
    std::cout << "RAR";
    mod::blocks::ModBlocks::init();
    engine::events::EventBus::subscribe<engine::events::PlayerJoinEvent>(mod::PlayerEvents::on_player_join);
    engine::events::EventBus::subscribe<engine::events::PlayerLeaveEvent>(mod::PlayerEvents::on_player_left);
}
