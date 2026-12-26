#pragma once

#include "../Components/ComponentBase.h"

#include <concepts>
#include <DirectXMath.h>
#include <memory>
#include <typeindex>
#include <unordered_map>
#include <d3d12.h>

class ConstantBuffer;

class GameObject {
public:
	GameObject() = default;
	virtual ~GameObject() = default;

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
	D3D12_GPU_DESCRIPTOR_HANDLE _texGpuHandle{};

	DirectX::XMMATRIX _world = DirectX::XMMatrixIdentity();
	DirectX::XMFLOAT4 _color = DirectX::XMFLOAT4(1.f, 1.f, 1.f, 1.f);

	std::unordered_map<std::type_index, std::unique_ptr<ComponentBase>> _components{}; // コンポーネントを名前で管理するためのクラス

	bool _destroyRequested = false;

public:
	bool create(DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color, D3D12_GPU_DESCRIPTOR_HANDLE texGpuHandle) noexcept;

	// オブジェの描画
	void draw(ConstantBuffer& buffer) noexcept;

	// オブジェの更新
	virtual void update() noexcept;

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

	// 指定したコンポーネントが存在するか
	bool containComponent(std::type_index type);

	// コンポーネントを指定して、取得する
	ComponentBase* getComponent(std::type_index type);

	bool isDestroyRequested() const noexcept { return _destroyRequested; }

protected:
	// 派生先に生成完了を知らせるためのイベント
	virtual void onCreated() {}

	void requestDestroy();

private:
	// ３次元座標でワールド行列を変更
	void setPosition(float x, float y, float z);
};