#include "GameObjectManager.h"

#include "../Draw/Polygon/PolygonBase.h"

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

bool GameObjectManager::draw(const GameObjData& data) {
	data.pObj->draw();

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

	// 不透明オブジェを先にすべて描画
	for (auto& opaque : _opaqueObjs) {
		if (!draw(opaque)) return;
	}

	// 半透明オブジェをカメラから遠い順（今回は Z + が遠くという前提）に並べ替え、描画する
	std::sort(_transparentObjs.begin(), _transparentObjs.end(), [](const auto& a, const auto& b) {
		return a.pObj->getPosition().z > b.pObj->getPosition().z;
	});
	for (auto& transparent : _transparentObjs) {
		if (!draw(transparent)) return;
	}
}

void GameObjectManager::update() {
	for (auto& opaque : _opaqueObjs) {
		opaque.pObj->update();
	}

	for (auto& transparent : _transparentObjs) {
		transparent.pObj->update();
	}

	if (!_isDestroy) return;

	// 全てのループを抜けてから削除に入る
	std::erase_if(_opaqueObjs, [](const GameObjData& data) { return data.pObj->isDestroyRequested(); });
	std::erase_if(_transparentObjs, [](const GameObjData& data) { return data.pObj->isDestroyRequested(); });

	_isDestroy = false;
}

void GameObjectManager::addObj(PolygonShapeType shapeType, DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color, std::initializer_list<ComponentBase*> components, std::wstring filePath) {
	addObj<GameObject>(shapeType, pos, color, components, std::move(filePath));
}