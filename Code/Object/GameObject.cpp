#include "GameObject.h"

#include "../Draw/Polygon/PolygonBase.h"
#include "../DirectX/CommandList.h"

#include <cmath>

bool GameObject::create(const UINT slotIndex, DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color, const wchar_t* filePath) noexcept {
	_slotIndex = slotIndex;

	if (!_bufferInstance.create(sizeof(PolygonBase::ConstBufferData), _slotIndex)) {
		assert(false && "ゲームオブジェクトのコンスタントバッファの生成に失敗しました");

		return false;
	}

	_world = DirectX::XMMatrixTranslation(pos.x, pos.y, pos.z);
	_color = color;

	_hasTexture = filePath;
	if (!_hasTexture) return true;

	// テクスチャはコンスタントバッファの１つ後のスロット
	if (_texInstance.create(filePath, _slotIndex + 1)) return true;

	assert(false && "ゲームオブジェクトのテクスチャの生成に失敗しました");

	return false;
}

void GameObject::draw() noexcept {
	// コマンドリストの取得
	auto* const commandList = CommandList::instance().get().Get();

	// コンスタントバッファへデータを転送
	PolygonBase::ConstBufferData data{
		DirectX::XMMatrixTranspose(_world),
		_color
	};

	UINT8* pData{};
	_bufferInstance.constantBuffer()->Map(0, nullptr, reinterpret_cast<void**>(&pData));
	memcpy_s(pData, sizeof(data), &data, sizeof(data));
	_bufferInstance.constantBuffer()->Unmap(0, nullptr);
	commandList->SetGraphicsRootDescriptorTable(1, _bufferInstance.getGpuDescriptorHandle());

	// テクスチャがあれば適用
	if (!_hasTexture) return;
	
	commandList->SetGraphicsRootDescriptorTable(2, _texInstance.getGpuHandle());
}

void GameObject::update() noexcept {
}

DirectX::XMMATRIX GameObject::world() const noexcept {
	return _world;
}

DirectX::XMFLOAT4 GameObject::color() const noexcept {
	return _color;
}