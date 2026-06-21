//
// Created by Hanzo on 5/21/2026.
//

module;
#include <glm/vec3.hpp>
export module engine.entity.Entities;

#include "VoxelGameExports.h"

import engine.registry.EntityRegistry;
import engine.entity.EntityType;
import engine.entity.Entity;
import engine.world.Level;
import std.compat;
import engine.entity.custom.TestEntity;

using namespace registry;

namespace entity {
    export class VOXELGAME_API Entities {
    public:
        static inline EntityType<custom::TestEntity>* TEST = nullptr;
        static void init() {
            TEST = EntityRegistry::registerEntity<custom::TestEntity>("test", []() {
                return EntityType<custom::TestEntity>::Builder<custom::TestEntity>::of([](EntityType<custom::TestEntity>* h, world::Level* level) {
                    return new custom::TestEntity(resources::ResourceID::using_original_namespace("test"), level);
                }).set_id("test").set_dimensions({1.0f,1.0f}).build();
            });
        }
        template<typename T>
        static EntityType<T>* get_entity(uint16_t id) {
            return EntityRegistry::getEntity<T>(id);
        }
        template<typename T>
        static EntityType<T>* get_entity(const std::string& id) {
            return EntityRegistry::getEntity<T>(id);
        }
    };
}