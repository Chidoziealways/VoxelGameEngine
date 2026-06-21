//
// Created by Hanzo on 6/2/2026.
//
module;
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <d3d12.h>
#include "d3dx12.h"
#include "pch.h"
#include <d3dcompiler.h>
#include "CGlobals.h"
export module vgclient.gui.GuiRenderer;

import std.compat;

namespace gui {
    class DynamicVertexBuffer {
    public:
        void create(size_t maxSize) {
            bufferSize = maxSize;

            CD3DX12_HEAP_PROPERTIES heapProps(D3D12_HEAP_TYPE_UPLOAD);
            CD3DX12_RESOURCE_DESC bufferDesc =
                CD3DX12_RESOURCE_DESC::Buffer(maxSize);

            CheckSucceeded(g_device->CreateCommittedResource(
                &heapProps,
                D3D12_HEAP_FLAG_NONE,
                &bufferDesc,
                D3D12_RESOURCE_STATE_GENERIC_READ,
                nullptr,
                IID_PPV_ARGS(&buffer)
            ));

            // Map once and keep mapped permanently (important for upload heap)
            CD3DX12_RANGE readRange(0, 0); // we do NOT read from CPU
            CheckSucceeded(buffer->Map(0, &readRange, reinterpret_cast<void**>(&mappedPtr)));
        }

        void upload(const void* data, size_t size) {
            assert(buffer && mappedPtr);
            assert(size <= bufferSize);

            std::memcpy(mappedPtr, data, size);
        }

        D3D12_VERTEX_BUFFER_VIEW view(size_t size) const {
            D3D12_VERTEX_BUFFER_VIEW vbv = {};

            vbv.BufferLocation = buffer->GetGPUVirtualAddress();
            vbv.SizeInBytes = static_cast<UINT>(size);
            vbv.StrideInBytes = stride; // you set this externally or template it

            return vbv;
        }

        void setStride(UINT s) {
            stride = s;
        }

    private:
        Microsoft::WRL::ComPtr<ID3D12Resource> buffer;
        uint8_t* mappedPtr = nullptr;

        size_t bufferSize = 0;
        UINT stride = 0;
    };

    struct GuiVertex {
        glm::vec2 pos;
        glm::vec2 uv;
    };

    struct GuiQuad {
        uint32_t srv;
        std::vector<GuiVertex> vertices;
    };

    struct GuiCB {
        glm::mat4 projection;
    };

