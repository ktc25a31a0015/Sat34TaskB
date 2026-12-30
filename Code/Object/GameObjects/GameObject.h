#pragma once

#include "../Components/ComponentBase.h"

#include <concepts>
#include <d3d12.h>
#include <DirectXMath.h>
#include <memory>
#include <string>
#include <typeindex>
#include <unordered_map>

class ConstantBuffer;

using GameObjectId = unsigned int;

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

	enum EulerOrder { XYZ, XZY, YXZ, YZX, ZXY, ZYX };

private:
	std::wstring _texFilePath{};

	DirectX::XMMATRIX _world = DirectX::XMMatrixIdentity();
	DirectX::XMFLOAT3 _position		= { 0.0f, 0.0f, 0.0f };
	DirectX::XMFLOAT4 _quaternion	= { 0.0f, 0.0f, 0.0f, 1.0f };
	DirectX::XMFLOAT3 _euler		= { 0.0f, 0.0f, 0.0f };
	DirectX::XMFLOAT3 _scale		= { 1.0f, 1.0, 1.0f };

	DirectX::XMFLOAT4 _color = DirectX::XMFLOAT4(1.f, 1.f, 1.f, 1.f);

	EulerOrder _eulerOrder = EulerOrder::XYZ;

	std::unordered_map<std::type_index, std::unique_ptr<ComponentBase>> _components{}; // コンポーネントを名前で管理するためのクラス

	GameObjectId _uniqueId = 0;

	bool _isOpaque = true; // オブジェの色が不透明か
	bool _destroyRequested = false;

public:
	// 一意な ID を返す
	GameObjectId getUniqueId() const noexcept { return _uniqueId; }

	// クラスごとに設定できる名前を返す
	virtual std::string_view getClassName() const noexcept { return "Game Object"; }

	bool create(GameObjectId uniqueId, DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color, std::wstring texFilePath) noexcept;

	// オブジェの描画
	void draw(ConstantBuffer& buffer) noexcept;

	// オブジェの更新
	virtual void update() noexcept;

	// オブジェの色が不透明か
	bool isOpaque() const noexcept { return _isOpaque; }

	// ワールド行列の取得
	DirectX::XMMATRIX getWorld() const noexcept { return _world; }

	// ワールド行列の変更
	void setWorld();

	/* 位置情報 */
	// ３次元座標の取得
	DirectX::XMFLOAT3 getPosition() const noexcept { return _position; }

	// ３次元座標でワールド行列を変更
	void setPosition(DirectX::XMFLOAT3 pos);

	// ３次元座標で指定した座標を足し合わせる
	void addPosition(float dx, float dy, float dz);

	/* 回転情報 */
	// クォータニオンを取得
	DirectX::XMFLOAT4 getQuaternion() const noexcept { return _quaternion; }

	// オイラー角を取得
	DirectX::XMFLOAT3 getEuler() const noexcept { return _euler; }

	// 回転をクォータニオンで変更
	void setQuaternion(DirectX::XMFLOAT4 quaternion);

	// 回転をオイラー角で変更
	void setEuler(DirectX::XMFLOAT3 euler);

	/* 拡縮情報 */
	// 大きさを取得
	DirectX::XMFLOAT3 getScale() const noexcept { return _scale; }

	// 大きさを変更
	void setScale(DirectX::XMFLOAT3 scale);

	/* カラー情報 */
	// カラーの取得
	DirectX::XMFLOAT4 getColor() const noexcept { return _color; }

	// カラーの変更
	void setColor(DirectX::XMFLOAT4 color);

	/* テクスチャ情報 */
	// テクスチャのファイル名を取得
	std::wstring_view getTexture() const noexcept { return _texFilePath; }

	// テクスチャを設定
	void setTexture(std::wstring filePath);

	/* コンポーネント情報 */
	// コンポーネントを指定して、オブジェに登録する
	void addComponent(ComponentBase* component);

	// 指定したコンポーネントが存在するか
	bool containComponent(std::type_index type);

	// コンポーネントを指定して、取得する
	ComponentBase* getComponent(std::type_index type);

	// 削除申請
	bool isDestroyRequested() const noexcept { return _destroyRequested; }

protected:
	// 派生先に生成完了を知らせるためのイベント
	virtual void onCreated() {}

	void requestDestroy();

private:
	// クォータニオンをオイラー角に変換
	void toEulerAngle();

	// オイラー角をクォータニオンに変換
	void toQuaternion();
};