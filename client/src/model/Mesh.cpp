//
// Created by Hanzo on 5/20/2026.
//

module;
#include <d3d12.h>
#include <combaseapi.h>
#include "d3dx12.h"
export module vgclient.model.Mesh;

using namespace Microsoft::WRL;

namespace model {
    export struct Mesh {
        ComPtr<ID3D12Resource> vertex_buffer;
        ComPtr<ID3D12Resource> index_buffer;

        D3D12_VERTEX_BUFFER_VIEW vbv;
        D3D12_INDEX_BUFFER_VIEW ibv;

        UINT index_count;
    };
}