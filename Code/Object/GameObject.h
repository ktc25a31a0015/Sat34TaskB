#pragma once

#include "../DirectX/ConstantBuffer.h"

#include <concepts>
#include <DirectXMath.h>

/**
 * @brief 自身のシェーダーヒープのスロットとテクスチャ用の２つのスロットを使用する
 */
class GameObject final {
public:
	GameObject() = default;
	~GameObject() = default;

	// コピーを明示的に禁止する
	GameObject(const GameObject&) = delete;
	GameObject& operator=(const GameObject&) = delete;

	// ムーブを明示的に許可する
	GameObject(GameObject&&) = default;
	GameObject& operator=(GameObject&&) = default;

public:
	struct ConstBufferData {
		DirectX::XMMATRIX _world{};
		DirectX::XMFLOAT4 _color{};
	};

private:
	DirectX::XMMATRIX _world = DirectX::XMMatrixIdentity();
	DirectX::XMFLOAT4 _color = DirectX::XMFLOAT4(1.f, 1.f, 1.f, 1.f);

	float _move{}; // 移動用

	UINT _slotIndex = 0;

	ConstantBuffer _bufferInstance{};

	D3D12_GPU_DESCRIPTOR_HANDLE _texGpuHandle{};

public:
	bool create(UINT slotIndex, DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color, D3D12_GPU_DESCRIPTOR_HANDLE texGpuHandle) noexcept;

	// オブジェの描画
	void draw() noexcept;

	// オブジェの更新
	void update() noexcept;

	// ワールド行列の取得
	DirectX::XMMATRIX world() const noexcept;

	// ３次元座標の取得
	DirectX::XMFLOAT3 getPosition() const noexcept;

	// カラーの取得
	DirectX::XMFLOAT4 color() const noexcept;
};