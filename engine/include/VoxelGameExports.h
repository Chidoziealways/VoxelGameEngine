//
// Created by Hanzo on 4/3/2026.
//

// In include/VoxelGameExports.h
#pragma once

#ifdef VOXELGAME_EXPORTS
#define VOXELGAME_API __declspec(dllexport)
#else
#define VOXELGAME_API __declspec(dllimport)
#endif
