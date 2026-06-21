//
// Created by Hanzo on 5/22/2026.
//

module;
#include <glm/vec2.hpp>
export module engine.entity.EntityType;

#include "VoxelGameExports.h"

import std.compat;
import engine.entity.Entity;
import engine.world.Level;

namespace entity {
    export class VOXELGAME_API IEntityType {
        public:
        virtual ~IEntityType() = default;
    };

    export template<std::derived_from<Entity> T>
    class VOXELGAME_API EntityType : public IEntityType {
        std::function<T*(EntityType<T>*, world::Level*)> factory;
        glm::vec2 dimensions;
    public:
        uint16_t intId = 0;
        std::string id;
        EntityType(std::function<T*(EntityType<T>*, world::Level*)> func, std::string& idd, glm::vec2 dimensions) : factory(func), id(idd), dimensions(dimensions){
        }
        T* create(world::Level* level) {
            auto en =  this->factory(this, level);
            en->width = this->dimensions.x;
            en->height = this->dimensions.y;
            return en;
        }
        T* spawn(world::Level* level) {
            if (level->isClient()) throw std::invalid_argument("Level must be a ServerLevel!");
            auto* ent = this->create(level);
            if (ent != nullptr) {
                level->add_entity(ent);
            }
            return ent;
        }

        template<std::derived_from<Entity> T2>
        class Builder {
            std::function<T2*(EntityType<T2>*, world::Level*)> factory;
            std::string id = "";
            glm::vec2 dimensions = {0.5f, 1.8f};

            Builder(std::function<T2*(EntityType<T2>*, world::Level*)> factory) : factory(factory) {}

        public:
            static Builder<T2> of(std::function<T2*(EntityType<T2>*, world::Level*)> factory) {
                return Builder<T2>(factory);
            }

            Builder<T2>& set_id(std::string idd) {
                this->id = idd;
                return *this;
            }

            Builder& set_dimensions(glm::vec2 dimen) {
                this->dimensions = dimen;
                return *this;
            }

            static Builder<T2> create_nothing() {
                return Builder<T2>([](EntityType<T2>* t, world::Level* l){ return nullptr;});
            }
            EntityType<T2>* build() {
                return new EntityType<T2>(this->factory, id, dimensions);
            }
        };
    };
} // entity
