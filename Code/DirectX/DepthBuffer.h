#pragma once

#include <d3d12.h>

#include <wrl/client.h>
using Microsoft::WRL::ComPtr;

class DescriptorHeap;
class Window;

class DepthBuffer final {
public:
	DepthBuffer() = default;
	~DepthBuffer() = default;

private:
	ComPtr<ID3D12Resource>		_depthBuffer;	// レンダーターゲットリソースの配列
	D3D12_CPU_DESCRIPTOR_HANDLE _handle{};		// ディスクリプタハンドル

public:
	bool create(const DescriptorHeap& heap, const Window& window) noexcept;

	ComPtr<ID3D12Resource> depthBuffer() const noexcept;

	D3D12_CPU_DESCRIPTOR_HANDLE getCpuDescriptorHandle() const noexcept;
};