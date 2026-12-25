#include "GameObject.h"

#include "../Draw/Polygon/PolygonBase.h"
#include "../DirectX/CommandList.h"

#include <cmath>

bool GameObject::create(const UINT slotIndex, DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color, D3D12_GPU_DESCRIPTOR_HANDLE texGpuHandle) noexcept {
	_slotIndex = slotIndex;

	if (!_bufferInstance.create(sizeof(PolygonBase::ConstBufferData), _slotIndex)) {
		assert(false && "ゲームオブジェクトのコンスタントバッファの生成に失敗しました");

		return false;
	}

	_world = DirectX::XMMatrixTranslation(pos.x, pos.y, pos.z);
	_color = color;

	_texGpuHandle = texGpuHandle;

	return true;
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

	commandList->SetGraphicsRootDescriptorTable(2, _texGpuHandle);
}

void GameObject::update() noexcept {
}

DirectX::XMMATRIX GameObject::world() const noexcept {
	return _world;
}

DirectX::XMFLOAT3 GameObject::getPosition() const noexcept {
	DirectX::XMFLOAT3 position;
	DirectX::XMStoreFloat3(&position, world().r[3]);

	return position;
}

DirectX::XMFLOAT4 GameObject::color() const noexcept {
	return _color;
}