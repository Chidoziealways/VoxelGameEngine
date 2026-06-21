//
// Created by Hanzo on 5/28/2026.
//

export module engine.events.Event;

namespace engine::events {
    export struct Event {
        virtual ~Event() = default;
    };
}