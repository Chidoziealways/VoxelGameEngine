//
// Created by Hanzo on 6/2/2026.
//

module;
#include <windows.h>
#include <GLFW/glfw3.h>
#include "pch.h"
#include <enet/enet.h>
export module vgclient.mains.VoxelGame;

import vgclient.render.Renderer;
import std.compat;
import vgclient.world.ClientLevel;
import vgclient.net.NetworkClient;
import engine.net.Network;
#include "Blocks.hpp"
#include "Constants.h"
import engine.entity.Entities;
import engine.mods.ModLoader;
import vgclient.player.LocalPlayer;
import vgclient.textures.TextureLoader;
import engine.events.EventBus;
import vgclient.events.TextureLoadEvent;
import vgclient.events.ClientEvents;
import net.Packets;
import engine.net.GamePlayNetworking;
import engine.world.ChunkPos;
import vgclient.world.RenderChunk;
import vgclient.mains.TitleScreen;
import vgclient.mains.WorldSelectScreen;
import vgclient.model.ModelLoader;
import engine;
#include "Items.hpp"

namespace mains {
    export class VoxelGame {
        std::unique_ptr<render::Renderer> renderer;
        std::unique_ptr<world::ClientLevel> level;
        std::unique_ptr<net::NetworkClient> client_network;
        GLFWwindow* window;
    public:
        bool integrated_server = true;
        std::unique_ptr<player::LocalPlayer> local_player;

        VoxelGame(int width, int height, HWND hwnd, GLFWwindow* window) : window(window) {
            #pragma region Init
            block::Blocks::init();
            entity::Entities::init();
            item::Items::init();
            mods::ModLoader::load_mods();
            renderer = std::make_unique<render::Renderer>(width, height, hwnd);
            client_network = std::make_unique<net::NetworkClient>();
            engine::events::EventBus::subscribe<client::events::TextureLoadEvent>(client::events::ClientEvents::on_texture_load);
            textures::TextureLoader::load_textures();
            model::ModelLoader::load_models();
            client_network->RegisterHandler<net::PacketState>(net::PacketType::State, [](world::ClientLevel* level, net::PacketState state) {
                auto errorX = state.x - level->player->position.x;
                level->player->position.x += errorX * 0.2f;
                auto errorY = state.y - level->player->position.y;
                level->player->position.y += errorY * 0.2f;
                auto errorZ = state.z - level->player->position.z;
                level->player->position.z += errorZ * 0.2f;
                level->player->cam->pos = level->player->position;
            });
            client_network->RegisterHandler<net::ChunkPacket>(net::PacketType::Chunk, [](world::ClientLevel* level, net::ChunkPacket pack) {
                auto* chunk = new world::RenderChunk();

                chunk->pos = {pack.pos.x, pack.pos.y, pack.pos.z};

                for (int i = 0; i < 4096; i++) {
                    chunk->blocks[i] = pack.blocks[i];
                }

                auto pos = world::ChunkPos {chunk->pos.x, chunk->pos.y, chunk->pos.z};
                if (!level->get_chunk(pos))
                    level->addChunk(pos, chunk);
                else
                    level->set_chunk(pos, chunk);
            });
            client_network->RegisterHandler<net::AcceptPacket>(net::PacketType::Accept, [](world::ClientLevel* level, net::AcceptPacket pkt) {
                debug_log_client("Client Connected!");
                auto net = dynamic_cast<net::NetworkClient*>(level->player->network);
                net->state = net::ConnectionState::Connected;
                net->sessionID = pkt.id;
                debug_log_client(std::format("Session ID: {}", net->sessionID));
                net::Network::SendPacket(level->player->id, level->player->network, net::ConfirmPacket {100}, ENET_PACKET_FLAG_RELIABLE, 0);
            } );

            client_network->RegisterHandler<net::InventorySyncPacket>(net::PacketType::InventorySync, [](world::ClientLevel* level, net::InventorySyncPacket pkt) {
                level->player->inventory->set_items(pkt.items);
            });
            #pragma endregion

            auto title_screen = TitleScreen(window, renderer.get());
            title_screen.run();

            auto world_select = WorldSelectScreen(renderer.get(), window);
            world_select.run();

            level = std::make_unique<world::ClientLevel>(window, client_network.get(), renderer.get());
            local_player = std::unique_ptr<player::LocalPlayer>(level->player);

            if (!client_network->Connect("127.0.0.1", 25565)) {
                block::Blocks::clear();
                throw std::runtime_error("Failed to Connect to Server!");
            }

            double previous = glfwGetTime();
            double accumulator = 0.0;
            while (client_network->state != net::ConnectionState::Connected) {
                double current = glfwGetTime();
                double frameTime = current - previous;
                previous = current;

                accumulator += frameTime;
                glfwPollEvents();
                while (accumulator >= FIXED_DT) {
                    client_network->Update(level.get());
                    accumulator -= FIXED_DT;
                }
            }

            debug_log_client("Now COnnected!");
        }

        void run() {
            double previous = glfwGetTime();
            double accumulator = 0.0;

            while (!(glfwWindowShouldClose(window) == 1)) {
                double current = glfwGetTime();
                double frameTime = current - previous;
                previous = current;

                accumulator += frameTime;
                glfwPollEvents();
                level->update();
                while (accumulator >= FIXED_DT) {
                    client_network->Update(level.get());
                    level->tick();

                    accumulator -= FIXED_DT;
                }
                renderer->Render(level->get_chunks(), level->get_entities(),  level->player->cam.get());
            }
        }

        ~VoxelGame() {
            std::println("Client Closing!");
        }

    };
}