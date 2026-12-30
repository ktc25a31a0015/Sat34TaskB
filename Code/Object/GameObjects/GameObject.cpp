#include "GameObject.h"

#include "../../DirectX/CommandList.h"
#include "../../DirectX/ConstantBuffer.h"

#include "../../Draw/Polygon/PolygonBase.h"
#include "../../Draw/Texture/TextureManager.h"

#include "../GameObjectManager.h"

#include <cmath>

bool GameObject::create(GameObjectId uniqueId, DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color, std::wstring texFilePath) noexcept {
	_uniqueId = uniqueId;

	setPosition(pos);
	setColor(color);
	setTexture(std::move(texFilePath));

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
	commandList->SetGraphicsRootDescriptorTable(1,
		buffer.getGpuDescriptorHandle());
	commandList->SetGraphicsRootDescriptorTable(2,
		TextureManager::instance().getTexture(_texFilePath).getGpuHandle());
}

void GameObject::update() noexcept {
	// すべてのコンポーネントの update 関数を呼び出す
	for (auto& pair : _components) {
		pair.second->update(*this);
	}
}

void GameObject::setWorld() {
	DirectX::XMMATRIX S = DirectX::XMMatrixScaling(_scale.x, _scale.y, _scale.z);
	DirectX::XMMATRIX R = DirectX::XMMatrixRotationQuaternion(DirectX::XMLoadFloat4(&_quaternion));
	DirectX::XMMATRIX T = DirectX::XMMatrixTranslation(_position.x, _position.y, _position.z);

	_world = S * R * T;
}

void GameObject::setPosition(DirectX::XMFLOAT3 pos) {
	_position = pos;

	setWorld();
}

void GameObject::addPosition(float dx, float dy, float dz) {
	DirectX::XMFLOAT3 position = getPosition();

	setPosition({ position.x + dx, position.y + dy, position.z + dz });
}

void GameObject::setQuaternion(DirectX::XMFLOAT4 quaternion) {
	_quaternion = quaternion;

	toEulerAngle();

	setWorld();
}

void GameObject::setEuler(DirectX::XMFLOAT3 euler) {
	_euler = euler;

	toQuaternion();

	setWorld();
}

void GameObject::setScale(DirectX::XMFLOAT3 scale) {
	_scale = scale;

	setWorld();
}

void GameObject::setColor(DirectX::XMFLOAT4 color) {
	_color = color;
	_isOpaque = _color.w >= 1.f;
}

