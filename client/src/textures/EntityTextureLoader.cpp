//
// Created by Hanzo on 5/20/2026.
//

module;
#include "pch.h"
#include <DirectXTex.h>
#include "TextureManager.hpp"
export module vgclient.textures.EntityTextureLoader;

import std;
import vgclient.textures.TextureLoader;
import engine.resources.ResourceID;

using namespace DirectX;

namespace textures {
    export class EntityTextureLoader {
    public:
        static void load_textures() {
            load_base();
        }

    private:
        static void load_base() {
            for (const auto& entry : std::filesystem::recursive_directory_iterator("assets/voxelgame/textures/entity/")) {
                if (entry.is_regular_file()) {
                    std::cout << entry.path().string() << std::endl;
                    std::wstring p = entry.path().wstring();
                    ScratchImage image;
                    TexMetadata met {};
                    CheckSucceeded(LoadFromWICFile(p.c_str(), WIC_FLAGS_NONE, &met, image));
                    auto pat = entry.path().stem().string();

                    std::cout << pat << std::endl;
                    auto id = TextureLoader::load_texture(image, met);
                    TextureManager::add_entity_texture(resources::ResourceID::using_original_namespace(pat), id);
                }
            }
        }
    };
}
