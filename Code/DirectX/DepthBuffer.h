#pragma once

#include "Device.h"
#include "DescriptorHeap.h"
#include "../Window/Window.h"

#include <wrl/client.h>

using Microsoft::WRL::ComPtr;

class DepthBuffer final {
public:
	DepthBuffer() = default;
	~DepthBuffer() = default;

private:
	ComPtr<ID3D12Resource>		_depthBuffer;	// レンダーターゲットリソースの配列
	D3D12_CPU_DESCRIPTOR_HANDLE _handle{};		// ディスクリプタハンドル

public:
	bool create(const Device& device, const DescriptorHeap& heap, const Window& window) noexcept;

	ComPtr<ID3D12Resource> depthBuffer() const noexcept;

	D3D12_CPU_DESCRIPTOR_HANDLE getCpuDescriptorHandle() const noexcept;
};