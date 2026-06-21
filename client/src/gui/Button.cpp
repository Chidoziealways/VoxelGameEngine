//
// Created by Hanzo on 6/2/2026.
//
module;
#include "TextureManager.hpp"
export module vgclient.gui.Button;

import std;
import vgclient.gui.Widget;
import vgclient.gui.GuiRenderer;
import engine.resources.ResourceID;

namespace gui {
    using Callback = std::function<void()>;

    export class Button : public Widget {
        bool shown = false;
        resources::ResourceID texture = resources::ResourceID::using_original_namespace("button");
        Callback call;
        float x, y, w, h;

        void on_click() {
            call();
        }
    public:
        Button(Callback c, const resources::ResourceID &texture, float x, float y, float w, float h) : call(c), texture(texture), x(x), y(y), w(w), h(h) {}

        Button(Callback c, float x, float y, float w, float h) : call(c), x(x), y(y), w(w), h(h) {}

        void render(GuiRenderer *renderer) override {
            /* --- DEBUG --- */
            std::cout << texture._namespace << ":" << texture.path << std::endl;
            /* --- END --- */
            auto id = textures::TextureManager::get_texture(texture);
            renderer->draw_quad(id, x, y, w, h);
        }

        void show() {
            shown = true;
        }

        void hide() {
            shown = false;
        }
    };
}