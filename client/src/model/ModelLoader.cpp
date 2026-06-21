//
// Created by Hanzo on 5/20/2026.
//
module;
#include <DirectXTex.h>
#include <d3d12.h>
#include "d3dx12.h"
#include "CGlobals.h"
#include <tiny_gltf.h>
#include "pch.h"
export module vgclient.model.ModelLoader;



import std.compat;
import vgclient.model.Mesh;
import vgclient.model.Model;
import vgclient.model.ModelManager;
import vgclient.textures.TextureHandle;
#include "TextureManager.hpp"
import vgclient.textures.TextureLoader;

import Vertex;

using namespace DirectX;

namespace model {
    export class ModelLoader {
    public:
        static void load_models() {
            load_base();
        }
    private:
        static void load_base() {
            for (const auto& entry : std::filesystem::recursive_directory_iterator("assets/voxelgame/models/entity/")) {
                if (entry.is_regular_file()) {
                    tinygltf::TinyGLTF gltf;
                    tinygltf::Model model;
                    std::string err;
                    std::string warn;
                    gltf.LoadASCIIFromFile(&model, &err, &warn, entry.path().string());
                    auto pat = entry.path().stem().string();
                    std::cout << pat << std::endl;
                    load_model(resources::ResourceID::using_original_namespace(pat), model);
                }
            }
        }

        static void load_model(resources::ResourceID id, tinygltf::Model& model) {
            std::vector<Mesh> meshes;
            for (const auto& mesh : model.meshes) {
                for (const auto& primitive : mesh.primitives) {
                    const tinygltf::Accessor& accessor =
                        model.accessors[
                            primitive.attributes.find("POSITION")->second
                        ];
                    const tinygltf::BufferView& view =
                        model.bufferViews[accessor.bufferView];
                    const tinygltf::Buffer& buffer =
                        model.buffers[view.buffer];
                    const uint8_t* data =
                        buffer.data.data() +
                        view.byteOffset +
                        accessor.byteOffset;

                    size_t stride = accessor.ByteStride(view);

                    if (stride == 0)
                        stride = sizeof(float) * 3;
                    std::vector<Vertex> vertices;
                    for (size_t i = 0; i < accessor.count; i++) {
                        const float* pos =
                        reinterpret_cast<const float*>(data + stride * i);

                        Vertex v = {};

                        v.position.x = pos[0];
                        v.position.y = pos[1];
                        v.position.z = pos[2];
                        //v.normal.x = normals[i * 3 + 0];
                        //v.normal.y = normals[i * 3 + 1];
                        //v.normal.z = normals[i * 3 + 2];
                        v.normal.x = 0;
                        v.normal.y = 0;
                        v.normal.z = 0;

                        vertices.push_back(v);
                    }
                    const auto& index_accessor =
                        model.accessors[primitive.indices];
                    const auto& index_view =
                        model.bufferViews[index_accessor.bufferView];
                    const auto& index_buffer =
                        model.buffers[index_view.buffer];
                    data =
                        buffer.data.data() +
                            view.byteOffset +
                                accessor.byteOffset;
                    std::vector<uint32_t> indexlls;
                    for (size_t i = 0; i < index_accessor.count; ++i) {
                        uint32_t index = 0;

                        switch (index_accessor.componentType) {
                            case TINYGLTF_COMPONENT_TYPE_UNSIGNED_BYTE:
                                index = reinterpret_cast<const uint8_t*>(data)[i];
                                break;

                            case TINYGLTF_COMPONENT_TYPE_UNSIGNED_SHORT:
                                index = reinterpret_cast<const uint16_t*>(data)[i];
                                break;

                            case TINYGLTF_COMPONENT_TYPE_UNSIGNED_INT:
                                index = reinterpret_cast<const uint32_t*>(data)[i];
                                break;

                            default:
                                throw std::runtime_error("Unsupported index type");
                        }
                        indexlls.push_back(index);
                    }
                    auto me = Mesh();
                    upload(&me, vertices, indexlls);
                    meshes.push_back(me);
                }
            }
            auto* mod = new Model();
            mod->meshes = meshes;
            ModelManager::add_model(id, mod);
        }

        static void upload(Mesh* mesh, std::vector<Vertex> vertices, std::vector<uint32_t> indices) {
            auto& vertex_buffer = mesh->vertex_buffer;
            auto& index_buffer = mesh->index_buffer;
            auto& vbv = mesh->vbv;
            auto& ibv = mesh->ibv;

#pragma region Vertex
            UINT64 vertex_buffer_size = vertices.size() * sizeof(Vertex);
            CD3DX12_HEAP_PROPERTIES heap_props(D3D12_HEAP_TYPE_UPLOAD);
            auto desc = CD3DX12_RESOURCE_DESC::Buffer(vertex_buffer_size);
            CheckSucceeded(
                g_device->CreateCommittedResource(
                    &heap_props,
                    D3D12_HEAP_FLAG_NONE,
                    &desc,
                    D3D12_RESOURCE_STATE_GENERIC_READ,
                    nullptr,
                    IID_PPV_ARGS(&vertex_buffer)
                )
            );

            UINT8* vertex_data_begin;
            CD3DX12_RANGE read_range(0, 0);
            CheckSucceeded(vertex_buffer->Map(0, &read_range, reinterpret_cast<void**>(&vertex_data_begin)));
            memcpy(vertex_data_begin, vertices.data(), vertices.size() * sizeof(Vertex));
            vertex_buffer->Unmap(0, nullptr);
            vbv.BufferLocation = vertex_buffer->GetGPUVirtualAddress();
            vbv.StrideInBytes = sizeof(Vertex);
            vbv.SizeInBytes = vertex_buffer_size;
#pragma endregion

#pragma region Index
            UINT64 index_buffer_size = indices.size() * sizeof(uint32_t);
            CD3DX12_HEAP_PROPERTIES heap_props_i(D3D12_HEAP_TYPE_UPLOAD);
            desc = CD3DX12_RESOURCE_DESC::Buffer(index_buffer_size);
            CheckSucceeded(
                g_device->CreateCommittedResource(
                    &heap_props_i,
                    D3D12_HEAP_FLAG_NONE,
                    &desc,
                    D3D12_RESOURCE_STATE_GENERIC_READ,
                    nullptr,
                    IID_PPV_ARGS(&index_buffer))
            );
            UINT8* index_data_begin;
            read_range = CD3DX12_RANGE(0, 0);
            CheckSucceeded(index_buffer->Map(0, &read_range, reinterpret_cast<void**>(&index_data_begin)));
            memcpy(index_data_begin, indices.data(), indices.size() * sizeof(uint32_t));
            index_buffer->Unmap(0, nullptr);
            ibv.BufferLocation = index_buffer->GetGPUVirtualAddress();
            ibv.SizeInBytes = index_buffer_size;
            ibv.Format = DXGI_FORMAT_R32_UINT;
            mesh->index_count = (UINT)indices.size();
#pragma endregion
        }
    };
}
