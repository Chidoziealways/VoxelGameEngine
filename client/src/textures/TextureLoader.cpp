//
// Created by Hanzo on 5/12/2026.
//
module;
#include <d3d12.h>
#include "d3dx12.h"
#include <DirectXTex.h>
#include "CGlobals.h"
export module vgclient.textures.TextureLoader;
using namespace DirectX;

using namespace Microsoft::WRL;

import std.compat;

namespace fs = std::filesystem;
import engine.events.EventBus;
import engine;
import vgclient.events.TextureLoadEvent;

namespace textures {
    export class TextureLoader {
        static inline std::vector<Microsoft::WRL::ComPtr<ID3D12Resource>> m_owned{};
    public:
        static uint32_t load_texture_array(std::vector<ScratchImage>& images, std::vector<TexMetadata> metadata) {
            debug_log_client(std::format(L"&g_device = {}\n", (void*)&g_device));
            debug_log_client(std::format(L"g_device = {}\n", (void*)g_device));
            CheckSucceeded(g_command_allocator->Reset());
            CheckSucceeded(g_command_list->Reset(g_command_allocator.Get(), nullptr));
            ComPtr<ID3D12Resource> texture;
            ComPtr<ID3D12Resource> uploadHeap;

            // ScratchImage image;
            // TexMetadata metadata;
            HRESULT hr;
            // hr = LoadFromWICFile(path.c_str(), WIC_FLAGS_NONE, &metadata, image);
            // CheckSucceeded(hr);
            D3D12_RESOURCE_DESC texDesc = {};
            texDesc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
            texDesc.Width = metadata[0].width;
            texDesc.Height = metadata[0].height;
            texDesc.MipLevels = 1;
            texDesc.DepthOrArraySize = images.size();
            texDesc.Format = metadata[0].format;
            texDesc.SampleDesc.Count = 1;
            texDesc.SampleDesc.Quality = 0;
            texDesc.Alignment = 0;
            texDesc.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
            texDesc.Flags = D3D12_RESOURCE_FLAG_NONE;
            CD3DX12_HEAP_PROPERTIES heap(D3D12_HEAP_TYPE_DEFAULT);

            hr = g_device->CreateCommittedResource(
                &heap,
                D3D12_HEAP_FLAG_NONE,
                &texDesc,
                D3D12_RESOURCE_STATE_COPY_DEST,
                nullptr,
                IID_PPV_ARGS(&texture)
            ); CheckSucceeded(hr);

            if (images.empty()) throw std::invalid_argument("Images Must NOT Be empty!");

            const auto& base_meta = metadata[0];

            ScratchImage master;
            hr = master.Initialize2D(
                base_meta.format,
                base_meta.width,
                base_meta.height,
                images.size(),
                1
                ); CheckSucceeded(hr);

            for (size_t i = 0; i < images.size(); ++i) {
                const Image* src_image = images[i].GetImage(0,0,0);
                const Image* dest_image = master.GetImage(0,i,0);
                if (!src_image || !dest_image) throw std::logic_error("Either SrcImage or DestImage r null");
                uint8_t* sptr = src_image->pixels;
                uint8_t* dptr = dest_image->pixels;

                for (size_t y = 0; y < base_meta.height; ++y) {
                    memcpy(dptr, sptr, src_image->rowPitch);
                    sptr+=src_image->rowPitch;
                    dptr+=dest_image->rowPitch;
                }
            }

            std::vector<D3D12_SUBRESOURCE_DATA> sub_resources;

            const auto& master_meta = master.GetMetadata();

            UINT numSubresources = texture->GetDesc().MipLevels * texture->GetDesc().DepthOrArraySize;

            hr = PrepareUpload(
                g_device,
                master.GetImages(),
                master.GetImageCount(),
                master_meta,
                sub_resources
            ); CheckSucceeded(hr);

            UINT64 uploadSize = GetRequiredIntermediateSize(texture.Get(), 0, numSubresources);

            CD3DX12_HEAP_PROPERTIES heapProps(D3D12_HEAP_TYPE_UPLOAD);

            auto bufferDesc = CD3DX12_RESOURCE_DESC::Buffer(uploadSize);

            hr = g_device->CreateCommittedResource(
                &heapProps,
                D3D12_HEAP_FLAG_NONE,
                &bufferDesc,
                D3D12_RESOURCE_STATE_GENERIC_READ,
                nullptr,
                IID_PPV_ARGS(&uploadHeap)
            );

            CheckSucceeded(hr);

            assert(sub_resources.size() == numSubresources);


            UpdateSubresources(
        g_command_list.Get(),
        texture.Get(),
        uploadHeap.Get(),
        0,
        0,
        numSubresources,
        sub_resources.data()
    );

            m_owned.push_back(texture);

            //         auto barrier = CD3DX12_RESOURCE_BARRIER::Transition(
            //         texture.Get(),  D3D12_RESOURCE_STATE_COPY_DEST,
            // D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
            //
            //         g_command_list->ResourceBarrier(1, &barrier);

            //TextureManager::add_texture(wstring_to_string(path), handle);

            auto barrier = CD3DX12_RESOURCE_BARRIER::Transition(
                texture.Get(),
                D3D12_RESOURCE_STATE_COPY_DEST,
                D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,
                D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES
            );

            g_command_list->ResourceBarrier(1, &barrier);

            uint32_t srIndex = g_descriptor_heap.allocate_srv();

            D3D12_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
            srvDesc.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
            srvDesc.Format = texture->GetDesc().Format;
            srvDesc.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2DARRAY;
            srvDesc.Texture2DArray.ArraySize = texture->GetDesc().DepthOrArraySize;
            srvDesc.Texture2DArray.MostDetailedMip = 0;
            srvDesc.Texture2DArray.MipLevels = texture->GetDesc().MipLevels;
            srvDesc.Texture2DArray.FirstArraySlice = 0;
            srvDesc.Texture2DArray.PlaneSlice = 0;
            srvDesc.Texture2DArray.ResourceMinLODClamp = 0.0f;

            g_device->CreateShaderResourceView(texture.Get(), &srvDesc, g_descriptor_heap.get_cpu(srIndex));

            g_command_list->Close();

            ID3D12CommandList* lists[] = { g_command_list.Get() };

            g_command_queue->ExecuteCommandLists(1, lists);

            const UINT64 fenceToWaitFor = g_fence_value;

            g_command_queue->Signal(g_fence, fenceToWaitFor);
            g_fence_value++;
            if (g_fence->GetCompletedValue() < fenceToWaitFor) {
                HANDLE event_handle = CreateEvent(nullptr, FALSE, FALSE, nullptr);

                g_fence->SetEventOnCompletion(fenceToWaitFor, event_handle);

                WaitForSingleObject(event_handle, INFINITE);

                CloseHandle(event_handle);
            }
            g_command_allocator->Reset();
            g_command_list->Reset(g_command_allocator.Get(), nullptr);

            return srIndex;
        }

