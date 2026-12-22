#pragma once

#include "../DirectX/ConstantBuffer.h"
#include "../Draw/Texture.h"

#include <concepts>
#include <DirectXMath.h>

/**
 * @brief 自身のシェーダーヒープのスロットとテクスチャ用の２つのスロットを使用する
 */
class GameObject final {
public:
	GameObject() = default;
	~GameObject() = default;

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

	Texture _texInstance{};
	bool _hasTexture = false;

public:
	/**
	 * @brief ゲームオブジェクトを生成する
	 * @param filePath : テクスチャの相対パス（テクスチャ無しなら nullptr ）
	 */
	bool create(UINT slotIndex, DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color, const wchar_t* filePath = nullptr) noexcept;

	// オブジェの描画
	void draw() noexcept;

	// オブジェの更新
	void update() noexcept;

	// ワールド行列の取得
	DirectX::XMMATRIX world() const noexcept;

	// カラーの取得
	DirectX::XMFLOAT4 color() const noexcept;
};