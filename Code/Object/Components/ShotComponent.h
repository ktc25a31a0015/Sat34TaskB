#pragma once

#include "../../EventDispatcher.h"
#include "ComponentBase.h"

class ShotComponent final : public ComponentBase {
private:
	EventDispatcher::Connection _connection;

public:
	void initialize(GameObject& owner) override;
};