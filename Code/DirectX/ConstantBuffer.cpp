#include "ConstantBuffer.h"

#include "DescriptorHeap.h"
#include "Device.h"

#include <cassert>

bool ConstantBuffer::create(UINT bufferSize, UINT descriptorIndex) noexcept {
	// アライメント済みのサイズの計算
	const auto size = (bufferSize + 255) & ~255;

	// バッファリソースの作成
	D3D12_HEAP_PROPERTIES heapProps{};
	heapProps.Type	= D3D12_HEAP_TYPE_UPLOAD;

	D3D12_RESOURCE_DESC resourceDesc{};
	resourceDesc.Dimension			= D3D12_RESOURCE_DIMENSION_BUFFER;
	resourceDesc.Width				= size;
	resourceDesc.Height				= 1;
	resourceDesc.DepthOrArraySize	= 1;
	resourceDesc.MipLevels			= 1;
	resourceDesc.Format				= DXGI_FORMAT_UNKNOWN;
	resourceDesc.SampleDesc.Count	= 1;
	resourceDesc.Layout				= D3D12_TEXTURE_LAYOUT_ROW_MAJOR;

	// デバイスを取得
	ID3D12Device* const device = Device::instance().get().Get();

	const auto res = device->CreateCommittedResource(
		&heapProps,
		D3D12_HEAP_FLAG_NONE,
		&resourceDesc,
		D3D12_RESOURCE_STATE_GENERIC_READ,
		nullptr,
		IID_PPV_ARGS(&_constantBuffer)
	);
	if (FAILED(res)) {
		assert(false && "コンスタントバッファの作成に失敗しました。");
		
		return false;
	}

	// コンスタントバッファビューの設定
	D3D12_CONSTANT_BUFFER_VIEW_DESC cbvDesc{};
	cbvDesc.BufferLocation	= _constantBuffer->GetGPUVirtualAddress();
	cbvDesc.SizeInBytes		= size;

	// ディスクリプタヒープを取得
	ID3D12DescriptorHeap* const heap = DescriptorHeap::instance().shaderHeap().Get();

	// ディスクリプタのサイズを取得
	UINT cbvDescriptorSize = device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);

	// ディスクリプタヒープの開始ハンドルを取得
	D3D12_CPU_DESCRIPTOR_HANDLE cpuHandle = heap->GetCPUDescriptorHandleForHeapStart();
	// 指定されたインデックス分ハンドルを進める
	cpuHandle.ptr += descriptorIndex * cbvDescriptorSize;

	// コンスタントバッファビューとハンドルを関連付ける
	Device::instance().get()->CreateConstantBufferView(&cbvDesc, cpuHandle);

	// GPU用ディスクリプタハンドルを保存
	_gpuHandle = heap->GetGPUDescriptorHandleForHeapStart();

	// 指定されたインデックス分ハンドルを進める
	_gpuHandle.ptr += descriptorIndex * cbvDescriptorSize;

	return true;
}

ComPtr<ID3D12Resource> ConstantBuffer::constantBuffer() const noexcept {
	if (!_constantBuffer) {
		assert(false && "コンスタントバッファが未作成です。");

		return nullptr;
	}

	return _constantBuffer;
}

D3D12_GPU_DESCRIPTOR_HANDLE ConstantBuffer::getGpuDescriptorHandle() const noexcept {
	if (!_constantBuffer) {
		assert(false && "コンスタントバッファが未作成です。");

		return {};
	}

	return _gpuHandle;
}