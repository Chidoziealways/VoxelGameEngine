//
// Created by Hanzo on 5/25/2026.
//

export module engine.resources.ResourceID;

#include "VoxelGameExports.h"

import std;

namespace resources {
    export struct ResourceIDHash;

    export class VOXELGAME_API ResourceID {
    public:
        std::string _namespace;
        std::string path;
    private:
        ResourceID(std::string name, std::string path) : _namespace(name), path(path) {

        }

    public:
        static ResourceID using_original_namespace(std::string path) {
            return ResourceID("voxelgame", path);
        }

        static ResourceID using_path_and_namespace(std::string name, std::string path) {
            return ResourceID(name, path);
        }

        bool operator==(const ResourceID& id) const {
            return (this->_namespace == id._namespace) && (this->path == id.path);
        }

        friend ResourceIDHash;
    };

    struct VOXELGAME_API ResourceIDHash {
        size_t operator()(const ResourceID& p) const noexcept {
            return std::hash<std::string>{}(p.path)
                ^ (std::hash<std::string>{}(p._namespace) << 1);
        }
    };
}