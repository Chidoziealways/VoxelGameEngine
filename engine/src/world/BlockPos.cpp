//
// Created by Hanzo on 5/26/2026.
//

export module engine.world.BlockPos;

namespace world {
    export struct BlockPos {
        int x, y, z;
        bool operator==(const BlockPos& rhs) const {
            return x == rhs.x && y == rhs.y && z == rhs.z;
        }
    };
}