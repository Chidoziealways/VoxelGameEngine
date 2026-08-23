//
// Created by Hanzo on 5/20/2026.
//

export module engine.world:Level;

#include "Constants.h"
#include "VoxelGameExports.h"

import std.compat;
import engine.world.ILevel;
import engine.entity.Entity;
import engine.net.INetwork;
import engine.player.Player;

namespace world {
    export class VOXELGAME_API Level : public ILevel {
        std::unordered_map<resources::ResourceID, std::vector<std::unique_ptr<entity::Entity>>, resources::ResourceIDHash> entities;
    public:
        virtual ~Level() = default;
        Level(const Level&) = delete;
        Level& operator=(const Level&) = delete;

        Level(Level&&) noexcept = default;
        Level& operator=(Level&&) noexcept = default;
        Level(net::INetwork* network) : network(network) {}
        virtual bool isClient() = 0;
        virtual void tick()  {
            for (auto& entity : this->entities | std::views::values) {
                for (auto& ent : entity)
                    ent->tick(TICK_TIME);
            }
        }
        virtual std::vector<player::Player*> getPlayers() = 0;
        std::vector<entity::Entity*> get_entity(resources::ResourceID& id)  {
            std::vector<entity::Entity*> v;
            for (auto& ent : this->entities.at(id)) {
                v.push_back(ent.get());
            }
            return v;
        }
        virtual void add_entity(entity::Entity* entity)  {
            entities[entity->id].push_back(std::unique_ptr<entity::Entity>(entity));
        }
        const std::vector<entity::Entity*> get_entities() const {
            std::vector<entity::Entity*> v;
            for (auto& ent : this->entities | std::views::values) {
                for (auto& entity : ent)
                    v.push_back(entity.get());
            }

            return v;
        }
    protected:
        net::INetwork* network;
    };
}
