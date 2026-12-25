#pragma once

#include "../Singleton.h"
#include "../Draw/Polygon/PolygonBase.h"
#include "../Draw/Polygon/TrianglePolygon.h"
#include "../Draw/Polygon/QuadPolygon.h"
#include "./GameObject.h"
#include "../Object/Camera.h"

#include <string>
#include <vector>
#include <memory>
#include <utility>
#include <initializer_list>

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

		GameObjData(PolygonShapeType shapeType)
			: pObj(new GameObject())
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

public:
	bool initialize(UINT startSlotIndex);

	void drawAll();

	// すべてのオブジェの update 関数を呼び出す
	void update();

	void addObj(PolygonShapeType shapeType, DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color, std::initializer_list<ComponentBase*> components, std::wstring filePath = L"default.png");

private:
	bool isValid();

	bool draw(const GameObjData& data);
};