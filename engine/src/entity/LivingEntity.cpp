//
// Created by Hanzo on 5/19/2026.
//

export module engine.entity.LivingEntity;

#include "VoxelGameExports.h"

import std;
import engine.entity.Entity;
import engine.world.ILevel;

namespace entity {

    export class VOXELGAME_API LivingEntity : public Entity {
        float health;
        int max_health;

    public:
        LivingEntity(resources::ResourceID id, float health, world::ILevel* level) : Entity(id, level), health(health), max_health(100) {

        }

        virtual ~LivingEntity() override = default;
    };
}
