//
// Created by Hanzo on 5/20/2026.
//

module;
#include "pch.h"
#include <DirectXTex.h>
#include "TextureManager.hpp"
export module vgclient.textures.BlockTextureLoader;

import std.compat;
import vgclient.textures.TextureLoader;
import engine.resources.ResourceID;

using namespace DirectX;

namespace textures {
    export class BlockTextureLoader {
    public:
        static void load_textures() {
            load_base();
        }

    private:
        static void load_base() {
            std::vector<ScratchImage> images;
            std::vector<TexMetadata> metadata;
            std::vector<resources::ResourceID> ids;

            for (const auto& entry : std::filesystem::recursive_directory_iterator("assets/voxelgame/textures/block/")) {
                if (entry.is_regular_file()) {
                    std::cout << entry.path().string() << std::endl;
                    std::wstring p = entry.path().wstring();
                    ScratchImage image;
                    TexMetadata met {};
                    CheckSucceeded(LoadFromWICFile(p.c_str(), WIC_FLAGS_NONE, &met, image));
                    images.emplace_back(std::move(image));
                    metadata.push_back(met);
                    auto pat = entry.path().stem().string();
                    std::cout << pat << std::endl;
                    ids.push_back(resources::ResourceID::using_original_namespace(pat));
                }
            }
            auto id = TextureLoader::load_texture_array(images, metadata);
            for (int i = 0; i < ids.size(); i++) {
                TextureManager::add_block_texture(ids.at(i), i);
            }
            TextureManager::texture_array = id;
        }
    };
}
