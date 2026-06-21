//
// Created by Hanzo on 5/4/2026.
//

module;
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

export module vgclient.world.ClientLevel;

import world.WorldVertex;
import engine.net.Network;
import engine.net.INetwork;
import engine.world.Level;
import vgclient.player.LocalPlayer;
import engine.world.ChunkPos;
import std.compat;
import vgclient.render.Renderer;
import vgclient.world.RenderChunk;
import engine;
import vgclient.world.WorldModelGenerator;
import engine.player.Player;

namespace world {
    export class ClientLevel : public Level {
    public:
        ClientLevel(const ClientLevel&) = delete;
        ClientLevel& operator=(const ClientLevel&) = delete;

        ClientLevel(ClientLevel&&) noexcept = default;
        ClientLevel& operator=(ClientLevel&&) noexcept = default;

        player::LocalPlayer* player;
        bool isClient() override {
            return true;
        }

        ClientLevel(GLFWwindow* win, net::INetwork* client, render::Renderer* renderer) : Level(client), player(new player::LocalPlayer(glm::vec3{0.0f,0.0f,0.0f}, win, client, this)), renderer(renderer) {
        }

        ~ClientLevel() {

        }

        void update() {
            player->update();
        }

        void tick() {
            player->tick();
        }

        std::vector<::player::Player *> getPlayers() override {
            std::vector<::player::Player*> v;
            v.push_back(this->player);
            return v;
        }

        /**
         *
         * Adds a chunk at the specified position to the map of chunks.
         * The chunk pointer given must have been allocated with new and must NOT be deleted.
         *
         * @param pos the position of the Chunk of type @code ChunkPos @endcode
         * @param chunk a pointer allocated with new of type @code RenderChunk @endcode
         * @param renderer the renderer to be used to generate the meshes after adding the chunk
         */
        void addChunk(ChunkPos pos, RenderChunk *chunk) {
            auto* before_chunk = chunk;
            this->chunks.emplace(pos, std::unique_ptr<RenderChunk>(chunk));
            auto* use_chunk = this->chunks.at(pos).get();
            on_chunk_change(use_chunk);
        }

        void on_chunk_change(RenderChunk *chunk) {
            std::vector<WorldVertex> verts;
            std::vector<uint32_t> indcs;

            WorldModelGenerator::processChunk(chunk, verts, indcs);

            renderer->buildMesh(chunk, verts, indcs);
        }

        std::vector<RenderChunk*> get_visible_chunks() const {
            std::vector<RenderChunk*> v;
            for (auto* ch : visible_chunks)
                v.push_back(ch);
            return v;
        }

        void set_chunk(ChunkPos &pos, RenderChunk *chunk) {
            this->chunks[pos] = std::unique_ptr<RenderChunk>(chunk);
            on_chunk_change(chunk);
        }

        std::vector<RenderChunk*> get_chunks() {
            std::vector<RenderChunk*> v;
            for (auto& ch : this->chunks | std::views::values) {
                v.push_back(ch.get());
            }
            return v;
        }

        void set_block(int x, int y, int z, uint16_t blockId) override {
            int chunkX = floorDiv(x, 16);
            int chunkY = floorDiv(y, 16);
            int chunkZ = floorDiv(z, 16);
            auto chunkPos = ChunkPos { chunkX, chunkY, chunkZ };
            auto* chunk = get_chunk(chunkPos);
            if (!chunk) return; // Chunk not found

            int localX = mod(x, 16);
            int localY = mod(y, 16);
            int localZ = mod(z, 16);

            int index = localX + (localZ << 4) + (localY << 8);
            chunk->blocks[index] = blockId;
            on_chunk_change(chunk);
        }

        uint16_t get_block(int x, int y, int z) override {
            int chunkX = floorDiv(x, 16);
            int chunkY = floorDiv(y, 16);
            int chunkZ = floorDiv(z, 16);

            auto chunkPos = ChunkPos { chunkX, chunkY, chunkZ };
            auto* chunk = get_chunk(chunkPos);
            if (!chunk) return 0; // AIR

            int localX = mod(x, 16);
            int localY = mod(y, 16);
            int localZ = mod(z, 16);

            int index = localX + (localZ << 4) + (localY << 8);
            return chunk->blocks[index];
        }

        RenderChunk* get_chunk(ChunkPos& pos) {
            auto it = this->chunks.find(pos);
            if (it == this->chunks.end())
                return nullptr;
            return it->second.get();
        }

    private:
        render::Renderer* renderer;
        std::unordered_set<RenderChunk*> visible_chunks;
        std::unordered_map<ChunkPos, std::unique_ptr<RenderChunk>, ChunkHash> chunks;
        void update_visible_chunks() {
            std::unordered_set<RenderChunk*> newVisible;
            for (auto& [pos, chunk_ptr] : chunks ) {
                auto* chunk = chunk_ptr.get();
                if (is_visible(chunk->pos, player->cam->pos))
                    newVisible.insert(chunk);
            }
            visible_chunks = std::move(newVisible);
        }
    };
}
