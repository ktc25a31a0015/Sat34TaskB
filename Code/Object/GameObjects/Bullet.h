#pragma once

#include "GameObject.h"

#include <chrono>

class Bullet final : public GameObject {
public:
	Bullet() = default;
	~Bullet() = default;

private:
	// ê∂ê¨Ç≥ÇÍÇΩéûä‘
	std::chrono::steady_clock::time_point _begin{};

	// íeë¨
	const float _bulletSpeed = 0.5f;

public:
	void update() noexcept override;

protected:
	std::string_view getClassName() const noexcept override { return "Bullet"; }

	void onCreated() override;
};