#include "DescriptorHeap.h"

#include "Device.h"

#include <cassert>

bool DescriptorHeap::create(const UINT rtvNum, const UINT dsvNum, const UINT shaderNum) noexcept {
	_shaderNum = shaderNum;

	/* ヒープの設定 */
	// レンダーターゲット用
	D3D12_DESCRIPTOR_HEAP_DESC rtvDesc{};
	rtvDesc.NumDescriptors	= rtvNum;
	rtvDesc.Type			= D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
	rtvDesc.Flags			= D3D12_DESCRIPTOR_HEAP_FLAG_NONE;

	// 深度・ステンシルバッファ用
	D3D12_DESCRIPTOR_HEAP_DESC dsvDesc{};
	dsvDesc.NumDescriptors	= dsvNum;
	dsvDesc.Type			= D3D12_DESCRIPTOR_HEAP_TYPE_DSV;
	dsvDesc.Flags			= D3D12_DESCRIPTOR_HEAP_FLAG_NONE;

	// シェーダーから使うリソース用
	D3D12_DESCRIPTOR_HEAP_DESC shaderDesc{};
	shaderDesc.NumDescriptors	= shaderNum;
	shaderDesc.Type				= D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV;
	shaderDesc.Flags			= D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE;

	// デバイスの取得
	auto* const device = Device::instance().get().Get();

	/* ディスクリプタヒープの作成 */
	// レンダーターゲット用
	HRESULT hr = device->CreateDescriptorHeap(&rtvDesc, IID_PPV_ARGS(&_rtvHeap));
	if (FAILED(hr)) {
		assert(false && "RTV ディスクリプタヒープの生成に失敗しました。");

		return false;
	}

	// 深度・ステンシルバッファ用
	hr = device->CreateDescriptorHeap(&dsvDesc, IID_PPV_ARGS(&_dsvHeap));
	if (FAILED(hr)) {
		assert(false && "DSV ディスクリプタヒープの生成に失敗しました。");

		return false;
	}

	// シェーダーから使うリソース用
	hr = device->CreateDescriptorHeap(&shaderDesc, IID_PPV_ARGS(&_shaderHeap));
	if (FAILED(hr)) {
		assert(false && "シェーダー用のディスクリプタヒープの生成に失敗しました。");

		return false;
	}

	return true;
}

ComPtr<ID3D12DescriptorHeap> DescriptorHeap::rtvHeap() const noexcept {
	if (!_rtvHeap) {
		assert(false && "RTV ディスクリプタヒープが未生成です。");

		return nullptr;
	}

	return _rtvHeap;
}

ComPtr<ID3D12DescriptorHeap> DescriptorHeap::dsvHeap() const noexcept {
	if (!_dsvHeap) {
		assert(false && "DSV ディスクリプタヒープが未生成です。");

		return nullptr;
	}

	return _dsvHeap;
}

ComPtr<ID3D12DescriptorHeap> DescriptorHeap::shaderHeap() const noexcept {
	if (!_shaderHeap) {
		assert(false && "シェーダー用のディスクリプタヒープが未生成です。");

		return nullptr;
	}

	return _shaderHeap;
}

bool DescriptorHeap::isShaderValidIndex(UINT slotIndex) const noexcept {
	if (!_shaderHeap) {
		assert(false && "シェーダー用のディスクリプタヒープが未生成です。");

		return false;
	}

	if (slotIndex <= _shaderNum) {
		assert(false && "シェーダー用のディスクリプタヒープのスロット数を超過しています");

		return false;
	}

	return true;
}