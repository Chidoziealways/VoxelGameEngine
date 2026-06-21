//
// Created by Hanzo on 5/20/2026.
//

module;
#include <combaseapi.h>
#include <d3d12.h>
#include <d3dcompiler.h>
#include "d3dx12.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "CGlobals.h"
export module vgclient.render.EntityRenderer;


using namespace Microsoft::WRL;

import engine.entity.Entity;
#include "TextureManager.hpp"
import vgclient.render.Transform;
import vgclient.model.ModelManager;

namespace render {
    export class EntityRenderer {
        ID3D12Device* device;
        ComPtr<ID3D12Resource> mvp_cb;
        ID3D12PipelineState* pipeline_state;
        ID3D12RootSignature* root_signature;

    public:
        EntityRenderer(ID3D12Device *device) : device(device) {
            ID3DBlob* vertex_shader_blob;
            ID3DBlob* pixel_shader_blob;

            CheckSucceeded(D3DReadFileToBlob(L"assets/voxelgame/shaders/standard/vertex.cso", &vertex_shader_blob));
            CheckSucceeded(D3DReadFileToBlob(L"assets/voxelgame/shaders/standard/pixel.cso", &pixel_shader_blob));

            D3D12_INPUT_ELEMENT_DESC input_layout[] =
            {
                {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0},
                { "NORMAL",   0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
                { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 28, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
            };

            CD3DX12_DESCRIPTOR_RANGE range;
            range.Init(D3D12_DESCRIPTOR_RANGE_TYPE_SRV, 1, 0);
            CD3DX12_ROOT_PARAMETER root_params[2];
            root_params[0].InitAsConstantBufferView(0);
            root_params[1].InitAsDescriptorTable(1, &range, D3D12_SHADER_VISIBILITY_PIXEL);

            CD3DX12_STATIC_SAMPLER_DESC sampler(
        0,
        D3D12_FILTER_MIN_MAG_MIP_POINT,
        D3D12_TEXTURE_ADDRESS_MODE_WRAP,
        D3D12_TEXTURE_ADDRESS_MODE_WRAP,
        D3D12_TEXTURE_ADDRESS_MODE_WRAP
    );

            CD3DX12_ROOT_SIGNATURE_DESC root_sig_desc;
            root_sig_desc.Init(2, root_params, 1, &sampler, D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT);
            ID3DBlob* rootSignatureBlob;
            ID3DBlob* rootSignatureErrorBlob;
            CheckSucceeded(D3D12SerializeRootSignature(&root_sig_desc, D3D_ROOT_SIGNATURE_VERSION_1_0, &rootSignatureBlob, &rootSignatureErrorBlob));
            CheckSucceeded(device->CreateRootSignature(0, rootSignatureBlob->GetBufferPointer(), rootSignatureBlob->GetBufferSize(), IID_PPV_ARGS(&root_signature)));

            D3D12_GRAPHICS_PIPELINE_STATE_DESC pipeline_state_desc = {};
            pipeline_state_desc.VS.pShaderBytecode = vertex_shader_blob->GetBufferPointer();
            pipeline_state_desc.VS.BytecodeLength = vertex_shader_blob->GetBufferSize();
            pipeline_state_desc.pRootSignature = root_signature;
            pipeline_state_desc.PS.pShaderBytecode = pixel_shader_blob->GetBufferPointer();
            pipeline_state_desc.PS.BytecodeLength = pixel_shader_blob->GetBufferSize();
            pipeline_state_desc.BlendState = CD3DX12_BLEND_DESC(D3D12_DEFAULT);
            pipeline_state_desc.RasterizerState = CD3DX12_RASTERIZER_DESC(D3D12_DEFAULT);
            pipeline_state_desc.RasterizerState.CullMode = D3D12_CULL_MODE_NONE;
            pipeline_state_desc.SampleMask = UINT_MAX;
            pipeline_state_desc.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
            pipeline_state_desc.NumRenderTargets = 1;
            pipeline_state_desc.RTVFormats[0] = DXGI_FORMAT_B8G8R8A8_UNORM;
            pipeline_state_desc.SampleDesc.Count = 1;
            pipeline_state_desc.DepthStencilState = CD3DX12_DEPTH_STENCIL_DESC(D3D12_DEFAULT);
            pipeline_state_desc.DSVFormat = DXGI_FORMAT_D32_FLOAT;
            pipeline_state_desc.InputLayout = {
                input_layout,
                _countof(input_layout),
            };
            CheckSucceeded(device->CreateGraphicsPipelineState(&pipeline_state_desc, IID_PPV_ARGS(&pipeline_state)));

            UINT64 buffer_size = (sizeof(Transform) + 255) & ~255;

            CD3DX12_HEAP_PROPERTIES mvp_heap(D3D12_HEAP_TYPE_UPLOAD);
            CD3DX12_RESOURCE_DESC mvp_buffer = CD3DX12_RESOURCE_DESC::Buffer(buffer_size);
            CheckSucceeded(
                device->CreateCommittedResource(
                    &mvp_heap,
                    D3D12_HEAP_FLAG_NONE,
                    &mvp_buffer,
                    D3D12_RESOURCE_STATE_GENERIC_READ,
                    nullptr,
                    IID_PPV_ARGS(&mvp_cb)
                )
            );
        }

        void render(ID3D12GraphicsCommandList *cmd, entity::Entity* entity,  glm::mat4 &view, glm::mat4 &projection) {
            auto& pos = entity->get_position();
            auto* model = model::ModelManager::get(entity->id);
            glm::mat4 world = glm::translate(glm::mat4(1.0f), pos);
            Transform* mvp_data;
            CheckSucceeded(mvp_cb->Map(0, nullptr, reinterpret_cast<void**>(&mvp_data)));
            mvp_data->world = glm::transpose(world);
            mvp_data->view = glm::transpose(view);
            mvp_data->projection = glm::transpose(projection);
            cmd->SetPipelineState(pipeline_state);
            cmd->SetGraphicsRootSignature(root_signature);
            cmd->SetGraphicsRootConstantBufferView(0, mvp_cb->GetGPUVirtualAddress());
            auto hep = g_descriptor_heap.get_heap();
            cmd->SetDescriptorHeaps(1, &hep);
            cmd->SetGraphicsRootDescriptorTable(
                1,
                g_descriptor_heap.get_gpu(textures::TextureManager::get_entity(entity->id))
            );
            cmd->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
            for (auto& mesh : model->meshes) {
                cmd->IASetVertexBuffers(0, 1, &mesh.vbv);
                cmd->IASetIndexBuffer(&mesh.ibv);
                cmd->DrawIndexedInstanced(mesh.index_count, 1, 0, 0, 0);
            }
            mvp_cb->Unmap(0, nullptr);
        }
    };
}
