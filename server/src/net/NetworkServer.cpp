//
// Created by Hanzo on 4/13/2026.
//

module;
#include <enet/enet.h>

export module vgserver.net.NetworkServer;
import std.compat;
import net.Packets;
import net.Buffer;
import vgserver.player.ServerPlayer;
import engine.net.INetwork;
import vgserver.world.ServerLevel;
import engine.events.EventBus;
import engine.events.PlayerJoinEvent;
import engine.events.PlayerLeaveEvent;
import engine;

namespace net {
    export class NetworkServer : public INetwork {
    public:
        /**
        * Starts on the Server on the Given Port and returns a status as a bool
        *
        * @param port / The port the Server will be started on
        * @return a `bool` which tells whether the process succeeded
        */
        bool Start(int port) {
            enet_initialize();
            atexit(enet_deinitialize);

            ENetAddress address;
            address.host = ENET_HOST_ANY;
            address.port = port;

            // Creates the Server Host
            server = enet_host_create(&address, 32, 4, 0, 0);
            if (!server) return false; // Returns false cause the server is `nullptr`
            debug_log_server(std::format(L"Server Started on Port {}", port));
            sessionID = std::rand();
            std::cout << sessionID << std::endl;
            return true;
        }

        void SendRaw(NetTarget target, const std::vector<uint8_t> &data, int reliability, int channelID) override {
            if (channelID == 0) reliability = ENET_PACKET_FLAG_RELIABLE;
            auto* peer = ids[target];
            ENetPacket* enetPacket = enet_packet_create(
                data.data(),
                data.size(),
                reliability
            );
            enet_peer_send(peer, 0, enetPacket);
        }

        /**
       *
       * @param level the level
       * @return the status can be -1 error or 0 no error
       */
        int Update(world::ServerLevel* level) {
            ENetEvent event;

            while (enet_host_service(server, &event, 0) > 0) {
                switch (event.type) {
                    case ENET_EVENT_TYPE_CONNECT: {
                        std::cout << "Connecting!\n";
                        auto player = std::make_unique<player::ServerPlayer>(0.0f, 16.0f, 0.0f, level, this);

                        player->connected = true;

                        // 🔥 store peer instead of socket
                        player->peer = event.peer;

                        // attach player to peer (VERY important)
                        event.peer->data = player.get();

                        ids[player->id] = player->peer;

                        level->players.push_back(std::move(player));
                        engine::events::PlayerJoinEvent je = engine::events::PlayerJoinEvent(player.get());
                        engine::events::EventBus::publish(je);

                        debug_log_server("Player joined");
                        break;
                    }
                    case ENET_EVENT_TYPE_RECEIVE: {
                        auto* player = static_cast<player::ServerPlayer*>(event.peer->data);
                        auto& buffer = player->buffer;

                        buffer.append(event.packet->data, event.packet->dataLength);

                        PacketHeader header {};
                        buffer.readBytes(&header, sizeof(header));
                        if (!player->authenticated && event.channelID != 0) {
                            debug_error_server("Player NOT authenticated!");
                            buffer.cleanup();
                            enet_packet_destroy(event.packet);
                            break;
                        }
                        if (header.sessionID != sessionID && event.channelID != 0) {
                            debug_error_server("Session ID is Invalid!");
                            buffer.cleanup();
                            enet_packet_destroy(event.packet);
                            break;
                        }
                        auto it = handlers.find(header.type);
                        if (it != handlers.end())
                            it->second(player, buffer, header.size);

                        buffer.cleanup();

                        enet_packet_destroy(event.packet);
                        break;
                    }
                    case ENET_EVENT_TYPE_DISCONNECT: {
                        debug_log_server("Client disconnected");

                        auto* player = static_cast<player::ServerPlayer*>(event.peer->data);

                        if (player) {
                            engine::events::PlayerLeaveEvent le = engine::events::PlayerLeaveEvent(player);
                            engine::events::EventBus::publish(le);

                            player->connected = false;

                            debug_log_server("Player left");

                            // remove from your players vector
                            level->players.erase(
                                std::remove_if(level->players.begin(), level->players.end(),
                                    [player](const std::unique_ptr<player::ServerPlayer>& p) {
                                        return p.get() == player;
                                    }),
                                level->players.end()
                            );
                        }

                        event.peer->data = nullptr;
                        break;
                    }
                }
            }
            return 0;
        }
        template<typename T>
        void RegisterHandler(PacketType type, std::function<void(player::ServerPlayer*, const T&)> func) {
            handlers[type] = [func](void* ctx, Buffer& buffer, uint16_t size) {
                auto* player = static_cast<player::ServerPlayer*>(ctx);

                T packet = StreamCodec<T>::decode(buffer);

                func(player, packet);
            };
        }
        inline void RegisterHandler(PacketType type, const PacketHandler& handler) {
            handlers[type] = handler;
        }
    private:
        std::unordered_map<net::PacketType, net::PacketHandler> handlers;
        ENetHost* server = nullptr;
        std::unordered_map<NetTarget, ENetPeer*> ids;
    };
}
