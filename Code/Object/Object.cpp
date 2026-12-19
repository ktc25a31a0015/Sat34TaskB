#include "Object.h"

#include <cmath>

void Object::initialize(DirectX::XMFLOAT3 pos, DirectX::XMFLOAT4 color) noexcept {
	_world = DirectX::XMMatrixTranslation(pos.x, pos.y, pos.z);
	_color = color;
}

void Object::update() noexcept {
}

DirectX::XMMATRIX Object::world() const noexcept {
	return _world;
}

DirectX::XMFLOAT4 Object::color() const noexcept {
	return _color;
}