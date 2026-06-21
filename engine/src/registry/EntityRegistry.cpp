//
// Created by Hanzo on 5/26/2026.
//

export module engine.registry.EntityRegistry;

#include "VoxelGameExports.h"

import engine.registry.Registry;
import engine.entity.EntityType;
import std.compat;

namespace registry {
    export class VOXELGAME_API EntityRegistry {
    public:
        static inline Registry<entity::IEntityType> registry = Registry<entity::IEntityType>();
        template<typename T, typename Factory>
        static entity::EntityType<T>* registerEntity(const std::string& id, Factory factory) {
            auto block = registry.registerObject(id, factory, [](entity::IEntityType* block, uint16_t id) {
                entity::EntityType<T>* ent = dynamic_cast<entity::EntityType<T>*>(block);
                ent->intId = id;
            });
            return dynamic_cast<entity::EntityType<T>*>(block);
        }
        template<typename T>
        static inline entity::EntityType<T>* getEntity(uint16_t id) {
            auto& vec = registry.idRegistry();
            if (id >= vec.size()) return nullptr;
            return dynamic_cast<entity::EntityType<T>>(vec.at(id));
        }
        template<typename T>
        static inline entity::EntityType<T>* getEntity(const std::string& id) {
            auto& re = registry.registry();
            auto it = re.find(id);
            if (it == re.end()) return nullptr;
            return dynamic_cast<entity::EntityType<T>>(it->second.get());
        }
    };
}
