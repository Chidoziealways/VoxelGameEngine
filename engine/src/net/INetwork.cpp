//
// Created by Hanzo on 5/27/2026.
//
module;
#include <enet/enet.h>
export module engine.net.INetwork;
import net.Packets;
import std.compat;

namespace net {
    export using NetTarget = uint32_t;

    export class INetwork {
    public:
        uint32_t sessionID = 0;
        virtual void SendRaw(NetTarget target, const std::vector<uint8_t>& data, int reliability, int channelID) = 0;
        virtual ~INetwork() = default;
    };
}