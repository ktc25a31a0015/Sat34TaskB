#include "RenderTarget.h"

#include "Device.h"
#include "SwapChain.h"
#include "DescriptorHeap.h"

#include <cassert>
#include <dxgi1_4.h>

namespace {
	// 使用するディスクリプタヒープの種類
	constexpr D3D12_DESCRIPTOR_HEAP_TYPE heapType = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
}

bool RenderTarget::createBackBuffer(const SwapChain& swapChain) noexcept {
	const auto& desc = swapChain.getDesc();

	_renderTargets.resize(desc.BufferCount);

	// デバイスを取得
	auto* const device = Device::instance().get().Get();

	// レンダーターゲット用のハンドルを取得
	auto handle = DescriptorHeap::instance().rtvHeap()->GetCPUDescriptorHandleForHeapStart();

	// バックバッファの作成
	for (uint8_t i = 0; i < desc.BufferCount; ++i) {
		const auto hr = swapChain.get()->GetBuffer(i, IID_PPV_ARGS(&_renderTargets[i]));
		if (FAILED(hr)) {
			assert(false && "バックバッファの取得に失敗しました。");

			return false;
		}

		// レンダーターゲットビューを作成してディスクリプタヒープのハンドルと関連付ける
		device->CreateRenderTargetView(_renderTargets[i].Get(), nullptr, handle);

		// 次のハンドルへ
		handle.ptr += device->GetDescriptorHandleIncrementSize(heapType);
	}

	return true;
}

D3D12_CPU_DESCRIPTOR_HANDLE RenderTarget::getDescriptorHandle(UINT index) const noexcept {
	if (index >= _renderTargets.size() || !_renderTargets[index]) {
		assert(false && "不正なレンダーターゲットです。");
	}

	auto handle = DescriptorHeap::instance().rtvHeap()->GetCPUDescriptorHandleForHeapStart();

	// インデックスに応じてハンドルを移動
	handle.ptr += index * Device::instance().get()->GetDescriptorHandleIncrementSize(heapType);

	return handle;
}

ComPtr<ID3D12Resource> RenderTarget::get(uint32_t index) const noexcept {
	if (index >= _renderTargets.size() || !_renderTargets[index]) {
		assert(false && "不正なレンダーターゲットです。");

		return nullptr;
	}

	return _renderTargets[index];
}