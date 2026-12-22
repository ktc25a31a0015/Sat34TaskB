#pragma once

#include <d3d12.h>

#include <wrl/client.h>
using Microsoft::WRL::ComPtr;

class ConstantBuffer final {
public:
	ConstantBuffer() = default;
	~ConstantBuffer() = default;

private:
	ComPtr<ID3D12Resource> _constantBuffer{};
	D3D12_GPU_DESCRIPTOR_HANDLE _gpuHandle{};

public:
	bool create(UINT bufferSize, UINT descriptorIndex) noexcept;

	ComPtr<ID3D12Resource> constantBuffer() const noexcept;

	D3D12_GPU_DESCRIPTOR_HANDLE getGpuDescriptorHandle() const noexcept;
};