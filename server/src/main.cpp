//
// Created by Hanzo on 4/13/2026.
//

#include "Blocks.hpp"
import vgserver.net.NetworkServer;
import vgserver.player.ServerPlayer;
import engine.net.GamePlayNetworking;
import engine.world.Chunk;
#include <enet/enet.h>

#include "Constants.h"
import engine.entity.Entities;
import engine.mods.ModLoader;
import engine.net.Network;
import engine;
import net.Packets;
import net.MoveInput;
import vgserver.world.ServerLevel;
import engine.item.Items;
import engine.registry.ItemRegistry;

import std.compat;

std::atomic running = true;

void console_thread() {
    std::string command;
    std::getline(std::cin, command);
    while (running) {
        if (command == "stop") {
            running = false;
        }
    }
}

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    std::set_terminate(terminateHandler);
    std::thread inputThread(console_thread);
    block::Blocks::init();
    entity::Entities::init();
    item::Items::init();
    mods::ModLoader::load_mods();
    std::unique_ptr<net::NetworkServer> server = std::make_unique<net::NetworkServer>();
    std::unique_ptr<world::ServerLevel> level = std::make_unique<world::ServerLevel>(server.get());
    std::cout << "After creating level!\n";

    server->RegisterHandler<net::MoveInput>(net::PacketType::Input, [](player::ServerPlayer* player, net::MoveInput input) {
        player->move(GetMoveDirection(input));
    });

    server->RegisterHandler<net::ConnectPacket>(net::PacketType::Connect, [](player::ServerPlayer* player, net::ConnectPacket packet) {
        std::cout << "We've received the ConnectPacket!\n";
        net::Network::SendPacket(player->id, player->network, net::AcceptPacket {player->network->sessionID}, ENET_PACKET_FLAG_RELIABLE, 0);
    });

    server->RegisterHandler<net::ConfirmPacket>(net::PacketType::Confirm, [](player::ServerPlayer* player, net::ConfirmPacket packet) {
        debug_log_server("Confirm Packet received!");
        player->authenticated = true;
        if (player->authenticated) {
            auto* level = dynamic_cast<world::ServerLevel*>(player->get_level());
            if (level == nullptr) return;
            for (auto* ch : level->get_chunks()) {
                if (ch == nullptr) continue;
                std::cout << "Chunk\n";
                net::ChunkPacket pack = {};
                pack.pos = ch->pos;
                for (int i = 0; i < 4096; i++) {
                    pack.blocks[i] = ch->blocks[i];
                }
                net::Network::SendPacket(player->id, player->network, pack, ENET_PACKET_FLAG_RELIABLE, 2);
            }
        }
        std::cout << "After Sending Chunks\n";
    });

    server->RegisterHandler<net::BreakPacket>(net::PacketType::BlockBreak, [](player::ServerPlayer* player, net::BreakPacket packet) {
        auto pos = packet.pos;
        auto* level = dynamic_cast<world::ServerLevel*>(player->get_level());
        if (level == nullptr) return;
        level->set_block(pos.x, pos.y, pos.z, 0);
    });

    server->RegisterHandler<net::UsePacket>(net::PacketType::BlockUse, [](player::ServerPlayer* player, net::UsePacket packet) {
        auto* level = dynamic_cast<world::ServerLevel*>(player->get_level());
        auto b_id = level->get_block(packet.pos.x, packet.pos.y, packet.pos.z);
        auto* block = block::Blocks::getBlock(b_id);
        block->use(level, packet.pos, player);
    });

    server->RegisterHandler<net::PlacePacket>(net::PacketType::BlockPlace, [](player::ServerPlayer* player, net::PlacePacket packet) {
        auto* level = dynamic_cast<world::ServerLevel*>(player->get_level());
        auto pos = packet.pos;
        auto id = packet.id;
        level->set_block(pos.x, pos.y, pos.z, id);
    });

    server->RegisterHandler<net::ItemUsePacket>(net::PacketType::ItemUse, [](player::ServerPlayer* player, net::ItemUsePacket packet) {
        auto itemId = packet.item_id;
        auto* item = ItemRegistry::get_item(itemId);
        item->use(dynamic_cast<world::ServerLevel*>(player->get_level()), player);
    });


    if (!server->Start(25565)) {
        throw std::runtime_error("Server Failed to Start!");
    }
    double accumulator = 0.0;
    double lastTime = getTime();
    running = true;
    do {
        double now = getTime();
        double delta = now - lastTime;
        lastTime = now;

        accumulator += delta;

        while (accumulator >= TICK_TIME) {
            server->Update(level.get());
            level->tick();

            accumulator -= TICK_TIME;
        }
    }
    while (running);
    inputThread.join();
    block::Blocks::clear();
    return 0;
}
