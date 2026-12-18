#include "Shader.h"

#include <d3dcompiler.h>
#include <cassert>
#include <string>

#pragma comment(lib, "d3dcompiler.lib")

bool Shader::create() {
	ComPtr<ID3DBlob> error = nullptr; // コンパイル成功時は nullptr のまま

	// シェーダーファイルのパス
	const std::string filePath	= "Asset/shader.hlsl";
	const std::wstring temp		= std::wstring(filePath.begin(), filePath.end());

	// 頂点シェーダーのコンパイル
	auto res = D3DCompileFromFile(
		temp.data(),									 // ソースファイル
		nullptr,										 // マクロ定義
		nullptr,										 // インクルードハンドラ
		"vs",											 // エントリーポイント
		"vs_5_0",										 // シェーダーモデル
		D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION, // コンパイルフラグ
		0,												 // エフェクトフラグ
		&_vertexShader,									 // コンパイル結果
		&error											 // エラー情報
	);
	if (FAILED(res))
	{
		assert(false && "頂点シェーダーのコンパイルに失敗しました");
	}

	// ピクセルシェーダーのコンパイル
	res = D3DCompileFromFile(
		temp.data(),
		nullptr,
		nullptr,
		"ps",
		"ps_5_0",
		D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION,
		0,
		&_pixelShader,
		&error
	);
	if (FAILED(res))
	{
		assert(false && "ピクセルシェーダーのコンパイルに失敗しました");
	}

	return true;
}

ComPtr<ID3DBlob> Shader::vertexShader() const noexcept {
	if (!_vertexShader) {
		assert(false && "頂点シェーダーが未作成です。");

		return nullptr;
	}

	return _vertexShader;
}

ComPtr<ID3DBlob> Shader::pixelShader() const noexcept {
	if (!_pixelShader) {
		assert(false && "ピクセルシェーダーが未作成です。");

		return nullptr;
	}

	return _pixelShader;
}