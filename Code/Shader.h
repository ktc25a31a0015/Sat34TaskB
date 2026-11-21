#pragma once

#include "d3d12.h"

#include <wrl/client.h>

using Microsoft::WRL::ComPtr;

class Shader
{
public:
	Shader() = default;
	~Shader() = default;

private:
	ComPtr<ID3DBlob> _vertexShader;
	ComPtr<ID3DBlob> _pixelShader;

public:
	bool create();

	ComPtr<ID3DBlob> vertexShader() const noexcept { return _vertexShader; };
	ComPtr<ID3DBlob> pixelShader() const noexcept { return _pixelShader; };
};