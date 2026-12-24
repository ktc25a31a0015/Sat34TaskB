#include "GameObjectManager.h"

#include "../Draw/Polygon/PolygonBase.h"
#include "../Draw/Texture/TextureManager.h"

#include <cassert>
#include <algorithm>

bool GameObjectManager::initialize(const UINT startSlotIndex) {
	if (_isInitialized) return false;

	_startSlotIndex = startSlotIndex;

	/* ポリゴン形状の作成 */
	// 三角形ポリゴンの作成
	if (!_trianglePolyInstance.create()) {
		assert(false && "三角形ポリゴンの作成に失敗しました。");

		return false;
	}

	// 四角形ポリゴンの作成
	if (!_quadPolyInstance.create()) {
		assert(false && "四角形ポリゴンの作成に失敗しました。");

		return false;
	}

	/* オブジェ配列の初期化 */
	_opaqueObjs.clear();
	_transparentObjs.clear();

	/* オブジェの数の初期化 */
	_objCount = 0;

	_isInitialized = true;

	return true;
}

bool GameObjectManager::isValid() {
	if (!_isInitialized) {
		assert(false && "GameObjectManager は未初期化です");

		return false;
	}

	return true;
}

bool GameObjectManager::draw(GameObjData data) {
	data.obj.draw();

	switch (data.shapeType) {
	case PolygonShapeType::Triangle:
		_trianglePolyInstance.draw();

		break;

	case PolygonShapeType::Quad:
		_quadPolyInstance.draw();

		break;

	default:
		assert(false && "未定義の形で描画しようとしています : " && data.shapeType);

		return false;
	}

	return true;
}

void GameObjectManager::drawAll() {
	if (!isValid()) return;

	for (auto& opaque : _opaqueObjs) {
		if (!draw(opaque)) return;
	}

	std::sort(_transparentObjs.begin(), _transparentObjs.end(), [](const auto& a, const auto& b) {
		DirectX::XMFLOAT4 aPos, bPos;

		DirectX::XMStoreFloat4(&aPos, a.obj.world().r[3]);
		DirectX::XMStoreFloat4(&bPos, b.obj.world().r[3]);

		return aPos.z > bPos.z;
	});
	for (auto& transparent : _transparentObjs) {
		if (!draw(transparent)) return;
	}
}

void GameObjectManager::update() {
	for (auto& opaque : _opaqueObjs) {
		opaque.obj.update();
	}

	for (auto& transparent : _transparentObjs) {
		transparent.obj.update();
	}
}

void GameObjectManager::addObj(PolygonShapeType shapeType, DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color, std::wstring filePath) {
	if (!isValid()) return;

	GameObject obj{};
	if (!obj.create(_startSlotIndex + _objCount, pos, color, TextureManager::instance().getTexture(filePath)->getGpuHandle())) {
		assert(false && _objCount + 1 && " 個めのオブジェの作成に失敗しました");

		return;
	}

	GameObjData data = GameObjData(obj, shapeType);

	// アルファ値が１かどうか
	if (color.w >= 1.0f) {
		_opaqueObjs.push_back(data);
	}
	else {
		_transparentObjs.push_back(data);
	}

	_objCount++;
}