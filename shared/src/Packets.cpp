//
// Created by Hanzo on 5/26/2026.
//
module;
#include <glm/glm.hpp>
export module net.Packets;

import std.compat;
import net.MoveInput;
import net.Buffer;

namespace net {
    export enum class PacketType : uint8_t {
        Input,
        State,
        Chunk,
        Connect,
        BlockBreak,
        BlockPlace,
        BlockUse,
        InventorySync,
        Accept,
        Confirm,
        ItemUse
    };

    export enum class ConnectionState {
        Disconnected,
        Connecting,
        Handshaking,
        Connected
    };
    
    export template<typename T>
    struct PacketTraits;

    #pragma pack(push, 1)
    export struct PacketHeader {
        PacketType type;
        uint32_t size;
        uint32_t sessionID;
    };
    #pragma pack(pop)

    export struct PacketInput {
        MoveInput input;
    };

    export struct PacketState {
        float x, y, z;
        float yaw;
    };

    export struct ConnectPacket {
        std::string message;
    };

    export struct AcceptPacket {
        uint32_t id;
    };

    export struct ConfirmPacket {
        uint32_t id;
    };

    export template<>
    struct PacketTraits<MoveInput> {
        static constexpr PacketType type = PacketType::Input;
    };

    export template<>
    struct PacketTraits<PacketState> {
        static constexpr PacketType type = PacketType::State;
    };

    export template<>
    struct PacketTraits<ConnectPacket> {
        static constexpr PacketType type = PacketType::Connect;
    };

    export template<>
    struct PacketTraits<ConfirmPacket> {
        static constexpr PacketType type = PacketType::Confirm;
    };


    export template<>
    struct PacketTraits<AcceptPacket> {
        static constexpr PacketType type = PacketType::Accept;
    };


    export template<typename T>
    struct StreamCodec {
        static void encode(std::vector<uint8_t>& buf, const T& value);
        static T decode(Buffer& buf);
    };

    export template<>
    struct StreamCodec<std::string> {
        static void encode(std::vector<uint8_t>& buf, const std::string& value) {
             uint32_t size = static_cast<uint32_t>(value.size());

            // write length first
            buf.insert(buf.end(),
                       reinterpret_cast<uint8_t*>(&size),
                       reinterpret_cast<uint8_t*>(&size) + sizeof(size));

            // then write data
            buf.insert(buf.end(),
                       value.begin(),
                       value.end());
        }

        static std::string decode(Buffer& buf) {
            uint32_t size = buf.read<uint32_t>();

            std::string result(size, '\0');
            buf.readBytes(reinterpret_cast<uint8_t*>(result.data()), size);

            return result;
        }
    };

    export template<>
    struct StreamCodec<ConnectPacket> {
        static void encode(std::vector<uint8_t>& buf, const ConnectPacket& value) {
            StreamCodec<std::string>::encode(buf, value.message);
        }

        static ConnectPacket decode(Buffer& buf) {
            ConnectPacket pack = {};
            pack.message = StreamCodec<std::string>::decode(buf);
            return pack;
        }
    };

    export template<>
    struct StreamCodec<float> {
        static void encode(std::vector<uint8_t>& buf, const float& value) {
            const uint8_t* p = reinterpret_cast<const uint8_t*>(&value);
            buf.insert(buf.end(), p, p + sizeof(value));
        }

        static float decode(Buffer& buf) {
            return buf.read<float>();
        }
    };

    export template<>
    struct StreamCodec<uint32_t> {
        static void encode(std::vector<uint8_t>& buf, const uint32_t& value) {
            const uint8_t* p = reinterpret_cast<const uint8_t*>(&value);
            buf.insert(buf.end(), p, p + sizeof(value));
        }

        static uint32_t decode(Buffer& buf) {
            return buf.read<uint32_t>();
        }
    };

    export template<>
    struct StreamCodec<ConfirmPacket> {
        static void encode(std::vector<uint8_t>& buf, const ConfirmPacket& value) {
            StreamCodec<uint32_t>::encode(buf, value.id);
        }

