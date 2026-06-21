//
// Created by Hanzo on 4/7/2026.
//

module;
#include <d3d12.h>
#include "d3dx12.h"
#include <d3dcompiler.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "CGlobals.h"
export module vgclient.render.WorldRenderer;
import Vertex;

#include "pch.h"
import vgclient.render.Transform;
import world.WorldVertex;

import vgclient.world.RenderChunk;
import std;
#include "TextureManager.hpp"

import engine;

namespace render {
    export class WorldRenderer {
    public:
        void BuildMesh(world::RenderChunk* chunk, std::vector<world::WorldVertex> &vertices, std::vector<uint32_t> &indices) {
#pragma region Vertex/Index
            auto& vertexBuffer = chunk->mesh.vertexBuffer;
            auto& indexBuffer = chunk->mesh.indexBuffer;
            auto& vertexBufferView = chunk->mesh.vbv;
            auto& indexBufferView = chunk->mesh.ibv;
            HRESULT hResult;
            chunk->mesh.valid = !vertices.empty() && !indices.empty();
            if (!chunk->mesh.valid) return;
            UINT64 vertexBufferSize = vertices.size() * sizeof(world::WorldVertex);

            CD3DX12_HEAP_PROPERTIES heapProps(D3D12_HEAP_TYPE_UPLOAD);
            auto desc = CD3DX12_RESOURCE_DESC::Buffer(vertexBufferSize);
            hResult = device->CreateCommittedResource(
                &heapProps,
                D3D12_HEAP_FLAG_NONE,
                &desc,
                D3D12_RESOURCE_STATE_GENERIC_READ,
                nullptr,
                IID_PPV_ARGS(&vertexBuffer));
            CheckSucceeded(hResult);

            UINT8* vertexDataBegin;
            CD3DX12_RANGE readRange(0,0);
            hResult = vertexBuffer->Map(0, &readRange, reinterpret_cast<void**>(&vertexDataBegin));
            CheckSucceeded(hResult);
            memcpy(vertexDataBegin, vertices.data(), vertices.size() * sizeof(world::WorldVertex));
            vertexBuffer->Unmap(0, nullptr);
            vertexBufferView.BufferLocation = vertexBuffer->GetGPUVirtualAddress();
            vertexBufferView.StrideInBytes = sizeof(world::WorldVertex);
            vertexBufferView.SizeInBytes = vertexBufferSize;

            UINT64 indexBufferSize = indices.size() * sizeof(uint32_t);

            CD3DX12_HEAP_PROPERTIES heapPropsi(D3D12_HEAP_TYPE_UPLOAD);
            auto desci = CD3DX12_RESOURCE_DESC::Buffer(indexBufferSize);
            hResult = device->CreateCommittedResource(
                &heapPropsi,
                D3D12_HEAP_FLAG_NONE,
                &desci,
                D3D12_RESOURCE_STATE_GENERIC_READ,
                nullptr,
                IID_PPV_ARGS(&indexBuffer));
            CheckSucceeded(hResult);

            UINT8* indexDataBegin;
            CD3DX12_RANGE readRangei(0,0);
            hResult = indexBuffer->Map(0, &readRangei, reinterpret_cast<void**>(&indexDataBegin));
            CheckSucceeded(hResult);
            memcpy(indexDataBegin, indices.data(), indices.size() * sizeof(uint32_t));
            indexBuffer->Unmap(0, nullptr);

            indexBufferView.BufferLocation = indexBuffer->GetGPUVirtualAddress();
            indexBufferView.SizeInBytes = indexBufferSize;
            indexBufferView.Format = DXGI_FORMAT_R32_UINT;

            chunk->mesh.indexCount = (UINT)indices.size();

            debug_log_client(std::format("Vertex Data is: {}, Index Data is: {}, random but this is: 0x{:X}\n", vertices.size(), indices.size(), (uintptr_t)this));
#pragma endregion
        }

