//
// Created by Hanzo on 5/6/2026.
//
module;
#include <enet/enet.h>
#include <glm/vec3.hpp>
export module vgserver.player.ServerPlayer;
import engine.player.Player;
import engine.world.Level;
import net.Buffer;
import net.Packets;
import engine.net.Network;

namespace player {
    export class ServerPlayer : public Player {
    public:
        ENetPeer* peer = nullptr;
        net::Buffer buffer;
        bool connected;
        bool authenticated = false;
        void move(glm::vec3 direction) {
            Player::move(direction);
        }

        void tick(float delta_time) override {
            Entity::tick(delta_time);
            auto state = net::PacketState {};
            state.x = this->position.x;
            state.y = this->position.y;
            state.z = this->position.z;
            state.yaw = 0.0f;
            net::Network::SendPacket(this->id, this->network, state);
        }

        void update() {

        }

        inline void Disconnect() {
            if (peer) {
                enet_peer_disconnect(peer, 0);
                peer = nullptr;
            }

            connected = false;
        }

        ServerPlayer(float x, float y, float z, world::Level* level, net::INetwork* network) : Player({x,y,z}, level, network) {}
        ~ServerPlayer() {}
    };
}
