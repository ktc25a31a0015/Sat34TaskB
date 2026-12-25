#include "GameObject.h"

#include "../../Draw/Polygon/PolygonBase.h"
#include "../../DirectX/CommandList.h"
#include "../GameObjectManager.h"

#include <cmath>

bool GameObject::create(UINT slotIndex, DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color, D3D12_GPU_DESCRIPTOR_HANDLE texGpuHandle) noexcept {
	if (!_bufferInstance.create(sizeof(PolygonBase::ConstBufferData), slotIndex)) {
		assert(false && "ゲームオブジェクトのコンスタントバッファの生成に失敗しました");

		return false;
	}

	setPosition(pos.x, pos.y, pos.z);

	_color = color;

	_texGpuHandle = texGpuHandle;

	onCreated();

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
	// すべてのコンポーネントの update 関数を呼び出す
	for (auto& pair : _components) {
		pair.second->update(*this);
	}
}

DirectX::XMMATRIX GameObject::getWorld() const noexcept {
	return _world;
}

DirectX::XMFLOAT3 GameObject::getPosition() const noexcept {
	DirectX::XMFLOAT3 position;
	DirectX::XMStoreFloat3(&position, getWorld().r[3]);

	return position;
}

void GameObject::setPosition(float x, float y, float z) {
	_world = DirectX::XMMatrixTranslation(x, y, z);
}

void GameObject::addPosition(float dx, float dy, float dz) {
	DirectX::XMFLOAT3 position = getPosition();

	setPosition(position.x + dx, position.y + dy, position.z + dz);
}

DirectX::XMFLOAT4 GameObject::color() const noexcept {
	return _color;
}

void GameObject::addComponent(ComponentBase* component) {
	_components[typeid(component)].reset(component);
}

ComponentBase* GameObject::getComponent(std::type_index type) {
	auto it = _components.find(type);
	if (it != _components.end()) {
		return it->second.get();
	}

	return nullptr;
}

void GameObject::requestDestroy() {
	_destroyRequested = true;

	GameObjectManager::instance().destroy();
}