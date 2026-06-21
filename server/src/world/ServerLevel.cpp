//
// Created by Hanzo on 5/4/2026.
//

module;
#include "Blocks.hpp"

export module vgserver.world.ServerLevel;

import engine.world.Level;
import std.compat;
import engine.world.ChunkPos;
import engine.player.Player;
import vgserver.player.ServerPlayer;
import engine.world.Chunk;
import engine.net.GamePlayNetworking;
#include "Constants.h"
import engine;
import engine.world.BlockPos;
import engine.net.Network;
import engine.net.INetwork;

namespace world {
    export class ServerLevel : public Level {
    public:
        std::vector<std::unique_ptr<player::ServerPlayer>> players;
        bool isClient() {
            return false;
        }
        std::vector<player::Player *> getPlayers() override {
            std::vector<player::Player*> v;
            for (auto& p : players) {
                v.push_back(p.get());
            }
            return v;
        }
        ServerLevel(net::INetwork* server) : Level(server) {
            std::cout << "HI! I ran!\n";
            for (int x = -1; x <= 1; x++) {
                for (int z = -1; z <= 1; z++) {
                    std::cout << "the chunk poses " << x << " " << 0 << " " << z << "\n";
                    create_chunk(ChunkPos {x,0,z});
                }
            }
        }

        ~ServerLevel() = default;
    
        void tick() override {
            Level::tick();
            for (auto& player : players) {
                player->tick(TICK_TIME);
                check_player_chunk(player.get());
            }
        }

        /**
         *
         * Adds a chunk at the specified position to the map of chunks.
         * The chunk pointer given must have been allocated with new and must NOT be deleted.
         *
         * @param pos the position of the Chunk of type @code ChunkPos @endcode
         * @param chunk a pointer allocated with new of type @code Chunk @endcode
         */
        void addChunk(ChunkPos &pos, Chunk *chunk) {
            on_chunk_change(pos, chunk);
            auto chk = std::unique_ptr<Chunk>(chunk);
            this->chunks.try_emplace(pos, std::move(chk));
        }

        std::vector<Chunk*> get_chunks() {
            std::vector<Chunk*> v;
            for (auto& ch : this->chunks | std::views::values) {
                v.push_back(ch.get());
            }
            return v;
        }

        void on_chunk_change(ChunkPos &pos, const Chunk *chunk) {
            std::cout << "\n";
            net::ChunkPacket pack;
            pack.pos = pos;
            for (int i = 0; i < 4096; i++) {
                pack.blocks[i] = chunk->blocks[i];
            }
            for (int i = 0; i < 10; i++) {
                std::cout << pack.blocks[i] << " ";
            }
            std::cout << "\n";
            for (auto& p : players) {
                net::Network::SendPacket(p->id, p->network, pack);
            }
        }

        void set_block(int x, int y, int z, uint16_t blockId) {
            int chunkX = floorDiv(x, 16);
            int chunkY = floorDiv(y, 16);
            int chunkZ = floorDiv(z, 16);
            auto chunkPos = ChunkPos { chunkX, chunkY, chunkZ };
            auto* chunk = getChunk(chunkPos);
            if (!chunk) return; // Chunk not found

            int localX = mod(x, 16);
            int localY = mod(y, 16);
            int localZ = mod(z, 16);

            int index = localX + (localZ << 4) + (localY << 8);
            chunk->blocks[index] = blockId;
            on_chunk_change(chunkPos, chunk);
        }

        uint16_t get_block(int x, int y, int z) {
            int chunkX = floorDiv(x, 16);
            int chunkY = floorDiv(y, 16);
            int chunkZ = floorDiv(z, 16);

            auto chunkPos = ChunkPos { chunkX, chunkY, chunkZ };
            auto* chunk = getChunk(chunkPos);
            if (!chunk) return 0; // AIR

            int localX = mod(x, 16);
            int localY = mod(y, 16);
            int localZ = mod(z, 16);

            int index = localX + (localZ << 4) + (localY << 8);
            return chunk->blocks[index];
        }

        Chunk* getChunk(ChunkPos& pos) {
            return this->chunks[pos].get();
        }

    private:
        std::unordered_map<ChunkPos, std::unique_ptr<Chunk>, ChunkHash> chunks;
        void create_chunk(ChunkPos pos) {
            auto* chunk = new Chunk(pos);
            if (pos.y > 0) {
                for (int x = 0; x < 16; x++) {
                    for (int y = 0; y < 16; y++) {
                        for (int z = 0; z < 16; z++) {
                            chunk->setBlock({x, y, z}, block::Blocks::AIR, this, false);
                        }
                    }
                }
            }
            else {
                for (int x = 0; x < 16; x++) {
                    for (int y = 0; y < 16; y++) {
                        for (int z = 0; z < 16; z++) {
                            chunk->setBlock({x, y, z}, block::Blocks::GRASS, this, false);
                        }
                    }
                }
            }
            addChunk(pos, chunk);
        }
        void check_player_chunk(player::ServerPlayer* player) {
            auto playerChunk = worldPosToChunkPos(player->get_position());

            if (!chunks.contains(playerChunk)) {
                create_chunk(playerChunk);
            }
        }
    };
}
