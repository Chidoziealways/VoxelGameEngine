//
// Created by Hanzo on 4/7/2026.
//
module;
#include <combaseapi.h>
#include <d3d12.h>
#include "d3dx12.h"
#include "pch.h"
#include <dxgi.h>
#include <dxgi1_2.h>
#include <dxgi1_3.h>
#include <dxgi1_4.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "CGlobals.h"
export module vgclient.render.Renderer;

import Vertex;
import world.WorldVertex;

#include "Blocks.hpp"


import vgclient.camera.Camera;
import engine.entity.Entity;
import vgclient.render.EntityRenderer;
import vgclient.render.WorldRenderer;
import vgclient.gui.GuiRenderer;
import vgclient.gui.Widget;
import engine;
import vgclient.world.RenderChunk;

namespace render {
    enum {
        FRAMES = 3
    };

    export class Renderer {
    public:
        INT width;
        INT height;
        HWND window;

        Renderer(INT width, INT height, HWND hwnd) :
        width(width),
        height(height),
        viewPort(0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height)),
        scissorsRect(0, 0, static_cast<LONG>(width), static_cast<LONG>(height)),
        window(hwnd)
        {
            HRESULT hResult;

            hResult = D3D12GetDebugInterface(IID_PPV_ARGS(&debugInterface));
            CheckSucceeded(hResult);
            debugInterface->EnableDebugLayer();

            hResult = CreateDXGIFactory1(IID_PPV_ARGS(&dxgiFactory));
            CheckSucceeded(hResult);

            hResult = D3D12CreateDevice(nullptr, D3D_FEATURE_LEVEL_12_1, IID_PPV_ARGS(&g_device));
            CheckSucceeded(hResult);
            device = g_device;
            debug_log_client(std::format(L"&g_device = {}\n", (void*)&g_device));
            debug_log_client(std::format(L"g_device = {}\n", (void*)g_device));

            device->QueryInterface(IID_PPV_ARGS(&infoQueue));
            infoQueue->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_ERROR, TRUE);

            D3D12_COMMAND_QUEUE_DESC commandQueueDesc = {};
            commandQueueDesc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
            hResult = device->CreateCommandQueue(&commandQueueDesc, IID_PPV_ARGS(&g_command_queue));
            CheckSucceeded(hResult);
            commandQueue = g_command_queue.Get();

            D3D12_COMMAND_QUEUE_DESC copyCommandQueueDesc = {};
            copyCommandQueueDesc.Type = D3D12_COMMAND_LIST_TYPE_COPY;
            hResult = g_device->CreateCommandQueue(&copyCommandQueueDesc, IID_PPV_ARGS(&g_copy_queue));
            CheckSucceeded(hResult);

            hResult = g_device->CreateCommandAllocator(
                D3D12_COMMAND_LIST_TYPE_COPY,
                IID_PPV_ARGS(&g_copy_allocator)
                );
            CheckSucceeded(hResult);

            // hResult = g_device->CreateCommandList(
            //     0,
            //     D3D12_COMMAND_LIST_TYPE_COPY,
            //     g_copy_allocator.Get(),
            //     nullptr,
            //     IID_PPV_ARGS(&g_copy_list)
            //     );
            // CheckSucceeded(hResult);
            //
            // g_copy_list->Close();

            g_descriptor_heap.Init(g_device, 10000);

            DXGI_SWAP_CHAIN_DESC1 swapChainDesc = {};
            swapChainDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
            swapChainDesc.SampleDesc.Count = 1;
            swapChainDesc.BufferCount = FRAMES;
            swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
            IDXGISwapChain1* oldSwapChain;
            hResult = dxgiFactory->CreateSwapChainForHwnd(commandQueue, hwnd, &swapChainDesc, 0, 0, &oldSwapChain);
            CheckSucceeded(hResult);

            hResult = oldSwapChain->QueryInterface(IID_PPV_ARGS(&swapChain));
            CheckSucceeded(hResult);

            {
                D3D12_DESCRIPTOR_HEAP_DESC rtvHeapDesc = {};
                rtvHeapDesc.NumDescriptors = FRAMES;
                rtvHeapDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
                rtvHeapDesc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;
                hResult = device->CreateDescriptorHeap(&rtvHeapDesc, IID_PPV_ARGS(&rtvHeap));
                CheckSucceeded(hResult);
                rtvDescriptorSize = device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
            }

