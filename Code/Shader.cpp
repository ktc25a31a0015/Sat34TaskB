#include "Shader.h"

#include <d3dcompiler.h>
#include <cassert>

#pragma comment(lib, "d3dcompiler.lib")

bool Shader::create() {
	ComPtr<ID3DBlob> error = nullptr; // コンパイル成功時は nullptr のまま

	// 頂点シェーダーのコンパイル
	auto res = D3DCompileFromFile(
		L"Code\\VertexShader.hlsl",	// ソースファイル
		nullptr,				// マクロ定義
		nullptr,				// インクルードハンドラ
		"vs",					// エントリーポイント
		"vs_5_0",				// シェーダーモデル
		D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION, // コンパイルフラグ
		0,						// エフェクトフラグ
		&_vertexShader,			// コンパイル結果
		&error					// エラー情報
	);
	if (FAILED(res))
	{
		if (error)
		{
			OutputDebugStringA(
				static_cast<const char*>(error->GetBufferPointer())
			);
		}

		return false;
	}

	// ピクセルシェーダーのコンパイル
	res = D3DCompileFromFile(
		L"Code\\PixelShader.hlsl",
		nullptr,
		nullptr,
		"ps",
		"ps_5_0",
		0,
		0,
		&_pixelShader,
		&error
	);
	if (FAILED(res))
	{
		if (error)
		{
			OutputDebugStringA(
				static_cast<const char*>(error->GetBufferPointer())
			);
		}

		return false;
	}

	return true;
}