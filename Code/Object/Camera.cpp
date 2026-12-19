#include "Camera.h"

#include "../Window/Input.h"

#include <cmath>

namespace {
	constexpr float _eyeMoveSpeed		= 0.06f; // カメラの移動速度
	constexpr float _destTargetToView	= -5.f;	 // 注視点からカメラまでの距離
}

void Camera::initialize() noexcept {
	_position = DirectX::XMFLOAT3(0.f, 0.f, _destTargetToView);
	_target = DirectX::XMFLOAT3(0.f, 0.f, 0.f);
	_up = DirectX::XMFLOAT3(0.f, 1.f, 0.f);

	_projection = DirectX::XMMatrixPerspectiveFovLH(
		DirectX::XM_PIDIV4,	// 視野角４５度
		1280.f / 720.f,		// アスペクト比
		0.1f,				// ニアクリップ
		100.f				// ファークリップ
	);
}

void Camera::update() noexcept {
	static float angle = 0.f;

	// 左右の矢印キーで移動
	if (Input::instance().getKey(VK_LEFT)) {
		angle += _eyeMoveSpeed;
		_position.x = _destTargetToView * std::sinf(angle);
		_position.z = _destTargetToView * std::cosf(angle);
	}
	else if (Input::instance().getKey(VK_RIGHT)) {
		angle -= _eyeMoveSpeed;
		_position.x = _destTargetToView * std::sinf(angle);
		_position.z = _destTargetToView * std::cosf(angle);
	}

	// ビュー行列の計算
	_view = DirectX::XMMatrixLookAtLH(
		DirectX::XMLoadFloat3(&_position),
		DirectX::XMLoadFloat3(&_target),
		DirectX::XMLoadFloat3(&_up)
	);
}

DirectX::XMMATRIX XM_CALLCONV Camera::viewMatrix() const noexcept {
	return _view;
}

DirectX::XMMATRIX XM_CALLCONV Camera::projection() const noexcept {
	return _projection;
}