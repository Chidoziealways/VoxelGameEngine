//
// Created by Hanzo on 6/4/2026.
//

export module engine.entity.custom.TestEntity;

import engine.entity.Entity;
import engine.world.ILevel;

using namespace entity;
using namespace resources;

namespace entity::custom {
    export class TestEntity : public Entity {
    public:
        TestEntity(ResourceID id, world::ILevel* level) : Entity(id, level) {}
    };
}