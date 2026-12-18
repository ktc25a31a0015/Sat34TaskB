#pragma once

#include "../DirectX/CommandList.h"
#include "../DirectX/Device.h"
#include "d3d12.h"
#include "DirectXMath.h"

#include <wrl/client.h>

using Microsoft::WRL::ComPtr;

struct Vertex
{
	DirectX::XMFLOAT3 position; // 頂点座標 (x, y, z)
	DirectX::XMFLOAT4 color; // 頂点色 (r, g, b, a)
};

class Triangle final
{
public:
	Triangle() = default;
	~Triangle() = default;

public:
	struct ConstantBufferData {
		DirectX::XMMATRIX _world{};
		DirectX::XMFLOAT4 _color{};
	};

private:
	ComPtr<ID3D12Resource> _vertexBuffer{};
	ComPtr<ID3D12Resource> _indexBuffer{};

	D3D12_VERTEX_BUFFER_VIEW _vertexBufferView = {};
	D3D12_INDEX_BUFFER_VIEW _indexBufferView = {};

public:
	bool create(const Device& Device) noexcept;
	bool createVertexBuffer(const Device& device) noexcept;
	bool createIndexBuffer(const Device& Device) noexcept;

	void draw(const CommandList& commandList) noexcept;
};