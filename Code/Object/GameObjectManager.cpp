#include "GameObjectManager.h"

#include "../Draw/Polygon/PolygonBase.h"

#include <algorithm>

bool GameObjectManager::initialize(const UINT startSlotIndex) {
	if (_isInitialized) return false;

	_startSlotIndex = startSlotIndex;
	_generatedCount = 0;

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
	_objects.clear();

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
	case PolygonBase::ShapeType::Triangle:
		_trianglePolyInstance.draw();

		break;

	case PolygonBase::ShapeType::Quad:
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

	// オブジェをカメラから遠い順（今回は Z + が遠くという前提）に並べ替え、描画する
	std::sort(_objects.begin(), _objects.end(), [](const auto& a, const auto& b) {
		return a.pObj->getPosition().z > b.pObj->getPosition().z;
	});

	// 不透明オブジェを先にすべて描画
	for (auto& opaque : _objects) {
		if (!opaque.pObj->isOpaque()) continue;

		if (!draw(opaque)) return;
	}

	// 半透明オブジェを距離順に描画
	for (auto& transparent : _objects) {
		if (transparent.pObj->isOpaque()) continue;

		if (!draw(transparent)) return;
	}
}

void GameObjectManager::update() {
	for (auto& obj : _objects) {
		obj.pObj->update();
	}

	// 全てのループを抜けてから削除確認に入る
	checkDestroy();
}

void GameObjectManager::checkDestroy() {
	if (!_isDestroyRequested) return;

	std::erase_if(_objects, [this](const GameObjData& data) {
		if (!data.pObj->isDestroyRequested()) return false;

		_usableBufferIndices.emplace_back(data.bufferIndex);

		return true;
	});

	_isDestroyRequested = false;
}

void GameObjectManager::addObj(PolygonBase::ShapeType shapeType, DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color, std::initializer_list<ComponentBase*> components, std::wstring filePath) {
	addObj<GameObject>(shapeType, pos, color, components, std::move(filePath));
}

std::vector<GameObject*> GameObjectManager::getAllObjs() {
	std::vector<GameObject*> result{};

	for (const auto& obj : _objects) {
		if (!obj.pObj) continue;

		result.emplace_back(obj.pObj.get());
	}

	std::sort(result.begin(), result.end(), [](GameObject* a, GameObject* b){
		return a->getUniqueId() < b->getUniqueId();
	});

	return result;
}

GameObject* GameObjectManager::findObjById(GameObjectId id) noexcept {
	const auto it = std::find_if(_objects.begin(), _objects.end(), [id](const GameObjData& data) {
		return data.pObj && data.pObj->getUniqueId() == id;
	});

	if (it == _objects.end()) return nullptr;

	return it->pObj.get();
}