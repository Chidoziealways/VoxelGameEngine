//
// Created by Hanzo on 5/28/2026.
//

import engine.mods.ModLoader;
import std;
import engine;
import engine.events.EventBus;
import engine.events.PlayerJoinEvent;
import engine.events.PlayerLeaveEvent;
import engine.player.Player;

std::atomic running = true;
int counter = 0;

void console_thread() {
    std::string command;
    std::getline(std::cin, command);
    while (running) {
        if (command == "stop") {
            running = false;
        }
    }
}

void update() {
    ++counter;
    static player::Player pla = player::Player({0.0f, 0.0f, 0.0f}, nullptr, nullptr);
    if (counter == 10) {
        engine::events::EventBus::publish(engine::events::PlayerJoinEvent (&pla));
    }
    if (counter == 1000) {
        engine::events::EventBus::publish(engine::events::PlayerLeaveEvent (&pla));
    }
}

int main() {
    std::set_terminate(terminateHandler);
    std::thread inputThread(console_thread);
    mods::ModLoader::load_mods();

    while (running) {
        update();
    }

    inputThread.join();
}