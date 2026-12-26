#pragma once

#include "../Singleton.h"

#include <d3d12.h>

#include <wrl/client.h>
using Microsoft::WRL::ComPtr;

class DescriptorHeap final : public Singleton<DescriptorHeap> {
	friend class Singleton<DescriptorHeap>;

private:
	DescriptorHeap() = default;
	~DescriptorHeap() = default;

private:
	ComPtr<ID3D12DescriptorHeap> _rtvHeap {};
	ComPtr<ID3D12DescriptorHeap> _dsvHeap{};
	ComPtr<ID3D12DescriptorHeap> _shaderHeap{};

	UINT _shaderNum = 0;

public:
	/**
	 * @brief 使用する全てのディスクリプタヒープを作成する
	 * @param rtvNum : レンダーターゲット用のディスクリプタの数
	 * @param dsvNum : 深度・ステンシルバッファ用のディスクリプタの数
	 * @param shaderNum : シェーダーから使うリソース用のディスクリプタの数
	 * @return 作成の成否
	 */
	bool create(UINT rtvNum, UINT dsvNum, UINT shaderNum) noexcept;

	ComPtr<ID3D12DescriptorHeap> rtvHeap() const noexcept;
	ComPtr<ID3D12DescriptorHeap> dsvHeap() const noexcept;
	ComPtr<ID3D12DescriptorHeap> shaderHeap() const noexcept;

	/**
	 * @return 使いたいスロット番号がシェーダー用のディスクリプタの数未満か
	 */
	bool isShaderValidIndex(UINT slotIndex) const noexcept;

	UINT shaderNum() const noexcept { return _shaderNum; }
};