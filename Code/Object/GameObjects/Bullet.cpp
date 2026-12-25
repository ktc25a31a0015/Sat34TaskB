#include "Bullet.h"

namespace {
	constexpr std::chrono::milliseconds _lifetime{ 1000 };
}

void Bullet::update() noexcept {
	std::chrono::milliseconds elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - _begin);
	if (elapsed >= _lifetime) {
		requestDestroy();

		return;
	}

	GameObject::update();

	addPosition(0.f, 0.f, _bulletSpeed);
}

void Bullet::onCreated() {
	_begin = std::chrono::steady_clock::now();
}