//
// Created by Hanzo on 5/16/2026.
//

#include "CGlobals.h"

ID3D12Device* g_device = nullptr;
ID3D12CommandQueue* g_copy_queue = nullptr;
Microsoft::WRL::ComPtr<ID3D12CommandAllocator> g_copy_allocator;
Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList> g_copy_list;
Microsoft::WRL::ComPtr<ID3D12CommandAllocator> g_command_allocator;
Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList> g_command_list;
Microsoft::WRL::ComPtr<ID3D12CommandQueue> g_command_queue;
ID3D12Fence* g_fence = nullptr;
UINT64 g_fence_value = 1;
DescriptorHeapManager g_descriptor_heap;