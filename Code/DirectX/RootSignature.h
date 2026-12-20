#pragma once

#include <d3d12.h>

#include <wrl/client.h>
using Microsoft::WRL::ComPtr;

class RootSignature
{
public:
	RootSignature() = default;
	~RootSignature() = default;

private:
	ComPtr<ID3D12RootSignature> _rootSignature;

public:
	bool create();
	ComPtr<ID3D12RootSignature> get() const noexcept;
};