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

	_isInitialized = true;
	_isDestroyRequested = false;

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
	data.pObj->draw(*_constBuffers[data.bufferIndex].get());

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

	// 全てのループを抜けてから削除に入る
	if (!_isDestroyRequested) return;

	checkDestroy(_opaqueObjs);
	checkDestroy(_transparentObjs);

	_isDestroyRequested = false;
}

void GameObjectManager::checkDestroy(std::vector<GameObjData>& objects) {
	std::erase_if(objects, [this](const GameObjData& data) {
		if (!data.pObj->isDestroyRequested()) return false;

		_usableBufferIndices.emplace_back(data.bufferIndex);

		return true;
	});
}

void GameObjectManager::addObj(PolygonShapeType shapeType, DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color, std::initializer_list<ComponentBase*> components, std::wstring filePath) {
	addObj<GameObject>(shapeType, pos, color, components, std::move(filePath));
}

std::vector<GameObject*> GameObjectManager::getAllObj() {
	std::vector<GameObject*> result{};

	for (auto& opaque : _opaqueObjs) {
		result.emplace_back(opaque.pObj.get());
	}

	for (auto& transparent : _transparentObjs) {
		result.emplace_back(transparent.pObj.get());
	}

	return result;
}