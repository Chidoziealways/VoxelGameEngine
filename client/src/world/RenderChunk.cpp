//
// Created by Hanzo on 4/29/2026.
//

module;
#include <d3d12.h>

export module vgclient.world.RenderChunk;

import engine.world.ChunkPos;
import std.compat;

namespace world {
    export struct ChunkMesh {
        ID3D12Resource* vertexBuffer = nullptr;
        ID3D12Resource* indexBuffer = nullptr;

        D3D12_VERTEX_BUFFER_VIEW vbv = {};
        D3D12_INDEX_BUFFER_VIEW ibv = {};

        UINT indexCount = 0;
        bool valid;
    };

    export struct RenderChunk {
        ChunkPos pos;
        ChunkMesh mesh;
        uint16_t blocks[4096];

        ~RenderChunk() {
            if (mesh.vertexBuffer)
            {
                mesh.vertexBuffer->Release();
                mesh.vertexBuffer = nullptr;
            }

            if (mesh.indexBuffer)
            {
                mesh.indexBuffer->Release();
                mesh.indexBuffer = nullptr;
            }

            mesh.vbv = {};
            mesh.ibv = {};
            mesh.indexCount = 0;
        }
    };
}