#include "Camera.h"

#include "../Window/Window.h"

#include <cmath>

namespace {
	constexpr float _destTargetToView = -5.f; // 注視点からカメラまでの距離
}

void Camera::initialize(const Window& window) noexcept {
	_position = DirectX::XMFLOAT3(0.f, 1.5f, _destTargetToView);
	_target = DirectX::XMFLOAT3(0.f, 0.f, 10.f);
	_up = DirectX::XMFLOAT3(0.f, 1.f, 0.f);

	const auto [w, h] = window.size();

	_projection = DirectX::XMMatrixPerspectiveFovLH(
		DirectX::XM_PIDIV4,								// 視野角４５度
		static_cast<float>(w) / static_cast<float>(h),	// アスペクト比
		0.1f, 100.f										// ニアクリップ、ファークリップ
	);

	_view = DirectX::XMMatrixLookAtLH(
		DirectX::XMLoadFloat3(&_position),
		DirectX::XMLoadFloat3(&_target),
		DirectX::XMLoadFloat3(&_up)
	);
}