        static ConfirmPacket decode(Buffer& buf) {
            ConfirmPacket pack = {};
            pack.id = StreamCodec<uint32_t>::decode(buf);
            return pack;
        }
    };

    export template<>
    struct StreamCodec<AcceptPacket> {
        static void encode(std::vector<uint8_t>& buf, const AcceptPacket& val) {
            StreamCodec<uint32_t>::encode(buf, val.id);
        }

        static AcceptPacket decode(Buffer& buf) {
            AcceptPacket pak {};
            pak.id = StreamCodec<uint32_t>::decode(buf);
            return pak;
        }
    };

    export template<>
    struct StreamCodec<uint16_t> {
        static void encode(std::vector<uint8_t>& buf, const uint16_t& value) {
            const uint8_t* p = reinterpret_cast<const uint8_t*>(&value);
            buf.insert(buf.end(), p, p + sizeof(value));
        }

        static uint16_t decode(Buffer& buf) {
            return buf.read<uint16_t>();
        }
    };

    export template<>
    struct StreamCodec<int32_t> {
        static void encode(std::vector<uint8_t>& buf, const int32_t& value) {
            const uint8_t* p = reinterpret_cast<const uint8_t*>(&value);
            buf.insert(buf.end(), p, p + sizeof(value));
        }

        static int32_t decode(Buffer& buf) {
            return buf.read<int32_t>();
        }
    };

    /**
     * Codec for glm::vec3
     */
    export template<>
    struct StreamCodec<glm::vec3> {
        static void encode(std::vector<uint8_t>& buf, const glm::vec3& value) {
            StreamCodec<float>::encode(buf, value.x);
            StreamCodec<float>::encode(buf, value.y);
            StreamCodec<float>::encode(buf, value.z);
        }

        static glm::vec3 decode(Buffer& buf) {
            glm::vec3 v;
            v.x = StreamCodec<float>::decode(buf);
            v.y = StreamCodec<float>::decode(buf);
            v.z = StreamCodec<float>::decode(buf);
            return v;
        }
    };

    export template<>
    struct StreamCodec<MoveInput> {
        static void encode(std::vector<uint8_t>& buf, const MoveInput& value) {
            StreamCodec<uint32_t>::encode(buf, value.tick);
            StreamCodec<float>::encode(buf, value.forward);
            StreamCodec<float>::encode(buf, value.right);
            StreamCodec<float>::encode(buf, value.up);
            StreamCodec<float>::encode(buf, value.yaw);
            StreamCodec<float>::encode(buf, value.pitch);
            StreamCodec<glm::vec3>::encode(buf, value.cam_for);
        }

        static MoveInput decode(Buffer& buf) {
            MoveInput input;
            input.tick = StreamCodec<uint32_t>::decode(buf);
            input.forward = StreamCodec<float>::decode(buf);
            input.right = StreamCodec<float>::decode(buf);
            input.up = StreamCodec<float>::decode(buf);
            input.yaw = StreamCodec<float>::decode(buf);
            input.pitch = StreamCodec<float>::decode(buf);
            input.cam_for = StreamCodec<glm::vec3>::decode(buf);
            return input;
        }
    };

    export template<>
    struct StreamCodec<PacketState> {
        static void encode(std::vector<uint8_t>& buf, const PacketState& value) {
            StreamCodec<float>::encode(buf, value.x);
            StreamCodec<float>::encode(buf, value.y);
            StreamCodec<float>::encode(buf, value.z);
            StreamCodec<float>::encode(buf, value.yaw);
        }

        static PacketState decode(Buffer& buf) {
            PacketState state;
            state.x = StreamCodec<float>::decode(buf);
            state.y = StreamCodec<float>::decode(buf);
            state.z = StreamCodec<float>::decode(buf);
            state.yaw = StreamCodec<float>::decode(buf);

            return state;
        }
    };

    export using PacketHandler = std::function<void(void* ctx, net::Buffer&, uint16_t)>;
}