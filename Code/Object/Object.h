#pragma once

#include <DirectXMath.h>

class Object final {
public:
	Object() = default;
	~Object() = default;

public:
	struct ConstBufferData {
		DirectX::XMMATRIX _world{};
		DirectX::XMFLOAT4 _color{};
	};

private:
	DirectX::XMMATRIX _world = DirectX::XMMatrixIdentity();
	DirectX::XMFLOAT4 _color = DirectX::XMFLOAT4(1.f, 1.f, 1.f, 1.f);

	float _move{}; // 移動用

public:
	void initialize(DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color) noexcept;

	// オブジェの更新
	void update() noexcept;

	// ワールド行列の取得
	DirectX::XMMATRIX world() const noexcept;

	// カラーの取得
	DirectX::XMFLOAT4 color() const noexcept;
};