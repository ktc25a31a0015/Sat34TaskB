#pragma once

#include <d3d12.h>

#include <wrl/client.h>
using Microsoft::WRL::ComPtr;

class Shader;
class RootSignature;

class PipelineStateObject
{
public:
	PipelineStateObject() = default;
	~PipelineStateObject() = default;

private:
	ComPtr<ID3D12PipelineState> _pipelineState;

public:
	bool create(const Shader& shader, const RootSignature& rootSignature) noexcept;
	ComPtr<ID3D12PipelineState> get() const noexcept;
};