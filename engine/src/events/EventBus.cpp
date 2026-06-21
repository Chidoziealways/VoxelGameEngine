//
// Created by Hanzo on 5/28/2026.
//

export module engine.events.EventBus;
#include "VoxelGameExports.h"
import std;
import engine.events.Event;

namespace engine::events {
    export class VOXELGAME_API EventBus {
        using Handler = std::function<void(const Event&)>;
        static std::unordered_map<std::type_index, std::vector<Handler>>& handlers() {
            static std::unordered_map<std::type_index, std::vector<Handler>> h;
            return h;
        }
    public:
        template<std::derived_from<Event> T>
        static void subscribe(std::function<void(const T&)> fn) {
            std::cout << "Event Subscribed!" << std::endl;
            handlers()[typeid(T)].push_back(
                [fn](const Event& event) {
                    fn(static_cast<const T&>(event));
                }
            );
        }

        template<std::derived_from<Event> T>
        static void publish(const T& event) {
            auto it = handlers().find(typeid(T));

            if (it == handlers().end()) {
                std::cout << "No Events!" << std::endl;
                return;
            }

            for (auto& h : it->second) {
                std::cout << "Running Events!" << std::endl;
                h(event);
            }
        }
    };
}