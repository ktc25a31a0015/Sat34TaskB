#include "Quad.h"

#include <cassert>

namespace {
	struct Vertex {
		DirectX::XMFLOAT3 position;
		DirectX::XMFLOAT4 color;
	};
}

bool Quad::createVertexBuffer(const Device& device) noexcept {
	// 頂点データ
	Vertex vertices[] = {
		{ { -0.5f,  0.5f, 0.f }, { 0.f, 1.f, 0.f, 1.f } }, // 左上頂点
		{ {  0.5f,  0.5f, 0.f }, { 0.f, 1.f, 0.f, 1.f } }, // 右上頂点
		{ { -0.5f, -0.5f, 0.f }, { 0.f, 1.f, 0.f, 1.f } }, // 左下頂点
		{ {  0.5f, -0.5f, 0.f }, { 0.f, 1.f, 0.f, 1.f } }, // 右下頂点
	};

	// 頂点データのサイズ
	const auto vertexBufferSize = sizeof(vertices);

	// ヒープの設定を指定
	// CPU からアクセス可能なメモリを利用するための設定
	D3D12_HEAP_PROPERTIES heapProps{};
	heapProps.Type					= D3D12_HEAP_TYPE_UPLOAD;
	heapProps.CPUPageProperty		= D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
	heapProps.MemoryPoolPreference	= D3D12_MEMORY_POOL_UNKNOWN;
	heapProps.CreationNodeMask		= 1;
	heapProps.VisibleNodeMask		= 1;

	// どんなリソースを作成するかの設定
	D3D12_RESOURCE_DESC resourceDesc{};
	resourceDesc.Dimension			= D3D12_RESOURCE_DIMENSION_BUFFER;
	resourceDesc.Alignment			= 0;
	resourceDesc.Width				= vertexBufferSize;
	resourceDesc.Height				= 1;
	resourceDesc.DepthOrArraySize	= 1;
	resourceDesc.MipLevels			= 1;
	resourceDesc.Format				= DXGI_FORMAT_UNKNOWN;
	resourceDesc.SampleDesc.Count	= 1;
	resourceDesc.SampleDesc.Quality = 0;
	resourceDesc.Layout				= D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
	resourceDesc.Flags				= D3D12_RESOURCE_FLAG_NONE;

	// 頂点バッファの生成
	auto res = device.get()->CreateCommittedResource(
		&heapProps,
		D3D12_HEAP_FLAG_NONE,
		&resourceDesc,
		D3D12_RESOURCE_STATE_GENERIC_READ,
		nullptr,
		IID_PPV_ARGS(&_vertexBuffer)
	);
	if (FAILED(res)) {
		assert(false && "頂点バッファの生成に失敗");

		return false;
	}

	// 頂点バッファにデータを転送する
	// CPU からアクセス可能なアドレスを取得
	Vertex* data{};

	// バッファをマップ（ CPU からアクセス可能にする）
	res = _vertexBuffer->Map(0, nullptr, reinterpret_cast<void**>(&data));
	if (FAILED(res)) {
		assert(false && "頂点バッファのマップに失敗");

		return false;
	}

	// 頂点データをコピー
	memcpy_s(data, vertexBufferSize, vertices, vertexBufferSize);

	// ここまで来たら GPU が利用するメモリ領域（ VRAM ）にコピー済みなので、vertices は不要になる
	_vertexBuffer->Unmap(0, nullptr);

	// 頂点バッファビューの設定
	_vertexBufferView.BufferLocation = _vertexBuffer->GetGPUVirtualAddress();	// 頂点バッファのアドレス
	_vertexBufferView.SizeInBytes	 = vertexBufferSize;						// 頂点バッファのサイズ
	_vertexBufferView.StrideInBytes  = sizeof(Vertex);							// 頂点あたりのサイズ
	
	return true;
}

bool Quad::createIndexBuffer(const Device& device) noexcept {
	uint16_t indices[] = { 0, 1, 2, 3 }; // 頂点インデックス（ TRIANGLESTRIP のため Z オーダー（順番）で指定する）

	// インデックスデータのサイズ
	const auto indexBufferSize = sizeof(indices);

	// ヒープの設定を指定
	// CPU からアクセス可能なメモリを利用するための設定
	D3D12_HEAP_PROPERTIES heapProps{};
	heapProps.Type					= D3D12_HEAP_TYPE_UPLOAD;
	heapProps.CPUPageProperty		= D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
	heapProps.MemoryPoolPreference	= D3D12_MEMORY_POOL_UNKNOWN;
	heapProps.CreationNodeMask		= 1;
	heapProps.VisibleNodeMask		= 1;

	// どんなリソースを作成するかの設定
	D3D12_RESOURCE_DESC resourceDesc{};
	resourceDesc.Dimension			= D3D12_RESOURCE_DIMENSION_BUFFER;
	resourceDesc.Alignment			= 0;
	resourceDesc.Width				= indexBufferSize;
	resourceDesc.Height				= 1;
	resourceDesc.DepthOrArraySize	= 1;
	resourceDesc.MipLevels			= 1;
	resourceDesc.Format				= DXGI_FORMAT_UNKNOWN;
	resourceDesc.SampleDesc.Count	= 1;
	resourceDesc.SampleDesc.Quality = 0;
	resourceDesc.Layout				= D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
	resourceDesc.Flags				= D3D12_RESOURCE_FLAG_NONE;

	// インデックスバッファの生成
	auto res = device.get()->CreateCommittedResource(
		&heapProps,
		D3D12_HEAP_FLAG_NONE,
		&resourceDesc,
		D3D12_RESOURCE_STATE_GENERIC_READ,
		nullptr,
		IID_PPV_ARGS(&_indexBuffer)
	);
	if (FAILED(res)) {
		assert(false && "インデックスバッファの生成に失敗");

		return false;
	}

	return true;
}

bool Quad::create(const Device& device) noexcept {
	if (!createVertexBuffer(device))return false;
	if (!createIndexBuffer(device)) return false;

	return true;
}