        static uint32_t load_texture(ScratchImage &image, TexMetadata &metadata) {
            g_command_list->Close();
            g_command_allocator->Reset();
            g_command_list->Reset(g_command_allocator.Get(), nullptr);
            ComPtr<ID3D12Resource> texture;
            ComPtr<ID3D12Resource> uploadHeap;

            D3D12_RESOURCE_DESC texDesc = {};
            texDesc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
            texDesc.Width = metadata.width;
            texDesc.Height = metadata.height;
            texDesc.MipLevels = 1;
            texDesc.DepthOrArraySize = 1;
            texDesc.Format = metadata.format;
            texDesc.SampleDesc.Count = 1;
            texDesc.SampleDesc.Quality = 0;
            texDesc.Alignment = 0;
            texDesc.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
            texDesc.Flags = D3D12_RESOURCE_FLAG_NONE;
            CD3DX12_HEAP_PROPERTIES heap(D3D12_HEAP_TYPE_DEFAULT);

            CheckSucceeded(g_device->CreateCommittedResource(
                &heap,
                D3D12_HEAP_FLAG_NONE,
                &texDesc,
                D3D12_RESOURCE_STATE_COPY_DEST,
                nullptr,
                IID_PPV_ARGS(&texture)
            ));

            std::vector<D3D12_SUBRESOURCE_DATA> sub_resources;
            UINT numSubresources = texture->GetDesc().MipLevels * texture->GetDesc().DepthOrArraySize;

            CheckSucceeded(PrepareUpload(
                g_device,
                image.GetImages(),
                image.GetImageCount(),
                metadata,
                sub_resources
            ));;

            UINT64 uploadSize = GetRequiredIntermediateSize(texture.Get(), 0, numSubresources);

            CD3DX12_HEAP_PROPERTIES heapProps(D3D12_HEAP_TYPE_UPLOAD);

            auto bufferDesc = CD3DX12_RESOURCE_DESC::Buffer(uploadSize);

            CheckSucceeded(g_device->CreateCommittedResource(
                &heapProps,
                D3D12_HEAP_FLAG_NONE,
                &bufferDesc,
                D3D12_RESOURCE_STATE_GENERIC_READ,
                nullptr,
                IID_PPV_ARGS(&uploadHeap)
            ));

            UpdateSubresources(
        g_command_list.Get(),
        texture.Get(),
        uploadHeap.Get(),
        0,
        0,
        numSubresources,
        sub_resources.data()
    );
            m_owned.push_back(texture);

            //         auto barrier = CD3DX12_RESOURCE_BARRIER::Transition(
            //         texture.Get(),  D3D12_RESOURCE_STATE_COPY_DEST,
            // D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
            //
            //         g_command_list->ResourceBarrier(1, &barrier);

            //TextureManager::add_texture(wstring_to_string(path), handle);

            auto barrier = CD3DX12_RESOURCE_BARRIER::Transition(
                texture.Get(),
                D3D12_RESOURCE_STATE_COPY_DEST,
                D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,
                D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES
            );

            g_command_list->ResourceBarrier(1, &barrier);

            uint32_t srIndex = g_descriptor_heap.allocate_srv();

            D3D12_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
            srvDesc.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
            srvDesc.Format = texture->GetDesc().Format;
            srvDesc.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D;
            srvDesc.Texture2DArray.ArraySize = texture->GetDesc().DepthOrArraySize;
            srvDesc.Texture2DArray.MostDetailedMip = 0;
            srvDesc.Texture2DArray.MipLevels = texture->GetDesc().MipLevels;
            srvDesc.Texture2DArray.FirstArraySlice = 0;
            srvDesc.Texture2DArray.PlaneSlice = 0;
            srvDesc.Texture2DArray.ResourceMinLODClamp = 0.0f;

            g_device->CreateShaderResourceView(texture.Get(), &srvDesc, g_descriptor_heap.get_cpu(srIndex));

            g_command_list->Close();

            ID3D12CommandList* lists[] = { g_command_list.Get() };

            g_command_queue->ExecuteCommandLists(1, lists);

            const UINT64 fenceToWaitFor = g_fence_value;

            g_command_queue->Signal(g_fence, fenceToWaitFor);
            g_fence_value++;
            if (g_fence->GetCompletedValue() < fenceToWaitFor) {
                HANDLE event_handle = CreateEvent(nullptr, FALSE, FALSE, nullptr);

                g_fence->SetEventOnCompletion(fenceToWaitFor, event_handle);

                WaitForSingleObject(event_handle, INFINITE);

                CloseHandle(event_handle);
            }
            g_command_allocator->Reset();
            g_command_list->Reset(g_command_allocator.Get(), nullptr);

            return srIndex;
        }

        static void load_textures() {
            client::events::TextureLoadEvent event {};
            debug_log_client(L"Loading Textures M");
            engine::events::EventBus::publish<client::events::TextureLoadEvent>(event);
        }
    };
}
