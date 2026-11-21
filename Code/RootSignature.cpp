#include "RootSignature.h"

#include <cassert>

bool RootSignature::create(const Device& device) {
	_rootSignature = nullptr;

	// 描画に必要なリソースをシェーダーに伝える
	// 今回は特にリソースを利用しないので空で用意
	D3D12_ROOT_SIGNATURE_DESC rootSignatureDesc{};
	rootSignatureDesc.NumParameters = 0;
	rootSignatureDesc.pParameters = nullptr;
	rootSignatureDesc.NumStaticSamplers = 0;
	rootSignatureDesc.pStaticSamplers = nullptr;
	rootSignatureDesc.Flags = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT;

	// ルートシグネチャをシリアライズ
	ID3DBlob* signature = nullptr;
	ID3DBlob* error = nullptr; // シリアライズ成功時は nullptr のまま
	D3D12SerializeRootSignature(
		&rootSignatureDesc,
		D3D_ROOT_SIGNATURE_VERSION_1,
		&signature,
		&error
	);

	if (error) {
		assert(false && "ルートシグネチャのシリアライズに失敗");

		return false;
	}

	// ルートシグネチャオブジェクトを作成
	device.get()->CreateRootSignature(
		0,
		signature->GetBufferPointer(),	// ノードマスク（GPU が複数ある時などに必要な指定）
		signature->GetBufferSize(),		// データサイズ
		IID_PPV_ARGS(&_rootSignature)	// 作成されるオブジェクト
	);

	return true;
}