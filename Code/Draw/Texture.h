#pragma once

#include <d3d12.h>

#include <wrl/client.h>
using Microsoft::WRL::ComPtr;

class CommandList;
class DescriptorHeap;

class Texture final {
public:
	Texture() = default;
	~Texture() = default;

private:
	ComPtr<ID3D12Resource> _texResource{};
	ComPtr<ID3D12Resource> _uploadBuffer{};
	D3D12_GPU_DESCRIPTOR_HANDLE _gpuHandle{};

public:
	bool create(const CommandList& commandList, const DescriptorHeap& heap, UINT slotIndex) noexcept;

	D3D12_GPU_DESCRIPTOR_HANDLE getGpuHandle() const noexcept { return _gpuHandle; };
};