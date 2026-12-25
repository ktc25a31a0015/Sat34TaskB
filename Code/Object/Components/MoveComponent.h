#pragma once

#include "ComponentBase.h"

class MoveComponent : public ComponentBase {
private:
	const float _moveValue = 0.01f;

public:
	void update(GameObject& owner) override;
};