    export class GuiRenderer {
    public:
        GuiRenderer() {
            ID3DBlob* vertex_blob;
            ID3DBlob* pixel_blob;

            CheckSucceeded(D3DReadFileToBlob(L"assets/voxelgame/shaders/gui/vertex.cso", &vertex_blob));
            CheckSucceeded(D3DReadFileToBlob(L"assets/voxelgame/shaders/gui/pixel.cso", &pixel_blob));

            D3D12_INPUT_ELEMENT_DESC input_layout[] = {
                { "POSITION", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 0, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
                    { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 8, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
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
            CheckSucceeded(D3D12SerializeRootSignature(&rootSignatureDesc, D3D_ROOT_SIGNATURE_VERSION_1_0, &rootSignatureBlob, &rootSignatureErrorBlob));
            CheckSucceeded(g_device->CreateRootSignature(0, rootSignatureBlob->GetBufferPointer(), rootSignatureBlob->GetBufferSize(), IID_PPV_ARGS(&root_signature)));

            D3D12_GRAPHICS_PIPELINE_STATE_DESC pso_desc = {0};
            pso_desc.VS.pShaderBytecode = vertex_blob->GetBufferPointer();
            pso_desc.VS.BytecodeLength = vertex_blob->GetBufferSize();
            pso_desc.pRootSignature = root_signature.Get();
            pso_desc.BlendState = CD3DX12_BLEND_DESC(D3D12_DEFAULT);
            pso_desc.RasterizerState = CD3DX12_RASTERIZER_DESC(D3D12_DEFAULT);
            pso_desc.RasterizerState.CullMode = D3D12_CULL_MODE_BACK;
            pso_desc.SampleMask = UINT_MAX;
            pso_desc.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
            pso_desc.NumRenderTargets = 1;
            pso_desc.RTVFormats[0] = DXGI_FORMAT_B8G8R8A8_UNORM;
            pso_desc.SampleDesc.Count = 1;
            pso_desc.PS.pShaderBytecode = pixel_blob->GetBufferPointer();
            pso_desc.PS.BytecodeLength = pixel_blob->GetBufferSize();
            pso_desc.InputLayout = {
                input_layout,
                _countof(input_layout)
            };
            CheckSucceeded(g_device->CreateGraphicsPipelineState(&pso_desc, IID_PPV_ARGS(&pipeline_state)));

            vertex_buffer.create(1024 * 1024); // 1MB GUI buffer
            vertex_buffer.setStride(sizeof(GuiVertex));

            UINT64 bufferSize = (sizeof(GuiCB) + 255) & ~255; // 256-byte aligned

            CD3DX12_HEAP_PROPERTIES mvpHeap(D3D12_HEAP_TYPE_UPLOAD);
            CD3DX12_RESOURCE_DESC mvpBufferD = CD3DX12_RESOURCE_DESC::Buffer(bufferSize);

            CheckSucceeded(g_device->CreateCommittedResource(
                &mvpHeap,
                D3D12_HEAP_FLAG_NONE,
                &mvpBufferD,
                D3D12_RESOURCE_STATE_GENERIC_READ,
                nullptr,
                IID_PPV_ARGS(&cb)
                ));
        }

        void set_screen_size(float w, float h) {
            projection = glm::ortho(
                0.0f, w,
                h, 0.0f,
                0.0f, 1.0f
            );
        }

        void begin() {
            batches.clear();
            current_srv = UINT32_MAX;
        }

        void draw_quad(uint32_t id, float x, float y, float w, float h) {
            this->draw_quad(id, x, y, w, h, 0.0f, 0.0f, 1.0f, 1.0f);
        }

        void draw_quad(uint32_t id, float x, float y, float w, float h, float u0, float v0, float u1, float v1) {
            if (batches.empty() || batches.back().srv != id) {
                batches.push_back(GuiQuad{
                    .srv = id,
                    .vertices = {}
                });
                current_srv = id;
            }

            auto& verts = batches.back().vertices;

            float x0 = x;
            float y0 = y;
            float x1 = x + w;
            float y1 = y + h;

            // 2 Triangles

            verts.push_back({ {x0, y0}, {u0, v0}});
            verts.push_back({ {x1, y0}, {u1, v0}});
            verts.push_back({ {x1, y1}, {u1, v1} });

            verts.push_back({ {x0, y0}, {u0, v0} });
            verts.push_back({ {x1, y1}, {u1, v1} });
            verts.push_back({ {x0, y1}, {u0, v1} });
        }

        void end(ID3D12GraphicsCommandList* cmd) {
            cmd->SetPipelineState(pipeline_state.Get());
            cmd->SetGraphicsRootSignature(root_signature.Get());
            GuiCB* cbb;
            CheckSucceeded(cb->Map(0, nullptr, reinterpret_cast<void**>(&cbb)));
            cbb->projection = projection;
            cmd->SetGraphicsRootConstantBufferView(0, cb->GetGPUVirtualAddress());
            cmd->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

            auto hep = g_descriptor_heap.get_heap();
            cmd->SetDescriptorHeaps(1, &hep);

            for (auto& batch : batches) {
                if (batch.vertices.empty())
                    continue;

                // 1. Upload Vertex Data
                vertex_buffer.upload(batch.vertices.data(),
                    batch.vertices.size() * sizeof(GuiVertex)
                );

                auto vbv = vertex_buffer.view(batch.vertices.size() * sizeof(GuiVertex));
                cmd->IASetVertexBuffers(0, 1, &vbv);

                cmd->SetGraphicsRootDescriptorTable(
                    1,
                    g_descriptor_heap.get_gpu(batch.srv)
                );

                cmd->DrawInstanced(
                    (UINT)batch.vertices.size(),
                    1,
                    0,
                    0
                );
            }

            batches.clear();
        }

    private:
        Microsoft::WRL::ComPtr<ID3D12PipelineState> pipeline_state;
        Microsoft::WRL::ComPtr<ID3D12RootSignature> root_signature;
        DynamicVertexBuffer vertex_buffer;
        glm::mat4 projection;
        uint32_t current_srv;
        std::vector<GuiQuad> batches;
        ID3D12Resource* cb;
    };
}