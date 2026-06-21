//
// Created by Hanzo on 5/26/2026.
//

module;
#include <glm/geometric.hpp>
export module engine;
#include "Constants.h"
#include "VoxelGameExports.h"
import std;
import net.MoveInput;
import engine.world.ChunkPos;
import engine.AABB;
import engine.world.Level;
import engine.glm;

export VOXELGAME_API void debug_log_client(const std::wstring& msg) {
    std::wcout << L"[CLIENT] [INFO] " << msg << std::endl;
}

export VOXELGAME_API void debug_log_client(const std::string& msg) {
    std::println("[CLIENT] [INFO] {}", msg);
}

export VOXELGAME_API void debug_error_client(const std::wstring& msg) {
    std::wcout << L"[CLIENT] [ERROR] " << msg << std::endl;
}

export VOXELGAME_API void debug_error_client(const std::string& msg) {
    std::println(stderr, "[CLIENT] [ERROR] {}",  msg);
}

export VOXELGAME_API void debug_log_server(const std::wstring& msg) {
    std::wcout << L"[SERVER] [INFO] " << msg << std::endl;
}

export VOXELGAME_API void debug_log_server(const std::string& msg) {
    std::println("[SERVER] [INFO] {}", msg);
}

export VOXELGAME_API void debug_error_server(const std::wstring& msg) {
    std::wcout << L"[SERVER] [ERROR] " << msg << std::endl;
}

export VOXELGAME_API void debug_error_server(const std::string& msg) {
    std::println(stderr, "[SERVER] [ERROR] {}", msg);
}

export VOXELGAME_API glm::vec3 GetMoveDirection(const net::MoveInput& input)
{

    glm::vec3 forwardVec = input.cam_for;
    forwardVec.y = 0;
    forwardVec = normalize(forwardVec);
    glm::vec3 upVec = glm::vec3(
        0.0f,
        1.0f,
        0.0f
    );
    glm::vec3 rightVec = normalize(cross(forwardVec, upVec));

    glm::vec3 result =
        forwardVec * input.forward +
            rightVec * input.right +
                upVec * input.up;

    return result;
}

export VOXELGAME_API world::ChunkPos worldPosToChunkPos(const glm::vec3 pos) {
    world::ChunkPos chunkPos;
    chunkPos.x = (int)floorf(pos.x / 16.0f);
    chunkPos.y = (int)floorf(pos.y / 16.0f);
    chunkPos.z = (int)floorf(pos.z / 16.0f);
    return chunkPos;
}

export struct VOXELGAME_API  ivec3Hash {
    size_t operator()(const glm::ivec3& v) const {
        return ((std::hash<int>()(v.x) ^
               (std::hash<int>()(v.y) << 1)) >> 1) ^
               (std::hash<int>()(v.z) << 1);
    }
};

export struct VOXELGAME_API  ivec3Equal {
    bool operator()(const glm::ivec3& a, const glm::ivec3& b) const {
        return a.x == b.x && a.y == b.y && a.z == b.z;
    }
};

export VOXELGAME_API glm::ivec3& operator+=(glm::ivec3& a, const glm::ivec3& b) {
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
    return a;
}

export VOXELGAME_API glm::ivec3& operator-=(glm::ivec3& a, const glm::ivec3& b) {
    a.x -= b.x;
    a.y -= b.y;
    a.z -= b.z;
    return a;
}

export VOXELGAME_API glm::ivec3 operator+(glm::ivec3& a, const glm::ivec3& b) {
    a += b;
    return a;
}

export VOXELGAME_API glm::ivec3 operator-(glm::ivec3& a, const glm::ivec3& b) {
    a -= b;
    return a;
}

export VOXELGAME_API glm::vec3& operator+=(glm::vec3& a, const glm::vec3& b) {
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
    return a;
}

export VOXELGAME_API glm::vec3& operator-=(glm::vec3& a, const glm::vec3& b) {
    a.x -= b.x;
    a.y -= b.y;
    a.z -= b.z;
    return a;
}

export VOXELGAME_API glm::vec3& operator*=(glm::vec3& a, const glm::vec3& b) {
    a.x *= b.x;
    a.y *= b.y;
    a.z *= b.z;
    return a;
}

export VOXELGAME_API glm::vec3 operator+(glm::vec3& a, const glm::vec3& b) {
    a += b;
    return a;
}

export VOXELGAME_API glm::vec3 operator-(glm::vec3& a, const glm::vec3& b) {
    a -= b;
    return a;
}

export VOXELGAME_API glm::vec3 operator*(glm::vec3& a, const glm::vec3& b) {
    a *= b;
    return a;
}

