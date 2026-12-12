#include "Object.h"

#include <cmath>

void Object::update() noexcept {
	_move += 0.02f;
	_world = DirectX::XMMatrixTranslation(0.f, std::sinf(_move) * 1.5f, 0.f);
	_color = DirectX::XMFLOAT4(0.1f, 1.f, 1.f, 1.f);
}

DirectX::XMMATRIX Object::world() const noexcept {
	return _world;
}

DirectX::XMFLOAT4 Object::color() const noexcept {
	return _color;
}