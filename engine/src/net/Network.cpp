//
// Created by Hanzo on 6/1/2026.
//

export module engine.net.Network;

#include "VoxelGameExports.h"

import engine.net.INetwork;
import net.Packets;
import std.compat;

namespace net {
    export class VOXELGAME_API Network {
    public:
        template<typename T>
        static void SendPacket(NetTarget target, INetwork* net, const T& state, int reliability = 0, int channelID = 1) {
            PacketHeader header;
            header.type = PacketTraits<T>::type;

            std::vector<uint8_t> data;
            data.resize(sizeof(PacketHeader));

            StreamCodec<T>::encode(data, state);

            header.size = data.size() - sizeof(PacketHeader);
            header.sessionID = net->sessionID;

            std::memcpy(data.data(), &header, sizeof(header));

            net->SendRaw(target, data, reliability, channelID);
        }
    };
}