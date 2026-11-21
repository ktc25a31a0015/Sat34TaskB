#pragma once

#include "d3d12.h"

#include "Device.h"
#include "Shader.h"
#include "RootSignature.h"

#include <wrl/client.h>

using Microsoft::WRL::ComPtr;

class PipelineStateObject
{
public:
	PipelineStateObject() = default;
	~PipelineStateObject() = default;

private:
	ComPtr<ID3D12PipelineState> _pipelineState;

public:
	bool create(const Device& device, const Shader& shader, const RootSignature& rootSignature);
	ComPtr<ID3D12PipelineState> get() const noexcept { return _pipelineState; };
};