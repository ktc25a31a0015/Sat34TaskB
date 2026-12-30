#pragma once

#include "../DirectX/ConstantBuffer.h"
#include "../DirectX/DescriptorHeap.h"
#include "../Draw/Polygon/PolygonBase.h"
#include "../Draw/Polygon/QuadPolygon.h"
#include "../Draw/Polygon/TrianglePolygon.h"
#include "../Object/Camera.h"
#include "../Singleton.h"
#include "./GameObjects/GameObject.h"

#include <cassert>
#include <concepts>
#include <initializer_list>
#include <list>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace {
	constexpr UINT bufferSize = sizeof(PolygonBase::ConstBufferData);
}

class GameObjectManager final : public Singleton<GameObjectManager> {
	friend class Singleton<GameObjectManager>;

private:
	GameObjectManager() = default;
	~GameObjectManager() = default;

private:
	struct GameObjData {
		std::unique_ptr<GameObject> pObj;
		PolygonBase::ShapeType shapeType;
		UINT bufferIndex;

		GameObjData(std::unique_ptr<GameObject>&& obj, PolygonBase::ShapeType shapeType, UINT bufferIndex)
			: pObj(std::move(obj))
			, shapeType(shapeType)
			, bufferIndex(bufferIndex) {}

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

	// 配置しはじめるスロット番号
	UINT _startSlotIndex = 0;

	// 今までのオブジェの生成数（加算のみ）
	UINT _generatedCount = 0;

	bool _isInitialized = false;
	bool _isDestroyRequested = false;

	/* ゲームオブジェクトのデータ配列 */
	std::vector<GameObjData> _objects{};

	// コンスタントバッファ配列
	std::vector<std::unique_ptr<ConstantBuffer>> _constBuffers{};

	// 生成済みで未使用なコンスタントバッファの要素番号配列
	std::vector<UINT> _usableBufferIndices{};

public:
	bool initialize(UINT startSlotIndex);

	void drawAll();

	// すべてのオブジェの update 関数を呼び出す
	void update();

	template<std::derived_from<GameObject> T>
	void addObj(PolygonBase::ShapeType shapeType, DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color, std::initializer_list<ComponentBase*> components, std::wstring filePath = L"default.png");
	void addObj(PolygonBase::ShapeType shapeType, DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color, std::initializer_list<ComponentBase*> components, std::wstring filePath = L"default.png");

	void requestDestroy() { _isDestroyRequested = true; }

	UINT generatedCount() const noexcept { return _generatedCount; }

	std::vector<GameObject*> getAllObjs();
	GameObject* findObjById(GameObjectId id) noexcept;

	template<std::derived_from<ComponentBase> T>
	std::vector<GameObject*> findAllCompInObj();

private:
	bool isValid();

	bool draw(const GameObjData& data);

	void checkDestroy();
};

template<std::derived_from<GameObject> T>
void GameObjectManager::addObj(PolygonBase::ShapeType shapeType, DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color, std::initializer_list<ComponentBase*> components, std::wstring filePath) {
	if (!isValid()) return;

	UINT objCount = _objects.size();

	if (_startSlotIndex + objCount + 1 > DescriptorHeap::instance().shaderNum()) {
		assert(false && "シェーダー用のヒープの数が足りないためオブジェの生成が出来ませんでした");

		return;
	}

	UINT bufferIndex = objCount;

	// 生成済みで未使用なバッファがあるとき
	if (_usableBufferIndices.size() > 0) {
		bufferIndex = _usableBufferIndices.back();
		_usableBufferIndices.pop_back();
	}
	else {
		// 未使用のバッファがないなら作成する
		std::unique_ptr<ConstantBuffer> buffer(new ConstantBuffer);
		if (!buffer->create(bufferSize, _startSlotIndex + objCount)) {
			assert(false && "コンスタントバッファの作成に失敗しました");

			return;
		}

		_constBuffers.emplace_back(std::move(buffer));
	}

	// ゲームオブジェクトの生成
	std::unique_ptr<GameObject> object = std::make_unique<T>();
	if (!object->create(_generatedCount++, pos, color, std::move(filePath))) {
		assert(false && "GameObject の生成に失敗しました");

		return;
	}

	// コンポーネントの登録
	for (auto* component : components) {
		if (component) {
			object->addComponent(component);
		}
	}

	_objects.emplace_back(std::move(object), shapeType, bufferIndex);
}

template<std::derived_from<ComponentBase> T>
std::vector<GameObject*> GameObjectManager::findAllCompInObj() {
	std::vector<GameObject*> result{};

	for (auto& obj : _objects) {
		if (!obj.pObj->containComponent(typeid(T))) continue;

		result.emplace_back(obj.pObj.get());
	}

	return result;
}