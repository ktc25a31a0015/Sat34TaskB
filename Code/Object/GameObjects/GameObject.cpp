#include "GameObject.h"

#include "../../DirectX/ConstantBuffer.h"
#include "../../Draw/Polygon/PolygonBase.h"
#include "../../DirectX/CommandList.h"
#include "../GameObjectManager.h"

#include <cmath>

bool GameObject::create(DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color, D3D12_GPU_DESCRIPTOR_HANDLE texGpuHandle) noexcept {
	setPosition(pos.x, pos.y, pos.z);

	_color = color;

	_texGpuHandle = texGpuHandle;

	onCreated();

	return true;
}

void GameObject::draw(ConstantBuffer& buffer) noexcept {
	// コマンドリストの取得
	auto* const commandList = CommandList::instance().get().Get();

	// コンスタントバッファへデータを転送
	PolygonBase::ConstBufferData data{
		DirectX::XMMatrixTranspose(_world),
		_color
	};

	UINT8* pData{};
	buffer.constantBuffer()->Map(0, nullptr, reinterpret_cast<void**>(&pData));
	memcpy_s(pData, sizeof(data), &data, sizeof(data));
	buffer.constantBuffer()->Unmap(0, nullptr);
	commandList->SetGraphicsRootDescriptorTable(1, buffer.getGpuDescriptorHandle());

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
	component->initialize(*this);

	_components[typeid(*component)].reset(component);
}

bool GameObject::containComponent(std::type_index type) {
	if (_components.size() <= 0) return false;

	return _components.contains(type);
}

ComponentBase* GameObject::getComponent(std::type_index type) {
	if (_components.size() <= 0) return nullptr;

	auto it = _components.find(type);
	if (it != _components.end()) {
		return it->second.get();
	}

	return nullptr;
}

void GameObject::requestDestroy() {
	_destroyRequested = true;

	GameObjectManager::instance().requestDestroy();
}