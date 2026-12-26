#pragma once

#include "ComponentBase.h"

class ShotComponent final : public ComponentBase {
public:
	void initialize(GameObject& owner) override;
};