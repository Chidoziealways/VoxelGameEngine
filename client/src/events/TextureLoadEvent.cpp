//
// Created by Hanzo on 6/1/2026.
//

export module vgclient.events.TextureLoadEvent;

import engine.events.Event;

namespace client::events {
    export struct TextureLoadEvent : engine::events::Event {
        TextureLoadEvent() {}
    };
}