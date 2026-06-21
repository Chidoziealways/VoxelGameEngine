//
// Created by Hanzo on 5/26/2026.
//

module;
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/vec2.hpp>
export module engine.net.GamePlayNetworking;
#include "VoxelGameExports.h"
import world.WorldVertex;
import engine.world.BlockPos;
import std.compat;
import engine.world.ChunkPos;
import net.Packets;
import net.Buffer;

namespace net {
    export struct BreakPacket {
        world::BlockPos pos;
    };

    export struct UsePacket {
        world::BlockPos pos;
    };

    export struct PlacePacket {
        world::BlockPos pos;
        uint16_t id;
    };

    export struct ItemUsePacket {
        uint16_t item_id;
    };

    export struct ChunkPacket {
        world::ChunkPos pos;
        uint16_t blocks[4096];
    };

    export struct InventorySyncPacket {
        std::vector<uint32_t> items;
    };

    export template<>
    struct PacketTraits<ChunkPacket> {
        static constexpr PacketType type = PacketType::Chunk;
    };

    export template<>
    struct PacketTraits<BreakPacket> {
        static constexpr PacketType type = PacketType::BlockBreak;
    };

    export template<>
    struct PacketTraits<ItemUsePacket> {
        static constexpr PacketType type = PacketType::ItemUse;
    };

    export template<>
    struct PacketTraits<UsePacket> {
        static constexpr PacketType type = PacketType::BlockUse;
    };

    export template<>
    struct PacketTraits<PlacePacket> {
        static constexpr PacketType type = PacketType::BlockPlace;
    };

    export template<>
    struct PacketTraits<InventorySyncPacket> {
        static constexpr PacketType type = PacketType::InventorySync;
    };

    export template<typename T>
    struct VOXELGAME_API StreamCodec<std::vector<T>> {
        static void encode(std::vector<uint8_t>& buf, const std::vector<T>& vec) {
            StreamCodec<uint32_t>::encode(buf, static_cast<uint32_t>(vec.size()));

            for (const auto& v : vec) {
                StreamCodec<T>::encode(buf, v);
            }
        }

        static std::vector<T> decode(Buffer& buf) {
            uint32_t size = StreamCodec<uint32_t>::decode(buf);

            std::vector<T> vec;
            vec.reserve(size);

            for (uint32_t i = 0; i < size; i++) {
                vec.push_back(StreamCodec<T>::decode(buf));
            }

            return vec;
        }
    };

    /**
     * Codec for glm::ivec3
     */
    export template<>
    struct VOXELGAME_API StreamCodec<glm::ivec3> {
        static void encode(std::vector<uint8_t>& buf, const glm::ivec3& value) {
            StreamCodec<int32_t>::encode(buf, value.x);
            StreamCodec<int32_t>::encode(buf, value.y);
            StreamCodec<int32_t>::encode(buf, value.z);
        }

        static glm::ivec3 decode(Buffer& buf) {
            glm::ivec3 v;
            v.x = StreamCodec<int32_t>::decode(buf);
            v.y = StreamCodec<int32_t>::decode(buf);
            v.z = StreamCodec<int32_t>::decode(buf);
            return v;
        }
    };

    /**
     * Codec for glm::vec4
     */
    export template<>
    struct VOXELGAME_API StreamCodec<glm::vec4> {
        static void encode(std::vector<uint8_t>& buf, const glm::vec4& value) {
            StreamCodec<float>::encode(buf, value.x);
            StreamCodec<float>::encode(buf, value.y);
            StreamCodec<float>::encode(buf, value.z);
            StreamCodec<float>::encode(buf, value.w);
        }

        static glm::vec4 decode(Buffer& buf) {
            glm::vec4 v;
            v.x = StreamCodec<float>::decode(buf);
            v.y = StreamCodec<float>::decode(buf);
            v.z = StreamCodec<float>::decode(buf);
            v.w = StreamCodec<float>::decode(buf);
            return v;
        }
    };


    /**
     * Codec for glm::vec2
     */
    export template<>
    struct VOXELGAME_API StreamCodec<glm::vec2> {
        static void encode(std::vector<uint8_t>& buf, const glm::vec2& value) {
            StreamCodec<float>::encode(buf, value.x);
            StreamCodec<float>::encode(buf, value.y);
        }

        static glm::vec2 decode(Buffer& buf) {
            glm::vec2 v;
            v.x = StreamCodec<float>::decode(buf);
            v.y = StreamCodec<float>::decode(buf);
            return v;
        }
    };

    /*export template<>
    struct VOXELGAME_API Codec<world::WorldVertex> {
        static void encode(std::vector<uint8_t>& buf, const world::WorldVertex& value) {
            Codec<glm::vec3>::encode(buf, value.pos);
            Codec<glm::vec4>::encode(buf, value.color);
            Codec<glm::vec3>::encode(buf, value.normal);
            Codec<glm::vec2>::encode(buf, value.uv);
            Codec<int32_t>::encode(buf, value.texID);
        }
        static world::WorldVertex decode(Buffer& buf) {
            world::WorldVertex vert;
            vert.pos = Codec<glm::vec3>::decode(buf);
            vert.color = Codec<glm::vec4>::decode(buf);
            vert.normal = Codec<glm::vec3>::decode(buf);
            vert.uv = Codec<glm::vec2>::decode(buf);
            vert.texID = Codec<int32_t>::decode(buf);
        }
    };*/