            {
                D3D12_DESCRIPTOR_HEAP_DESC dsv_heap_desc = {};
                dsv_heap_desc.NumDescriptors = 1;
                dsv_heap_desc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_DSV;
                dsv_heap_desc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;
                CheckSucceeded(device->CreateDescriptorHeap(&dsv_heap_desc, IID_PPV_ARGS(&dsv_heap)));
                dsv_handle = dsv_heap->GetCPUDescriptorHandleForHeapStart();
            }

            CD3DX12_CPU_DESCRIPTOR_HANDLE rtvHandle(rtvHeap->GetCPUDescriptorHandleForHeapStart());

            for (size_t frame = 0; frame < FRAMES; frame++) {
                hResult = swapChain->GetBuffer(frame, IID_PPV_ARGS(&renderTargets[frame]));
                CheckSucceeded(hResult);
                device->CreateRenderTargetView(renderTargets[frame], nullptr, rtvHandle);
                rtvHandle.Offset(1, rtvDescriptorSize);
            }

            D3D12_RESOURCE_DESC depthDesc = {};
            depthDesc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
            depthDesc.Width = width;
            depthDesc.Height = height;
            depthDesc.DepthOrArraySize = 1;
            depthDesc.MipLevels = 1;
            depthDesc.Format = DXGI_FORMAT_D32_FLOAT;
            depthDesc.SampleDesc.Count = 1;
            depthDesc.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
            depthDesc.Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL;

            D3D12_CLEAR_VALUE clearValue = {};
            clearValue.Format = DXGI_FORMAT_D32_FLOAT;
            clearValue.DepthStencil.Depth = 1.0f;
            clearValue.DepthStencil.Stencil = 0;

            auto heap_props_dsv = CD3DX12_HEAP_PROPERTIES(D3D12_HEAP_TYPE_DEFAULT);
            CheckSucceeded(device->CreateCommittedResource(
                &heap_props_dsv,
                D3D12_HEAP_FLAG_NONE,
                &depthDesc,
                D3D12_RESOURCE_STATE_DEPTH_WRITE,
                &clearValue,
                IID_PPV_ARGS(&depth_buffer)
            ));

            D3D12_DEPTH_STENCIL_VIEW_DESC dsvDesc = {};
            dsvDesc.Format = DXGI_FORMAT_D32_FLOAT;
            dsvDesc.ViewDimension = D3D12_DSV_DIMENSION_TEXTURE2D;
            dsvDesc.Flags = D3D12_DSV_FLAG_NONE;

            device->CreateDepthStencilView(
                depth_buffer.Get(),
                &dsvDesc,
                dsv_handle
            );

            hResult = device->CreateCommandAllocator(commandQueueDesc.Type, IID_PPV_ARGS(&g_command_allocator));
            CheckSucceeded(hResult);
            commandAllocator = g_command_allocator.Get();

            blockRenderer = std::make_unique<WorldRenderer>(width, height, device);
            entity_renderer = std::make_unique<EntityRenderer>(device);
            gui_renderer = std::make_unique<gui::GuiRenderer>();

            hResult = device->CreateCommandList(0, commandQueueDesc.Type, commandAllocator, nullptr, IID_PPV_ARGS(&g_command_list));
            commandList = g_command_list.Get();
            CheckSucceeded(hResult);

            hResult = commandList->Close();
             CheckSucceeded(hResult);

