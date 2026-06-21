//
// Created by Hanzo on 5/26/2026.
//

export module engine.world.ILevel;
#include "VoxelGameExports.h"
import std.compat;

namespace world {
    export class VOXELGAME_API ILevel {
    public:
        virtual ~ILevel() {}
        virtual uint16_t get_block(int x, int y, int z) = 0;
        virtual void set_block(int x, int y, int z, uint16_t blockId) = 0;
    };
}