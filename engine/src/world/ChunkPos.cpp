//
// Created by Hanzo on 5/26/2026.
//

export module engine.world.ChunkPos;
#include "VoxelGameExports.h"
import std;

namespace world {
    export struct VOXELGAME_API ChunkPos {
        int x, y ,z;

        bool operator==(const ChunkPos& o) const {
            return x == o.x && y == o.y && z == o.z;
        }
    };

    export struct VOXELGAME_API ChunkHash {
        size_t operator()(const ChunkPos& p) const noexcept {
            return std::hash<int>{}(p.x)
                ^ (std::hash<int>{}(p.y) << 1)
                ^ (std::hash<int>{}(p.z) << 2);
        }
    };
}