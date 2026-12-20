#pragma once

#include "../../DirectX/Device.h"
#include "../../DirectX/CommandList.h"

#include <DirectXMath.h>
#include <wrl/client.h>
#include <span>
#include <array>

using Microsoft::WRL::ComPtr;

class PolygonBase {
public:
	struct ConstBufferData {
		DirectX::XMMATRIX _world{};
		DirectX::XMFLOAT4 _color{};
	};

	struct Vertex {
		DirectX::XMFLOAT3 position;
		DirectX::XMFLOAT4 color;
		DirectX::XMFLOAT2 uv;
	};

public:
	explicit PolygonBase(const UINT vertexCount, const D3D_PRIMITIVE_TOPOLOGY topology, std::span<const Vertex> vertices, std::span<const uint16_t> indices)
		: _vertexCount(vertexCount), _topology(topology), _vertices(vertices), _indices(indices) {}
	~PolygonBase() = default;

protected:
	const UINT _vertexCount;
	const D3D_PRIMITIVE_TOPOLOGY _topology;
	const std::span<const Vertex> _vertices;
	const std::span<const uint16_t> _indices;

	ComPtr<ID3D12Resource> _vertexBuffer{};
	ComPtr<ID3D12Resource> _indexBuffer{};

	D3D12_VERTEX_BUFFER_VIEW _vertexBufferView = {};
	D3D12_INDEX_BUFFER_VIEW  _indexBufferView  = {};

public:
	bool create(const Device& device) noexcept;
	
	void draw(const CommandList& commandList) noexcept;

private:
	bool createVertexBuffer(const Device& device) noexcept;
	bool createIndexBuffer(const Device& device)  noexcept;
};