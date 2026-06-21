//
// Created by Hanzo on 5/20/2026.
//
export module vgclient.model.Model;

import std;
import vgclient.model.Mesh;

namespace model {
    export class Model {
        public:
        std::vector<Mesh> meshes;
    };
}