void GameObject::setTexture(std::wstring filePath) {
	_texFilePath = filePath;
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

void GameObject::toEulerAngle() {
	constexpr float gimbalLock = 0.99999f;

	const DirectX::XMFLOAT4& q = _quaternion;
	float sx, sy, sz;

	switch (_eulerOrder) {
	case EulerOrder::XYZ:
		sy = 2 * q.x * q.z + 2 * q.y * q.w;

		_euler.y = std::asin(sy);

		if (std::abs(sy) < gimbalLock) {
			_euler.x = std::atan2(-(2 * q.y * q.z - 2 * q.x * q.w), 2 * q.w * q.w + 2 * q.z * q.z - 1);
			_euler.z = std::atan2(-(2 * q.x * q.y - 2 * q.z * q.w), 2 * q.w * q.w + 2 * q.x * q.x - 1);
		}
		else {
			_euler.x = std::atan2(2 * q.y * q.z + 2 * q.x * q.w, 2 * q.w * q.w + 2 * q.y * q.y - 1);
			_euler.z = 0;
		}

		return;

	case EulerOrder::XZY:
		sz = -(2 * q.x * q.y - 2 * q.z * q.w);

		_euler.z = std::asin(sz);

		if (std::abs(sz) < gimbalLock) {
			_euler.x = std::atan2(2 * q.y * q.z + 2 * q.x * q.w, 2 * q.w * q.w + 2 * q.y * q.y - 1);
			_euler.y = std::atan2(2 * q.x * q.z + 2 * q.y * q.w, 2 * q.w * q.w + 2 * q.x * q.x - 1);
		}
		else {
			_euler.x = std::atan2(-(2 * q.y * q.z - 2 * q.x * q.w), 2 * q.w * q.w + 2 * q.z * q.z - 1);
			_euler.y = 0;
		}

		return;

	case EulerOrder::YXZ:
		sx = -(2 * q.y * q.z - 2 * q.x * q.w);

		_euler.x = std::asin(sx);

		if (std::abs(sx) < gimbalLock) {
			_euler.y = std::atan2(2 * q.x * q.z + 2 * q.y * q.w, 2 * q.w * q.w + 2 * q.z * q.z - 1);
			_euler.z = std::atan2(2 * q.x * q.y + 2 * q.z * q.w, 2 * q.w * q.w + 2 * q.y * q.y - 1);
		}
		else {
			_euler.y = std::atan2(-(2 * q.x * q.z - 2 * q.y * q.w), 2 * q.w * q.w + 2 * q.x * q.x - 1);
			_euler.z = 0;
		}

		return;

	case EulerOrder::YZX:
		sz = 2 * q.x * q.y + 2 * q.z * q.w;

		_euler.z = std::asin(sz);

		if (std::abs(sz) < gimbalLock) {
			_euler.x = std::atan2(-(2 * q.y * q.z - 2 * q.x * q.w), 2 * q.w * q.w + 2 * q.y * q.y - 1);
			_euler.y = std::atan2(-(2 * q.x * q.z - 2 * q.y * q.w), 2 * q.w * q.w + 2 * q.x * q.x - 1);
		}
		else {
			_euler.x = 0;
			_euler.y = std::atan2(2 * q.x * q.z + 2 * q.y * q.w, 2 * q.w * q.w + 2 * q.z * q.z - 1);
		}

		return;

	case EulerOrder::ZXY:
		sx = 2 * q.y * q.z + 2 * q.x * q.w;

		_euler.x = std::asin(sx);

		if (std::abs(sx) < gimbalLock) {
			_euler.y = std::atan2(-(2 * q.x * q.z - 2 * q.y * q.w), 2 * q.w * q.w + 2 * q.z * q.z - 1);
			_euler.z = std::atan2(-(2 * q.x * q.y - 2 * q.z * q.w), 2 * q.w * q.w + 2 * q.y * q.y - 1);
		}
		else {
			_euler.y = 0;
			_euler.z = std::atan2(2 * q.x * q.y + 2 * q.z * q.w, 2 * q.w * q.w + 2 * q.x * q.x - 1);
		}

		return;

	case EulerOrder::ZYX:
		sy = -(2 * q.x * q.z - 2 * q.y * q.w);

		_euler.y = std::asin(sy);

		if (std::abs(sy) < gimbalLock) {
			_euler.x = std::atan2(2 * q.y * q.z + 2 * q.x * q.w, 2 * q.w * q.w + 2 * q.z * q.z - 1);
			_euler.z = std::atan2(2 * q.x * q.y + 2 * q.z * q.w, 2 * q.w * q.w + 2 * q.x * q.x - 1);
		}
		else {
			_euler.x = 0;
			_euler.z = std::atan2(-(2 * q.x * q.y - 2 * q.z * q.w), 2 * q.w * q.w + 2 * q.y * q.y - 1);
		}

		return;

	default:
		assert(false && "クォータニオンからオイラー角への変換で未定義の順番が使用されています");

		return;
	}
}

void GameObject::toQuaternion() {
	float cx = std::cos(0.5f * _euler.x);
	float sx = std::sin(0.5f * _euler.x);
	float cy = std::cos(0.5f * _euler.y);
	float sy = std::sin(0.5f * _euler.y);
	float cz = std::cos(0.5f * _euler.z);
	float sz = std::sin(0.5f * _euler.z);

	switch (_eulerOrder) {
	case EulerOrder::XYZ:
		_quaternion.x = cx * sy * sz + sx * cy * cz;
		_quaternion.y = -sx * cy * sz + cx * sy * cz;
		_quaternion.z = cx * cy * sz + sx * sy * cz;
		_quaternion.w = -sx * sy * sz + cx * cy * cz;

		return;

	case EulerOrder::XZY:
		_quaternion.x = -cx * sy * sz + sx * cy * cz;
		_quaternion.y = cx * sy * cz - sx * cy * sz;
		_quaternion.z = sx * sy * cz + cx * cy * sz;
		_quaternion.w = sx * sy * sz + cx * cy * cz;

		return;

	case EulerOrder::YXZ:
		_quaternion.x = cx * sy * sz + sx * cy * cz;
		_quaternion.y = -sx * cy * sz + cx * sy * cz;
		_quaternion.z = cx * cy * sz - sx * sy * cz;
		_quaternion.w = sx * sy * sz + cx * cy * cz;

		return;

	case EulerOrder::YZX:
		_quaternion.x = sx * cy * cz + cx * sy * sz;
		_quaternion.y = sx * cy * sz + cx * sy * cz;
		_quaternion.z = -sx * sy * cz + cx * cy * sz;
		_quaternion.w = -sx * sy * sz + cx * cy * cz;

		return;

	case EulerOrder::ZXY:
		_quaternion.x = -cx * sy * sz + sx * cy * cz;
		_quaternion.y = cx * sy * cz + sx * cy * sz;
		_quaternion.z = sx * sy * cz + cx * cy * sz;
		_quaternion.w = -sx * sy * sz + cx * cy * cz;

		return;

	case EulerOrder::ZYX:
		_quaternion.x = sx * cy * cz - cx * sy * sz;
		_quaternion.y = sx * cy * sz + cx * sy * cz;
		_quaternion.z = -sx * sy * cz + cx * cy * sz;
		_quaternion.w = sx * sy * sz + cx * cy * cz;

		return;

	default:
		assert(false && "オイラー角からクォータニオンへの変換で未定義の順番が使用されています");

		return;
	}
}