    export template<typename T, size_t N>
    struct VOXELGAME_API StreamCodec<T[N]> {
        static void encode(std::vector<uint8_t>& buf, const T (&arr)[N]) {
            for (size_t i = 0; i < N; i++) {
                StreamCodec<T>::encode(buf, arr[i]);
            }
        }

        static void decode(Buffer& buf, T (&arr)[N]) {
            for (size_t i = 0; i < N; i++) {
                arr[i] = StreamCodec<T>::decode(buf);
            }
        }
    };

    export template<>
    struct VOXELGAME_API StreamCodec<world::ChunkPos> {
        static void encode(std::vector<uint8_t>& buf, const world::ChunkPos& value) {
            StreamCodec<uint32_t>::encode(buf, value.x);
            StreamCodec<uint32_t>::encode(buf, value.y);
            StreamCodec<uint32_t>::encode(buf, value.z);
        }

        static world::ChunkPos decode(Buffer& buf ) {
            world::ChunkPos pos;
            pos.x = StreamCodec<uint32_t>::decode(buf);
            pos.y = StreamCodec<uint32_t>::decode(buf);
            pos.z = StreamCodec<uint32_t>::decode(buf);
            return pos;
        }
    };

    export template<>
    struct VOXELGAME_API StreamCodec<world::BlockPos> {
        static void encode(std::vector<uint8_t>& buf, const world::BlockPos& value) {
            StreamCodec<uint32_t>::encode(buf, value.x);
            StreamCodec<uint32_t>::encode(buf, value.y);
            StreamCodec<uint32_t>::encode(buf, value.z);
        }

        static world::BlockPos decode(Buffer& buf) {
            world::BlockPos pos;
            pos.x = StreamCodec<uint32_t>::decode(buf);
            pos.y = StreamCodec<uint32_t>::decode(buf);
            pos.z = StreamCodec<uint32_t>::decode(buf);
            return pos;
        }
    };

    export template<>
    struct VOXELGAME_API StreamCodec<ChunkPacket> {
        static void encode(std::vector<uint8_t>& buf, const ChunkPacket& value) {
            StreamCodec<world::ChunkPos>::encode(buf, value.pos);
            StreamCodec<decltype(value.blocks)>::encode(buf, value.blocks);
        }

        static ChunkPacket decode(Buffer& buf) {
            ChunkPacket pack;
            pack.pos = StreamCodec<world::ChunkPos>::decode(buf);
            StreamCodec<decltype(pack.blocks)>::decode(buf, pack.blocks);
            return pack;
        }
    };

    export template<>
    struct VOXELGAME_API StreamCodec<BreakPacket> {
        static void encode(std::vector<uint8_t>& buf, const BreakPacket& value) {
            StreamCodec<world::BlockPos>::encode(buf, value.pos);
        }

        static BreakPacket decode(Buffer& buf) {
            BreakPacket pack;
            pack.pos = StreamCodec<world::BlockPos>::decode(buf);
            return pack;
        }
    };

    export template<>
    struct VOXELGAME_API StreamCodec<UsePacket> {
        static void encode(std::vector<uint8_t>& buf, const UsePacket& value) {
            StreamCodec<world::BlockPos>::encode(buf, value.pos);
        }

        static UsePacket decode(Buffer& buf) {
            UsePacket pack;
            pack.pos = StreamCodec<world::BlockPos>::decode(buf);
            return pack;
        }
    };

    export template<>
    struct VOXELGAME_API StreamCodec<PlacePacket> {
        static void encode(std::vector<uint8_t>& buf, const PlacePacket& value) {
            StreamCodec<world::BlockPos>::encode(buf, value.pos);
            StreamCodec<uint16_t>::encode(buf, value.id);
        }

        static PlacePacket decode(Buffer& buf) {
            PlacePacket packet;
            packet.pos = StreamCodec<world::BlockPos>::decode(buf);
            packet.id = StreamCodec<uint16_t>::decode(buf);
            return packet;
        }
    };

    export template<>
    struct VOXELGAME_API StreamCodec<InventorySyncPacket> {
        static void encode(std::vector<uint8_t>& buf, const InventorySyncPacket& value) {
            StreamCodec<std::vector<uint32_t>>::encode(buf, value.items);
        }

        static InventorySyncPacket decode(Buffer& buf) {
            InventorySyncPacket packet;
            packet.items = StreamCodec<std::vector<uint32_t>>::decode(buf);
            return packet;
        }
    };

    export template<>
    struct VOXELGAME_API StreamCodec<ItemUsePacket> {
        static void encode(std::vector<uint8_t>& buf, const ItemUsePacket& val) {
            StreamCodec<uint16_t>::encode(buf, val.item_id);
        }

        static ItemUsePacket decode(Buffer& buf) {
            ItemUsePacket packet {};
            packet.item_id = StreamCodec<uint16_t>::decode(buf);
            return packet;
        }
    };
}