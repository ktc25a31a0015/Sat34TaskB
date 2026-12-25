#pragma once

#include "../Draw/Polygon/PolygonBase.h"
#include "../Draw/Polygon/QuadPolygon.h"
#include "../Draw/Polygon/TrianglePolygon.h"
#include "../Draw/Texture/TextureManager.h"
#include "../Object/Camera.h"
#include "../Singleton.h"
#include "./GameObjects/GameObject.h"

#include <cassert>
#include <concepts>
#include <initializer_list>
#include <memory>
#include <string>
#include <utility>
#include <vector>

enum PolygonShapeType { Triangle, Quad };

class GameObjectManager final : public Singleton<GameObjectManager> {
	friend class Singleton<GameObjectManager>;

private:
	GameObjectManager() = default;
	~GameObjectManager() = default;

private:
	struct GameObjData {
		std::unique_ptr<GameObject> pObj;
		PolygonShapeType shapeType;

		GameObjData(std::unique_ptr<GameObject>&& obj, PolygonShapeType shapeType)
			: pObj(std::move(obj))
			, shapeType(shapeType) { }

		// コピーを明示的に禁止する
		GameObjData(const GameObjData&) = delete;
		GameObjData& operator=(const GameObjData&) = delete;

		// ムーブを明示的に許可する
		GameObjData(GameObjData&&) = default;
		GameObjData& operator=(GameObjData&&) = default;
	};

	/* ポリゴン形状のインスタンス */
	TrianglePolygon _trianglePolyInstance{};
	QuadPolygon _quadPolyInstance{};

	/* ゲームオブジェクトのデータ配列 */
	std::vector<GameObjData> _opaqueObjs{};
	std::vector<GameObjData> _transparentObjs{};

	// 配置しはじめるスロット番号
	UINT _startSlotIndex = 0;

	// オブジェの総数
	UINT _objCount = 0;

	bool _isInitialized = false;
	bool _isDestroy = false;

public:
	bool initialize(UINT startSlotIndex);

	void drawAll();

	// すべてのオブジェの update 関数を呼び出す
	void update();

	template<std::derived_from<GameObject> T>
	void addObj(PolygonShapeType shapeType, DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color, std::initializer_list<ComponentBase*> components, std::wstring filePath = L"default.png");
	void addObj(PolygonShapeType shapeType, DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color, std::initializer_list<ComponentBase*> components, std::wstring filePath = L"default.png");

	void destroy() { _isDestroy = true; }

private:
	bool isValid();

	bool draw(const GameObjData& data);
};

template<std::derived_from<GameObject> T>
void GameObjectManager::addObj(PolygonShapeType shapeType, DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color, std::initializer_list<ComponentBase*> components, std::wstring filePath) {
	if (!isValid()) return;

	const auto texGpuHandle =
		TextureManager::instance().getTexture(std::move(filePath)).getGpuHandle();

	// ゲームオブジェクトの生成
	std::unique_ptr<GameObject> object = std::make_unique<T>();

	if (!object->create(_startSlotIndex + _objCount, pos, color, texGpuHandle)) {
		assert(false && "GameObject の生成に失敗しました");

		return;
	}

	// コンポーネントの登録
	for (auto* component : components) {
		if (component) {
			object->addComponent(component);
		}
	}

	// 透過性で格納先を決定
	auto& destination = (color.w >= 1.f) ? _opaqueObjs : _transparentObjs;
	destination.emplace_back(std::move(object), shapeType);

	++_objCount;
}