export VOXELGAME_API int floorDiv(int a, int b) {
    int r = a / b;
    if ((a ^ b) < 0 && (a % b)) -- r;
    return r;
}

export VOXELGAME_API int mod(int a, int b) {
    return (a % b + b) % b;
}

struct RaycastHit {
    bool hit;

    int x, y, z;           // block position
    uint16_t blockID;

    int nx, ny, nz;        // face normal
};

export VOXELGAME_API RaycastHit raycast(glm::vec3 origin, glm::vec3 dir, float maxDist, world::Level* level)
{
    RaycastHit result{};
    result.hit = false;

    int mapX = floor(origin.x);
    int mapY = floor(origin.y);
    int mapZ = floor(origin.z);

    dir = glm::normalize(dir);

    float dx = dir.x;
    float dy = dir.y;
    float dz = dir.z;

    int stepX = (dx > 0) ? 1 : -1;
    int stepY = (dy > 0) ? 1 : -1;
    int stepZ = (dz > 0) ? 1 : -1;

    float tDeltaX = (dx != 0) ? std::abs(1.0f / dx) : FLT_MAX;
    float tDeltaY = (dy != 0) ? std::abs(1.0f / dy) : FLT_MAX;
    float tDeltaZ = (dz != 0) ? std::abs(1.0f / dz) : FLT_MAX;

    float tMaxX = (dx > 0)
        ? (std::floor(origin.x) + 1 - origin.x) * tDeltaX
        : (origin.x - std::floor(origin.x)) * tDeltaX;

    float tMaxY = (dy > 0)
        ? (std::floor(origin.y) + 1 - origin.y) * tDeltaY
        : (origin.y - std::floor(origin.y)) * tDeltaY;

    float tMaxZ = (dz > 0)
        ? (std::floor(origin.z) + 1 - origin.z) * tDeltaZ
        : (origin.z - std::floor(origin.z)) * tDeltaZ;

    int nx = 0, ny = 0, nz = 0;

    float dist = 0.0f;

    while (dist <= maxDist)
    {
        uint16_t block = level->get_block(mapX, mapY, mapZ);

        if (block != 0) // hit solid
        {
            result.hit = true;
            result.x = mapX;
            result.y = mapY;
            result.z = mapZ;
            result.blockID = block;
            result.nx = nx;
            result.ny = ny;
            result.nz = nz;
            std::cout << "[RAYCAST] [SHARED] Resultsss: " << result.x << " " << result.y << " " << result.z << " " << result.blockID << "\n";
            return result;
        }

        // Step to next voxel
        if (tMaxX < tMaxY && tMaxX < tMaxZ)
        {
            mapX += stepX;
            dist = tMaxX;
            tMaxX += tDeltaX;

            nx = -stepX; ny = 0; nz = 0;
        }
        else if (tMaxY < tMaxZ)
        {
            mapY += stepY;
            dist = tMaxY;
            tMaxY += tDeltaY;

            nx = 0; ny = -stepY; nz = 0;
        }
        else
        {
            mapZ += stepZ;
            dist = tMaxZ;
            tMaxZ += tDeltaZ;

            nx = 0; ny = 0; nz = -stepZ;
        }
    }
    std::cout << "[RAYCAST] [SHARED] Resultsss: " << result.x << " " << result.y << " " << result.z << " " << result.blockID << "\n";
    return result;
}

export VOXELGAME_API double getTime() {
    using namespace std::chrono;

    return duration<double>(
        steady_clock::now().time_since_epoch()
    ).count();
}

export VOXELGAME_API void terminateHandler() {
    std::cerr << "Unhandled exception!\n";

    if (auto eptr = std::current_exception()) {
        try {
            std::rethrow_exception(eptr);
        }
        catch (const std::exception& e) {
            std::cerr << "what(): " << e.what() << "\n";
        }
        catch (...) {
            std::cerr << "Unknown non-std exception\n";
        }
    }
    std::cerr << std::stacktrace::current();

    std::abort();
}

export VOXELGAME_API bool is_visible(const world::ChunkPos& pos, const glm::vec3& cam_pos) {
    float dx = (pos.x * CHUNK_SIZE) - cam_pos.x;
    float dz = (pos.z * CHUNK_SIZE) - cam_pos.z;

    float distSq = dx*dx + dz*dz;

    return distSq < RENDER_DISTANCE * RENDER_DISTANCE;
}

export VOXELGAME_API bool intersects(const AABB& a, const AABB& b) {
    return((a.min.x < b.max.x) && (a.max.x > b.min.x)) &&
        ((a.min.y < b.max.y) && (a.max.y > b.min.y)) &&
            ((a.min.z < b.max.z) && (a.max.z > b.max.z));
}