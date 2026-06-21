//
// Created by Hanzo on 4/13/2026.
//

module;
#include <enet/enet.h>
export module vgclient.net.NetworkClient;

import engine.net.Network;
import engine.net.INetwork;
import std.compat;
import net.Packets;
import vgclient.world.ClientLevel;
import engine;
import net.Buffer;

namespace net {
    export class NetworkClient : public INetwork {
    public:
        ConnectionState state = ConnectionState::Disconnected;
        ENetPeer* peer;
        bool Connect(const char *ip, int port) {
            client = enet_host_create(nullptr, 1, 4, 0, 0);
            if (!client) return false;

            ENetAddress address;
            enet_address_set_host(&address, ip);
            address.port = port;

            peer = enet_host_connect(client, &address, 4, 0);
            if (!peer) return false;

            return true;
        }

        void SendRaw(NetTarget target, const std::vector<uint8_t> &data, int reliability, int channelID) override {
            if (channelID == 0) reliability = ENET_PACKET_FLAG_RELIABLE;
            ENetPacket* enetPacket = enet_packet_create(
                data.data(),
                data.size(),
                reliability
            );
            enet_peer_send(peer, 0, enetPacket);
        }

        int Update(world::ClientLevel* level) {
            ENetEvent event;

            while (enet_host_service(client, &event, 0) > 0) {
                switch (event.type) {
                    case ENET_EVENT_TYPE_CONNECT: {
                        state = ConnectionState::Handshaking;
                        auto pack = ConnectPacket {"HELLO!!!"};
                        Network::SendPacket(0, this, pack, ENET_PACKET_FLAG_RELIABLE, 0);
                        break;
                    }
                    case ENET_EVENT_TYPE_RECEIVE: {
                        auto& buffer = level->player->buffer;

                        buffer.append(event.packet->data, event.packet->dataLength);
                        PacketHeader header {};
                        buffer.readBytes(&header, sizeof(header));
                        bool handshake =
                            header.type == PacketType::Accept ||
                                header.type == PacketType::Chunk;
                        if (state != ConnectionState::Connected && !handshake) return -1;

                        if (header.sessionID != sessionID && !handshake) {
                            debug_error_client("Session ID is Invalid!");
                            return -1;
                        }
                        auto it = handlers.find(header.type);
                        if (it != handlers.end())
                            it->second(level, buffer, header.size);
                        buffer.cleanup();
                        enet_packet_destroy(event.packet);
                        break;
                    }
                    case ENET_EVENT_TYPE_DISCONNECT:
                        debug_log_client(L"Disconnected!\n");
                        return -1;
                }
            }
            return 0;
        }

        template<typename T>
        void RegisterHandler(PacketType type, std::function<void(world::ClientLevel*, const T&)> func) {
            handlers[type] = [func](void* ctx, Buffer& buffer, uint16_t size) {
                auto* player = static_cast<world::ClientLevel*>(ctx);
                T packet = StreamCodec<T>::decode(buffer);

                func(player, packet);
            };
        }

    private:
        std::unordered_map<net::PacketType, net::PacketHandler> handlers;
        SOCKET socket;
        ENetHost* client;
    };
}
