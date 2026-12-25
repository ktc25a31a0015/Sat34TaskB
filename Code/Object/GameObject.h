#pragma once

#include "../DirectX/ConstantBuffer.h"
#include "./Components/ComponentBase.h"

#include <concepts>
#include <DirectXMath.h>
#include <memory>
#include <typeindex>
#include <unordered_map>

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

	std::unordered_map<std::type_index, std::unique_ptr<ComponentBase>> _components{}; // コンポーネントを名前で管理するためのクラス

public:
	bool create(UINT slotIndex, DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color, D3D12_GPU_DESCRIPTOR_HANDLE texGpuHandle) noexcept;

	// オブジェの描画
	void draw() noexcept;

	// オブジェの更新
	void update() noexcept;

	// ワールド行列の取得
	DirectX::XMMATRIX getWorld() const noexcept;

	// ３次元座標の取得
	DirectX::XMFLOAT3 getPosition() const noexcept;

	// ３次元座標で指定した座標を足し合わせる
	void addPosition(float dx, float dy, float dz);

	// カラーの取得
	DirectX::XMFLOAT4 color() const noexcept;

	// コンポーネントを指定して、オブジェに登録する
	void addComponent(ComponentBase* component);

	// コンポーネントを指定して、取得する
	ComponentBase* getComponent(std::type_index type);

private:
	// ３次元座標でワールド行列を変更
	void setPosition(float x, float y, float z);
};