#pragma once

#include "ComponentBase.h"

class CollisionComponent final : public ComponentBase {
public:
	CollisionComponent() : _radius(0.5f) {}
	CollisionComponent(float radius) : _radius(radius) {}

	~CollisionComponent() = default;

private:
	float _radius;

public:
	float getRadius() const noexcept { return _radius; }

	void onHit(GameObject& other);
};