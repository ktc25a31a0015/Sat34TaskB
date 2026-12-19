#pragma once

#include "../DirectX/Device.h"
#include "../DirectX/CommandList.h"

#include <DirectXMath.h>
#include <wrl/client.h>

using Microsoft::WRL::ComPtr;

class Quad final {
public:
	Quad() = default;
	~Quad() = default;

public:
	struct ConstBufferData {
		DirectX::XMMATRIX _world{};
		DirectX::XMFLOAT4 _color{};
	};

private:
	ComPtr<ID3D12Resource> _vertexBuffer{};
	ComPtr<ID3D12Resource> _indexBuffer{};
	
	D3D12_VERTEX_BUFFER_VIEW _vertexBufferView = {};
	D3D12_INDEX_BUFFER_VIEW  _indexBufferView  = {};

public:
	bool create(const Device& device) noexcept;

	void draw(const CommandList& commandList) noexcept;

private:
	bool createVertexBuffer(const Device& device) noexcept;
	bool createIndexBuffer(const Device& deivce) noexcept;
};