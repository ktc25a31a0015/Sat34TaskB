#include "Texture.h"

#include "../../DirectX/CommandList.h"
#include "../../DirectX/DescriptorHeap.h"
#include "../../DirectX/Device.h"
#include "DirectXTex.h"

#include <cassert>

bool Texture::create(const wchar_t* filePath, UINT slotIndex) noexcept {
	/* テクスチャデータの読み込み */
	DirectX::ScratchImage image;

	// WIC 経由で PNG / JPG などを読み込む
	HRESULT res = DirectX::LoadFromWICFile(
		filePath,
		DirectX::WIC_FLAGS_NONE,
		nullptr,
		image
	);
	if (FAILED(res)) {
		assert(false && "テクスチャの読み込みに失敗しました");

		return false;
	}

	// ピクセルデータへのポインタを取得
	const auto* pImage = image.GetImages();

	/* GPU リソースの作成 */
	D3D12_HEAP_PROPERTIES defaultHeap{};
	defaultHeap.Type = D3D12_HEAP_TYPE_DEFAULT;

	D3D12_RESOURCE_DESC texDesc{};
	texDesc.Dimension		 = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
	texDesc.Width			 = pImage->width;
	texDesc.Height			 = pImage->height;
	texDesc.DepthOrArraySize = 1;
	texDesc.MipLevels		 = 1;
	texDesc.Format			 = pImage->format;
	texDesc.SampleDesc.Count = 1;
	texDesc.Layout			 = D3D12_TEXTURE_LAYOUT_UNKNOWN;
	texDesc.Flags			 = D3D12_RESOURCE_FLAG_NONE;

	// デバイスを取得
	auto* const device = Device::instance().get().Get();

	res = device->CreateCommittedResource(
		&defaultHeap,
		D3D12_HEAP_FLAG_NONE,
		&texDesc,
		D3D12_RESOURCE_STATE_COPY_DEST, // コピー先として初期化
		nullptr,
		IID_PPV_ARGS(&_texResource)
	);
	if (FAILED(res)) {
		assert(false && "SRV 用テクスチャリソースの作成に失敗しました");

		return false;
	}

	/* アップロードバッファのサイズ取得 */
	UINT64 uploadSize = 0;
	D3D12_PLACED_SUBRESOURCE_FOOTPRINT footprint{};
	UINT numRows = 0;
	UINT64 rowSizeBytes = 0;

	device->GetCopyableFootprints(
		&texDesc, 0, 1, 0,
		&footprint,
		&numRows,
		&rowSizeBytes,
		&uploadSize // 必要なアップロードバッファのサイズ
	);

	/* アップロードバッファの作成 */
	D3D12_HEAP_PROPERTIES uploadHeap{};
	uploadHeap.Type = D3D12_HEAP_TYPE_UPLOAD; // CPU が書き込めるメモリ

	D3D12_RESOURCE_DESC uploadDesc{};
	uploadDesc.Dimension		= D3D12_RESOURCE_DIMENSION_BUFFER;
	uploadDesc.Width			= uploadSize;
	uploadDesc.Height			= 1;
	uploadDesc.DepthOrArraySize = 1;
	uploadDesc.MipLevels		= 1;
	uploadDesc.Format			= DXGI_FORMAT_UNKNOWN;
	uploadDesc.SampleDesc.Count = 1;
	uploadDesc.Layout			= D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
	uploadDesc.Flags			= D3D12_RESOURCE_FLAG_NONE;

	res = device->CreateCommittedResource(
		&uploadHeap,
		D3D12_HEAP_FLAG_NONE,
		&uploadDesc,
		D3D12_RESOURCE_STATE_GENERIC_READ,
		nullptr,
		IID_PPV_ARGS(&_uploadBuffer)
	);
	if (FAILED(res)) {
		assert(false && "アップロードバッファの作成に失敗しました");

		return false;
	}

	BYTE* mapped = nullptr;
	_uploadBuffer->Map(0, nullptr, reinterpret_cast<void**>(&mapped));

	// ピクセルデータを行ごとにコピー
	for (UINT row = 0; row < numRows; ++row) {
		memcpy(
			mapped + footprint.Footprint.RowPitch * row,
			pImage->pixels + pImage->rowPitch * row,
			pImage->rowPitch // １行分のバイト数
		);
	}

	_uploadBuffer->Unmap(0, nullptr);

	// コマンドリストの取得
	auto* const commandList = CommandList::instance().get().Get();

	/* VRAM へのコピー */
	// コピー元
	D3D12_TEXTURE_COPY_LOCATION src{};
	src.pResource		= _uploadBuffer.Get();
	src.Type			= D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;
	src.PlacedFootprint = footprint;

	// コピー先
	D3D12_TEXTURE_COPY_LOCATION dst{};
	dst.pResource		 = _texResource.Get();
	dst.Type			 = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
	dst.SubresourceIndex = 0;

	commandList->CopyTextureRegion(&dst, 0, 0, 0, &src, nullptr);

	D3D12_RESOURCE_BARRIER barrier{};
	barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
	barrier.Transition.pResource	= _texResource.Get();
	barrier.Transition.StateBefore	= D3D12_RESOURCE_STATE_COPY_DEST;
	barrier.Transition.StateAfter	= D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
	barrier.Transition.Subresource	= D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;

	commandList->ResourceBarrier(1, &barrier);

	// 共通ヒープの指定スロット（slotIndex = 3）に SRV を作成
	D3D12_SHADER_RESOURCE_VIEW_DESC viewDesc{};
	viewDesc.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
	viewDesc.Format = texDesc.Format;
	viewDesc.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D;
	viewDesc.Texture2D.MipLevels = 1;

	// ディスクリプタヒープを取得
	auto* const heap = DescriptorHeap::instance().shaderHeap().Get();

	UINT increment = device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
	auto cpuHandle = heap->GetCPUDescriptorHandleForHeapStart();
	cpuHandle.ptr += increment * slotIndex;

	device->CreateShaderResourceView(_texResource.Get(), &viewDesc, cpuHandle);

	// GPUハンドルをメンバ変数 _gpuHandle に保存しておく
	_gpuHandle = heap->GetGPUDescriptorHandleForHeapStart();
	_gpuHandle.ptr += increment * slotIndex;

	return true;
}