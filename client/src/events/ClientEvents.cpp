//
// Created by Hanzo on 6/1/2026.
//

export module vgclient.events.ClientEvents;

export import vgclient.events.TextureLoadEvent;
import vgclient.textures.BlockTextureLoader;
import vgclient.textures.EntityTextureLoader;
import vgclient.textures.GeneralTextureLoader;
import engine;

namespace client::events {
    export class ClientEvents {
    public:
        static void on_texture_load(const TextureLoadEvent& event) {
            debug_log_client(L"Texture Load");
            textures::BlockTextureLoader::load_textures();
            textures::EntityTextureLoader::load_textures();
            textures::GeneralTextureLoader::load_textures();
        }
    };
}