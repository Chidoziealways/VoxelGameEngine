//
// Created by Hanzo on 5/12/2026.
//

#include <d3d12.h>
#include <combaseapi.h>
#include "d3dx12.h"

import std.compat;
import engine.resources.ResourceID;

using namespace Microsoft::WRL;

namespace textures {
    class TextureManager {
        public:
        static inline uint32_t texture_array;
        static inline ComPtr<ID3D12Resource> texture_arr;
        static void add_block_texture(resources::ResourceID name, uint32_t id) {
            if (block_textures.contains(name)) throw std::invalid_argument("Texture already exists");
            block_textures[name] = id;
        }
        static uint32_t get_block(const resources::ResourceID& name) {
            return block_textures.at(name);
        }

        static void add_entity_texture(resources::ResourceID name, uint32_t id) {
            if (entity_textures.contains(name)) throw std::invalid_argument("Texture already exists");
            entity_textures[name] = id;
        }
        static uint32_t get_entity(const resources::ResourceID& name) {
            return entity_textures.at(name);
        }

        static void add_texture(resources::ResourceID id, uint32_t val) {
            if (textures.contains(id)) throw std::invalid_argument("Texture Already exists! ");
            textures[id] = val;
        }

        static uint32_t get_texture(const resources::ResourceID& id) {
            for (auto& h : textures | std::views::keys) {
                std::cout << h._namespace << ":" << h.path << std::endl;
            }
            return textures.at(id);
        }
    private:
        static inline std::unordered_map<resources::ResourceID, uint32_t, resources::ResourceIDHash> block_textures{};
        static inline std::unordered_map<resources::ResourceID, uint32_t, resources::ResourceIDHash> entity_textures{};
        static inline std::unordered_map<resources::ResourceID, uint32_t, resources::ResourceIDHash> textures{};
    };
} // textures