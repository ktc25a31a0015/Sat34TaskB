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
}

void GameObjectManager::addObj(PolygonShapeType shapeType, DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color, std::initializer_list<ComponentBase*> components, std::wstring filePath) {
	if (!isValid()) return;

	GameObjData data = GameObjData(shapeType);
	if (!data.pObj->create(_startSlotIndex + _objCount, pos, color, TextureManager::instance().getTexture(filePath).getGpuHandle())) {
		assert(false && _objCount + 1 && " 個めのオブジェの作成に失敗しました");

		return;
	}

	if (components.size() > 0) {
		for (auto& comp : components) {
			data.pObj->addComponent(comp);
		}
	}

	// アルファ値が１かどうか
	if (color.w >= 1.0f) {
		_opaqueObjs.push_back(std::move(data));
	}
	else {
		_transparentObjs.push_back(std::move(data));
	}

	_objCount++;
}