        WorldRenderer(INT width, INT height, ID3D12Device* device) : device(device), width(width), height(height) {
            ID3DBlob* vertexShaderBlob;
            ID3DBlob* pixelShaderBlob;

            HRESULT hResult;

            hResult = D3DReadFileToBlob(L"assets/voxelgame/shaders/world/vertex.cso", &vertexShaderBlob);
            CheckSucceeded(hResult);
            hResult = D3DReadFileToBlob(L"assets/voxelgame/shaders/world/pixel.cso", &pixelShaderBlob);
            CheckSucceeded(hResult);

            D3D12_INPUT_ELEMENT_DESC inputLayout[] =
            {
                { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
                { "COLOR",    0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 12, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
                { "NORMAL",   0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 28, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
                { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 40, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
                { "TEXCOORD",    1, DXGI_FORMAT_R32_UINT, 0, 48, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
            };

            CD3DX12_DESCRIPTOR_RANGE range;
            range.Init(D3D12_DESCRIPTOR_RANGE_TYPE_SRV, 1, 0); // t0

            CD3DX12_ROOT_PARAMETER rootParams[2];
            rootParams[0].InitAsConstantBufferView(0); // b0
            rootParams[1].InitAsDescriptorTable(1, &range, D3D12_SHADER_VISIBILITY_PIXEL);

            CD3DX12_STATIC_SAMPLER_DESC sampler(
         0,
         D3D12_FILTER_MIN_MAG_MIP_POINT,
         D3D12_TEXTURE_ADDRESS_MODE_WRAP,
         D3D12_TEXTURE_ADDRESS_MODE_WRAP,
         D3D12_TEXTURE_ADDRESS_MODE_WRAP
     );


            CD3DX12_ROOT_SIGNATURE_DESC rootSignatureDesc;
            rootSignatureDesc.Init(2, rootParams, 1, &sampler, D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT);
            ID3DBlob* rootSignatureBlob;
            ID3DBlob* rootSignatureErrorBlob;
            hResult = D3D12SerializeRootSignature(&rootSignatureDesc, D3D_ROOT_SIGNATURE_VERSION_1_0, &rootSignatureBlob, &rootSignatureErrorBlob);
            CheckSucceeded(hResult);

            hResult = device->CreateRootSignature(0, rootSignatureBlob->GetBufferPointer(), rootSignatureBlob->GetBufferSize(), IID_PPV_ARGS(&rootSignature));
            CheckSucceeded(hResult);

            D3D12_GRAPHICS_PIPELINE_STATE_DESC pipelineStateDesc = {0};
            pipelineStateDesc.VS.pShaderBytecode = vertexShaderBlob->GetBufferPointer();
            pipelineStateDesc.VS.BytecodeLength = vertexShaderBlob->GetBufferSize();
            pipelineStateDesc.pRootSignature = rootSignature;
            pipelineStateDesc.BlendState = CD3DX12_BLEND_DESC(D3D12_DEFAULT);
            pipelineStateDesc.RasterizerState = CD3DX12_RASTERIZER_DESC(D3D12_DEFAULT);
            pipelineStateDesc.RasterizerState.CullMode = D3D12_CULL_MODE_NONE;
            pipelineStateDesc.SampleMask = UINT_MAX;
            pipelineStateDesc.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
            pipelineStateDesc.NumRenderTargets = 1;
            pipelineStateDesc.RTVFormats[0] = DXGI_FORMAT_B8G8R8A8_UNORM;
            pipelineStateDesc.SampleDesc.Count = 1;
            pipelineStateDesc.PS.pShaderBytecode = pixelShaderBlob->GetBufferPointer();
            pipelineStateDesc.PS.BytecodeLength = pixelShaderBlob->GetBufferSize();
            //pipelineStateDesc.DepthStencilState = CD3DX12_DEPTH_STENCIL_DESC(D3D12_DEFAULT);
            //pipelineStateDesc.DSVFormat = DXGI_FORMAT_D32_FLOAT;
            pipelineStateDesc.InputLayout = {
                inputLayout,
                _countof(inputLayout)
            };
            hResult = device->CreateGraphicsPipelineState(&pipelineStateDesc, IID_PPV_ARGS(&pipelineState));
            CheckSucceeded(hResult);

            UINT64 bufferSize = (sizeof(Transform) + 255) & ~255; // 256-byte aligned

            CD3DX12_HEAP_PROPERTIES mvpHeap(D3D12_HEAP_TYPE_UPLOAD);
            CD3DX12_RESOURCE_DESC mvpBufferD = CD3DX12_RESOURCE_DESC::Buffer(bufferSize);

            CheckSucceeded(device->CreateCommittedResource(
                &mvpHeap,
                D3D12_HEAP_FLAG_NONE,
                &mvpBufferD,
                D3D12_RESOURCE_STATE_GENERIC_READ,
                nullptr,
                IID_PPV_ARGS(&mvpCB)
                ));
        }

        void Render(ID3D12GraphicsCommandList* cmd, const world::RenderChunk& chunk, glm::mat4& view, glm::mat4& projection) {
            if (!chunk.mesh.valid) return;
#pragma region MVP
            auto& pos = chunk.pos;
            auto& mesh = chunk.mesh;
            glm::mat4 world = glm::translate(
                glm::mat4(1.0f),
                glm::vec3(
                static_cast<float>(pos.x * 16),
                static_cast<float>(pos.y * 16),
                static_cast<float>(pos.z * 16)
                )
                );



            Transform* mvpData;
            HRESULT hresult;
            hresult = mvpCB->Map(0, nullptr, reinterpret_cast<void**>(&mvpData));
            CheckSucceeded(hresult);

            mvpData->world = glm::transpose(world);
            // for (int r = 0; r < 4; r++) {
            //     std::println("{}, {}, {}, {}",
            //         view[0][r],
            //         view[1][r],
            //         view[2][r],
            //         view[3][r]
            //         );
            // }
            mvpData->view = glm::transpose(view);
            mvpData->projection = glm::transpose(projection);
#pragma endregion

            cmd->SetPipelineState(pipelineState);
            cmd->SetGraphicsRootSignature(rootSignature);
            cmd->SetGraphicsRootConstantBufferView(0, mvpCB->GetGPUVirtualAddress());
            auto hep = g_descriptor_heap.get_heap();
            cmd->SetDescriptorHeaps(1, &hep);
            cmd->SetGraphicsRootDescriptorTable(
                1,
                g_descriptor_heap.get_gpu(textures::TextureManager::texture_array)
                );
            cmd->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
            cmd->IASetVertexBuffers(0, 1, &mesh.vbv);
            cmd->IASetIndexBuffer(&mesh.ibv);
            cmd->DrawIndexedInstanced(mesh.indexCount, 1, 0, 0, 0);

            //mvpCB->Unmap(0, nullptr);
        }


    private:
        ID3D12Resource* mvpCB;
        Microsoft::WRL::ComPtr<ID3D12Resource> texture;
        int width;
        int height;
        ID3D12PipelineState* pipelineState;        // PSO specific to this renderer
        ID3D12RootSignature* rootSignature;        // Root signature specific to this renderer
        ID3D12Device* device;
    };
}
