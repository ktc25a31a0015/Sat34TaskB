#include "ConstantBuffer.h"

#include "DescriptorHeap.h"
#include "Device.h"

#include <cassert>

bool ConstantBuffer::create(const DescriptorHeap& heap, UINT bufferSize, UINT descriptorIndex) noexcept {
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

	const auto res = Device::instance().get()->CreateCommittedResource(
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

	// ビューの作成
	auto heapType = heap.getType();
	if (heapType != D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV) {
		assert(false && "ディスクリプタヒープのタイプが CBV_SRV_UAV ではありません");

		return false;
	}

	// コンスタントバッファビューの設定
	D3D12_CONSTANT_BUFFER_VIEW_DESC cbvDesc{};
	cbvDesc.BufferLocation	= _constantBuffer->GetGPUVirtualAddress();
	cbvDesc.SizeInBytes		= size;

	// ディスクリプタのサイズを取得
	UINT cbvDescriptorSize = Device::instance().get()->GetDescriptorHandleIncrementSize(heap.getType());

	// ディスクリプタヒープの開始ハンドルを取得
	D3D12_CPU_DESCRIPTOR_HANDLE cpuHandle = heap.get()->GetCPUDescriptorHandleForHeapStart();
	// 指定されたインデックス分ハンドルを進める
	cpuHandle.ptr += descriptorIndex * cbvDescriptorSize;

	// コンスタントバッファビューとハンドルを関連付ける
	Device::instance().get()->CreateConstantBufferView(&cbvDesc, cpuHandle);

	// GPU用ディスクリプタハンドルを保存
	_gpuHandle = heap.get()->GetGPUDescriptorHandleForHeapStart();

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