            {
                hResult = device->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&fence));
                CheckSucceeded(hResult);

                fenceEvent = CreateEvent(nullptr, FALSE, FALSE, nullptr);
                if (fenceEvent == nullptr) {
                    hResult = HRESULT_FROM_WIN32(GetLastError());
                    CheckSucceeded(hResult);
                }
                g_fence = fence;
                WaitForPreviousFrame();
            }
        }

        void buildMesh(world::RenderChunk* chunk, std::vector<world::WorldVertex>& vertices, std::vector<uint32_t>& indices) {
            blockRenderer->BuildMesh(chunk, vertices, indices);
        }

        ~Renderer() {
            WaitForPreviousFrame();
            CloseHandle(fenceEvent);
        }

        void Render(const std::vector<world::RenderChunk*>& chunks, const std::vector<entity::Entity*>& entities, player::camera::Camera* camera, const FLOAT* clearColor = nullptr) {
            static constexpr FLOAT defaultClearColor[4] = {1,0,0,1};
            if (!clearColor) clearColor = defaultClearColor;
            //DebugLog(std::format(L"Camera Pos: {}, {}, {}\n", camera->pos.x, camera->pos.y, camera->pos.z));
            glm::mat4 view;
            if (camera)
                view = camera->getViewMatrix();
            else
                debug_log_client(L"Camera is Null (Not Neccessarily an Error or else it would except)\n");

            //if (chunks.empty())
              //  DebugLog(L"Chunks is Empty!! (Not Neccessarily an Error or else it would except)\n");

            // if (entities.empty())
            //     DebugLog(L"Entities is Empty!! (Not Neccessarily an Error or else it would except)\n");

            //gui_renderer->set_screen_size(width, height);

            glm::mat4 projection = glm::perspectiveFovLH_ZO(
                glm::radians(70.0f),
                static_cast<float>(width),
                static_cast<float>(height),
                0.1f,
                1000.0f);

            CheckSucceeded(commandList->Close());
            CheckSucceeded(commandAllocator->Reset());

            CheckSucceeded(commandList->Reset(commandAllocator, nullptr));

            CD3DX12_CPU_DESCRIPTOR_HANDLE currentRenderTargetDescriptor(rtvHeap->GetCPUDescriptorHandleForHeapStart(), frame, rtvDescriptorSize);
            commandList->RSSetViewports(1, &viewPort);
            commandList->RSSetScissorRects(1, &scissorsRect);

            auto barrier = CD3DX12_RESOURCE_BARRIER::Transition(renderTargets[frame], D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_RENDER_TARGET);
            commandList->ResourceBarrier(1, &barrier);

            commandList->OMSetRenderTargets(1, &currentRenderTargetDescriptor, FALSE, nullptr);
            commandList->ClearRenderTargetView(currentRenderTargetDescriptor, clearColor, 0, nullptr);
            commandList->ClearDepthStencilView(dsv_handle, D3D12_CLEAR_FLAG_DEPTH, 1.0f, 0, 0, nullptr);
            for (auto x : chunks) {
                blockRenderer->Render(commandList, *x, view, projection);
            }
            // for (auto* ent : entities)
            //     entity_renderer->render(commandList, ent, view, projection);
            //
            // gui_renderer->begin();
            // for (auto* widg : widgets)
            //     widg->render(gui_renderer.get());
            // gui_renderer->end(commandList);
            barrier = CD3DX12_RESOURCE_BARRIER::Transition(renderTargets[frame], D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PRESENT);
            commandList->ResourceBarrier(1, &barrier);

            commandList->Close();

            ID3D12CommandList* commandLists[] = { commandList };
            commandQueue->ExecuteCommandLists(1, commandLists);

            swapChain->Present(1,0);
            WaitForPreviousFrame();

            CheckSucceeded(commandAllocator->Reset());

            CheckSucceeded(commandList->Reset(commandAllocator, nullptr));
        }

        void add_widget(gui::Widget* widg) {
            widgets.push_back(widg);
        }

        void remove_widget(gui::Widget* widg) {
            widgets.erase(std::ranges::remove(widgets, widg).begin());
        }

    private:
        ID3D12Device* device;
        IDXGISwapChain3* swapChain;
        CD3DX12_VIEWPORT viewPort;
        CD3DX12_RECT scissorsRect;
        IDXGIFactory2* dxgiFactory;
        ID3D12CommandQueue* commandQueue;
        ID3D12CommandAllocator* commandAllocator;
        ID3D12RootSignature* rootSignature;
        ID3D12Debug* debugInterface;
        ID3D12InfoQueue* infoQueue;
        std::unique_ptr<WorldRenderer> blockRenderer;
        std::unique_ptr<EntityRenderer> entity_renderer;
        std::unique_ptr<gui::GuiRenderer> gui_renderer;
        std::vector<gui::Widget*> widgets;
        ID3D12DescriptorHeap* rtvHeap;
        ID3D12PipelineState* pipelineState;
        ID3D12Resource* renderTargets[FRAMES];
        Microsoft::WRL::ComPtr<ID3D12Resource> depth_buffer;
        Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> dsv_heap;
        D3D12_CPU_DESCRIPTOR_HANDLE dsv_handle;
        ID3D12GraphicsCommandList* commandList;
        UINT rtvDescriptorSize;
        D3D12_CPU_DESCRIPTOR_HANDLE rtvDescriptors[FRAMES];

        UINT frame;
        HANDLE fenceEvent;
        ID3D12Fence* fence;

        void WaitForPreviousFrame() {
            const UINT64 fencel = g_fence_value;
            HRESULT hResult;
            hResult = commandQueue->Signal(fence, fencel);
            CheckSucceeded(hResult);
            g_fence_value++;

            if (fence->GetCompletedValue() < fencel) {
                hResult = fence->SetEventOnCompletion(fencel, fenceEvent);
                CheckSucceeded(hResult);
                WaitForSingleObject(fenceEvent, INFINITE);
            }

            frame = swapChain->GetCurrentBackBufferIndex();
        }
    };
}
