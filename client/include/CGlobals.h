//
// Created by Hanzo on 5/12/2026.
//

#pragma once
#include "pch.h"
#include <d3d12.h>
#include "d3dx12.h"
#include <combaseapi.h>
class DescriptorHeapManager
{
public:
    void Init(ID3D12Device* device, UINT maxDescriptors)
    {
        m_device = device;
        m_max = maxDescriptors;

        D3D12_DESCRIPTOR_HEAP_DESC desc = {};
        desc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV;
        desc.NumDescriptors = maxDescriptors;
        desc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE;

        CheckSucceeded(m_device->CreateDescriptorHeap(&desc, IID_PPV_ARGS(&m_heap)));

        m_descriptorSize =
            m_device->GetDescriptorHandleIncrementSize(
                D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV
            );

        m_cpuStart = m_heap->GetCPUDescriptorHandleForHeapStart();
        m_gpuStart = m_heap->GetGPUDescriptorHandleForHeapStart();
    }

    uint32_t allocate_srv()
    {
        return m_next++;
    }

    D3D12_CPU_DESCRIPTOR_HANDLE get_cpu(uint32_t index)
    {
        return CD3DX12_CPU_DESCRIPTOR_HANDLE(
            m_cpuStart,
            index,
            m_descriptorSize
        );
    }

    D3D12_GPU_DESCRIPTOR_HANDLE get_gpu(uint32_t index)
    {
        return CD3DX12_GPU_DESCRIPTOR_HANDLE(
            m_gpuStart,
            index,
            m_descriptorSize
        );
    }

    ID3D12DescriptorHeap* get_heap() const { return m_heap.Get(); }

private:
    ID3D12Device* m_device = nullptr;
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> m_heap;

    D3D12_CPU_DESCRIPTOR_HANDLE m_cpuStart{};
    D3D12_GPU_DESCRIPTOR_HANDLE m_gpuStart{};

    UINT m_descriptorSize = 0;
    UINT m_max = 0;
    uint32_t m_next = 0;
};

extern ID3D12Device* g_device;
extern ID3D12CommandQueue* g_copy_queue;
extern Microsoft::WRL::ComPtr<ID3D12CommandAllocator> g_copy_allocator;
extern Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList> g_copy_list;
extern Microsoft::WRL::ComPtr<ID3D12CommandAllocator> g_command_allocator;
extern Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList> g_command_list;
extern Microsoft::WRL::ComPtr<ID3D12CommandQueue> g_command_queue;
extern ID3D12Fence* g_fence;
extern UINT64 g_fence_value;
extern DescriptorHeapManager g_descriptor_heap;

