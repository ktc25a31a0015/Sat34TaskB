#pragma once

#include <DirectXMath.h>

class Window;

class Camera final {
public:
	Camera() = default;
	~Camera() = default;

public:
	struct ConstBufferData {
		DirectX::XMMATRIX _view{};
		DirectX::XMMATRIX _projection{};
	};

private:
	DirectX::XMMATRIX _view{};
	DirectX::XMMATRIX _projection{};

	DirectX::XMFLOAT3 _position{};	// カメラの位置
	DirectX::XMFLOAT3 _target{};	// カメラの注視点
	DirectX::XMFLOAT3 _up{};		// カメラの上方向

public:
	void initialize(const Window& window) noexcept;

	DirectX::XMMATRIX XM_CALLCONV viewMatrix() const noexcept { return _view; }

	DirectX::XMMATRIX XM_CALLCONV projection() const noexcept { return _projection; }
};