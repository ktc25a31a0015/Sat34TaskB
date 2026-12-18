#include "Triangle.h"

#include <cassert>

bool Triangle::createVertexBuffer(const Device& device) noexcept {
	Vertex triangleVertices[] = {
		{ { 0.f, 0.5f, 0.f }, { 1.f, 0.f, 0.f, 1.f } },   // 上頂点（赤色）
		{ { 0.5f, -0.5f, 0.f }, { 0.f, 1.f, 0.f, 1.f } }, // 右下頂点（緑色）
		{ { -0.5f, -0.5f, 0.f }, { 0.f, 0.f, 1.f, 1.f } } // 左下頂点（青色）
	};

	// 頂点データのサイズ
	const auto vertexBufferSize = sizeof(triangleVertices);

	// CPU からデータを送り込めるメモリの要求
	D3D12_HEAP_PROPERTIES heapProperty{};
	heapProperty.Type					= D3D12_HEAP_TYPE_UPLOAD;
	heapProperty.CPUPageProperty		= D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
	heapProperty.MemoryPoolPreference	= D3D12_MEMORY_POOL_UNKNOWN;
	heapProperty.CreationNodeMask		= 1;
	heapProperty.VisibleNodeMask		= 1;

	// 頂点データ分のサイズの１次元バッファ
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

	// 上の２つの条件でリソースを作成
	auto res = device.get()->CreateCommittedResource(
		&heapProperty,						// どこのメモリを使うか
		D3D12_HEAP_FLAG_NONE,				// ヒープフラグ
		&resourceDesc,						// どんなリソースを作るか
		D3D12_RESOURCE_STATE_GENERIC_READ,	// 初期状態
		nullptr,							// クリア値
		IID_PPV_ARGS(&_vertexBuffer)		// 作成されるリソース
	);
	if (FAILED(res)) {
		assert(false && "頂点バッファの作成に失敗");

		return false;
	}

	// 頂点バッファにデータを転送する
	// CPU からアクセス可能なアドレスを取得
	Vertex* data{};

	// バッファをマップ (CPU から更新開始)
	// VertexBuffer を直接利用するのでなく、data を介して更新するイメージ
	res = _vertexBuffer->Map(0, nullptr, reinterpret_cast<void**>(&data));
	if (FAILED(res)) {
		assert(false && "頂点バッファのマップに失敗");

		return false;
	}

	// 頂点データをコピー
	memcpy(data, triangleVertices, vertexBufferSize);

	// コピーが終わったためマップ解除（CPU から更新終了）
	// これが終わると GPU から参照できるメモリ領域にコピー済みなので、triangleVerticesは不要になる
	_vertexBuffer->Unmap(0, nullptr);

	// 描画の際に利用するビュー
	_vertexBufferView.BufferLocation	= _vertexBuffer->GetGPUVirtualAddress(); // GPU から見た時のデータ格納アドレス（GPU 仮想アドレス）
	_vertexBufferView.StrideInBytes		= sizeof(Vertex);						 // １頂点のサイズ
	_vertexBufferView.SizeInBytes		= vertexBufferSize;						 // 全体のサイズ

	return true;
}

bool Triangle::createIndexBuffer(const Device& device) noexcept {
	uint16_t triangleIndices[] = { 0, 1, 2 }; // 三角形を構成する頂点のインデックス

	// インデックスデータのサイズ
	const auto indexBufferSize = sizeof(triangleIndices);

	// ヒープの設定を指定
	D3D12_HEAP_PROPERTIES heapProperty{};
	heapProperty.Type					= D3D12_HEAP_TYPE_UPLOAD;
	heapProperty.CPUPageProperty		= D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
	heapProperty.MemoryPoolPreference	= D3D12_MEMORY_POOL_UNKNOWN;
	heapProperty.CreationNodeMask		= 1;
	heapProperty.VisibleNodeMask		= 1;

	// リソースの設定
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
		&heapProperty,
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

	// インデックスバッファにデータを転送する
	uint16_t* data{};
	res = _indexBuffer->Map(0, nullptr, reinterpret_cast<void**>(&data));
	if (FAILED(res)) {
		assert(false && "インデックスバッファのマップに失敗");

		return false;
	}

	memcpy_s(data, indexBufferSize, triangleIndices, indexBufferSize);
	// ここまで来たら GPU が利用するメモリ領域（VRAM）にコピー済みなので、triangleIndices は不要になる
	_indexBuffer->Unmap(0, nullptr);

	// インデックスバッファビュー作成
	_indexBufferView.BufferLocation = _indexBuffer->GetGPUVirtualAddress();
	_indexBufferView.SizeInBytes	= indexBufferSize;
	_indexBufferView.Format			= DXGI_FORMAT_R16_UINT; // triangleIndices の型が 16bit 符号なし整数なので R16_UINT

	return true;
}

bool Triangle::create(const Device& device) noexcept {
	// 頂点バッファの生成
	if (!createVertexBuffer(device)) return false;

	// インデックスバッファの生成
	if (!createIndexBuffer(device)) return false;

	return true;
}

void Triangle::draw(const CommandList& commandList) noexcept {
	// 頂点バッファの設定
	commandList.get()->IASetVertexBuffers(0, 1, &_vertexBufferView);

	// インデックスバッファの設定
	commandList.get()->IASetIndexBuffer(&_indexBufferView);

	// プリミティブ形状の設定
	commandList.get()->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	// 描画コマンド
	commandList.get()->DrawIndexedInstanced(3, 1, 0, 0, 0);
}