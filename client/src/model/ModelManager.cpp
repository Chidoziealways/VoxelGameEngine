//
// Created by Hanzo on 5/20/2026.
//

export module vgclient.model.ModelManager;

import std;
import vgclient.model.Model;
import engine.resources.ResourceID;

namespace model {
    export class ModelManager {
        static inline std::unordered_map<resources::ResourceID, std::unique_ptr<model::Model>, resources::ResourceIDHash> models {};
    public:
        static void add_model(resources::ResourceID id, Model* model) {
            if (models.contains(id)) throw std::invalid_argument("This Model already exists!");
            models[id].reset(model);
        }
        static inline Model* get(resources::ResourceID& id) {
            return models.at(id).get();
        }
    };
}