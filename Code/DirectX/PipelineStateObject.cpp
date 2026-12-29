#include "PipelineStateObject.h"

#include "Device.h"
#include "RootSignature.h"
#include "Shader.h"
#include "SwapChain.h"

#include <cassert>

namespace BlendState {
	// 不透明描画
	constexpr D3D12_RENDER_TARGET_BLEND_DESC opaqueDesc = {
		FALSE,                        // ブレンドの有効性（論理操作との同時有効は不可能）
		FALSE,                        // 論理操作の有効性（ブレンドとの同時有効は不可能）
		D3D12_BLEND_ONE,              // 出力する RGB 値に実行する操作
		D3D12_BLEND_ZERO,             // 現在の RGB 値に実行する操作
		D3D12_BLEND_OP_ADD,           // RGB の合成方法
		D3D12_BLEND_ONE,              // 出力するアルファ値に実行する操作
		D3D12_BLEND_ZERO,             // 現在のアルファ値に実行する操作
		D3D12_BLEND_OP_ADD,           // アルファの合成方法
		D3D12_LOGIC_OP_NOOP,          // 構成する論理操作
		D3D12_COLOR_WRITE_ENABLE_ALL, // RGBA のどれを書き込むか
	};

	// 半透明合成
	// ガラスや水、パーティクルエフェクトなどの表現に使用する

	/* ※描画する際の注意点
	* 
	* 深度書き込みを無効化する（ DepthWriteMask = ZERO ）
	* 深度テストは有効にする（ DepthEnable = TRUE ）
	* 不透明オブジェクトを先に描画する
	* 半透明オブジェクトは奥から手前の順で描画する
	* ソート処理による描画順制御が必要
	*/
	constexpr D3D12_RENDER_TARGET_BLEND_DESC alphaDesc = {
		TRUE,
		FALSE,
		D3D12_BLEND_SRC_ALPHA,
		D3D12_BLEND_INV_SRC_ALPHA, // INV = Inverse（ 1 - アルファ値）
		D3D12_BLEND_OP_ADD,
		D3D12_BLEND_ONE,
		D3D12_BLEND_ZERO,
		D3D12_BLEND_OP_ADD,
		D3D12_LOGIC_OP_NOOP,
		D3D12_COLOR_WRITE_ENABLE_ALL,
	};

	// 加算合成
	// 光や炎、爆発などの発光表現に使用する
	// 重ねるほど明るくなる特性を持つ
	constexpr D3D12_RENDER_TARGET_BLEND_DESC additiveDesc = {
		TRUE,
		FALSE,
		D3D12_BLEND_DEST_COLOR,
		D3D12_BLEND_ONE,
		D3D12_BLEND_OP_ADD,
		D3D12_BLEND_ONE,
		D3D12_BLEND_ZERO,
		D3D12_BLEND_OP_ADD,
		D3D12_LOGIC_OP_NOOP,
		D3D12_COLOR_WRITE_ENABLE_ALL,
	};

	// 乗算合成
	// 影や暗闇の表現、色の調整に使用する
	// 重ねるほど暗くなる特性を持つ
	constexpr D3D12_RENDER_TARGET_BLEND_DESC multiplyDesc = {
		TRUE,
		FALSE,
		D3D12_BLEND_DEST_COLOR,
		D3D12_BLEND_ZERO,
		D3D12_BLEND_OP_ADD,
		D3D12_BLEND_ONE,
		D3D12_BLEND_ZERO,
		D3D12_BLEND_OP_ADD,
		D3D12_LOGIC_OP_NOOP,
		D3D12_COLOR_WRITE_ENABLE_ALL,
	};

	// 減算合成
	// 特殊なエフェクトや色の反転表現に使用する
	constexpr D3D12_RENDER_TARGET_BLEND_DESC subtractDesc = {
		TRUE,
		FALSE,
		D3D12_BLEND_SRC_ALPHA,
		D3D12_BLEND_ONE,
		D3D12_BLEND_OP_REV_SUBTRACT,
		D3D12_BLEND_ONE,
		D3D12_BLEND_ZERO,
		D3D12_BLEND_OP_ADD,
		D3D12_LOGIC_OP_NOOP,
		D3D12_COLOR_WRITE_ENABLE_ALL,
	};
}

bool PipelineStateObject::create(const Shader& shader, const RootSignature& rootSignature) noexcept {
	D3D12_INPUT_ELEMENT_DESC inputElementDescs[] = {
		{
			"POSITION",									// セマンティック名
			0,											// セマンティックインデックス
			DXGI_FORMAT_R32G32B32_FLOAT,				// データ形式
			0,											// 入力スロット
			D3D12_APPEND_ALIGNED_ELEMENT,				// バイトオフセット
			D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,	// 分類
			0											// インスタンスデータ歩進値
		},
		{
			"COLOR",
			0,
			DXGI_FORMAT_R32G32B32A32_FLOAT,
			0,
			D3D12_APPEND_ALIGNED_ELEMENT,
			D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
			0
		},
		{
			"TEXCOORD",
			0,
			DXGI_FORMAT_R32G32_FLOAT,
			0,
			D3D12_APPEND_ALIGNED_ELEMENT,
			D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
			0
		}
	};

	// デプスステートの設定
	D3D12_DEPTH_STENCIL_DESC depthDesc{};
	depthDesc.DepthEnable	 = true;
	depthDesc.StencilEnable	 = false;
	depthDesc.DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ALL;
	depthDesc.DepthFunc		 = D3D12_COMPARISON_FUNC_LESS;

	// ラスタライザステート
	// ポリゴンの塗りつぶし方法や裏面カリングの設定を行う
	D3D12_RASTERIZER_DESC rasterizerDesc{};
	rasterizerDesc.FillMode					= D3D12_FILL_MODE_SOLID;					 // ポリゴンを塗りつぶして描画（WIREFRAME にすると枠線のみ）
	rasterizerDesc.CullMode					= D3D12_CULL_MODE_NONE;						 // 裏面を描画しない（カメラに向いていない面をスキップ）
	rasterizerDesc.FrontCounterClockwise	= false;									 // 時計回りの頂点順を表面とする（FALSE が DirectX の既定）
	rasterizerDesc.DepthBias				= D3D12_DEFAULT_DEPTH_BIAS;					 // 深度値のオフセット（ポリゴン重なり対策）
	rasterizerDesc.DepthBiasClamp			= D3D12_DEFAULT_DEPTH_BIAS_CLAMP;			 // 深度 の最大値
	rasterizerDesc.SlopeScaledDepthBias		= D3D12_DEFAULT_SLOPE_SCALED_DEPTH_BIAS;	 // 傾きに応じた深度値
	rasterizerDesc.DepthClipEnable			= true;										 // 奥行き（深度）方向の範囲外をクリップする
	rasterizerDesc.MultisampleEnable		= false;									 // ライン描画のアンチエイリアス方式の切り替え（MSAA の有無は SampleDesc で決まる）
	rasterizerDesc.AntialiasedLineEnable	= false;									 // ライン描画時のアンチエイリアスを使わない
	rasterizerDesc.ForcedSampleCount		= 0;										 // サンプル数の強制指定なし（0 = 既定値を使用）
	rasterizerDesc.ConservativeRaster		= D3D12_CONSERVATIVE_RASTERIZATION_MODE_OFF; // 保守的ラスタライズを使わない（通常は OFF）

	// ブレンドステート
	// 描画結果の合成方法を設定する
	D3D12_BLEND_DESC blendDesc{};
	blendDesc.AlphaToCoverageEnable  = false; // アルファ値を MSAA（Multi-Sample Anti-Aliasing）のカバレッジに変換する機能（通常は FALSE）
	blendDesc.IndependentBlendEnable = false; // 各レンダーターゲットに独立したブレンド設定を使うか（FALSE = 全て[0]番の設定を使う）
	// 設定可能な全てのレンダーターゲットに同じ設定を適用する
	for (UINT i = 0; i < D3D12_SIMULTANEOUS_RENDER_TARGET_COUNT; ++i) {
		blendDesc.RenderTarget[i] = BlendState::alphaDesc;
	}

	// パイプラインステート
	// 各種設定を構造体にまとめる
	D3D12_GRAPHICS_PIPELINE_STATE_DESC psoDesc = {};
	psoDesc.InputLayout = { inputElementDescs, _countof(inputElementDescs) };
	psoDesc.pRootSignature = rootSignature.get().Get();

	// シェーダー設定
	psoDesc.VS = { shader.vertexShader().Get()->GetBufferPointer(), shader.vertexShader().Get()->GetBufferSize()};
	psoDesc.PS = { shader.pixelShader().Get()->GetBufferPointer(), shader.pixelShader().Get()->GetBufferSize()};

	// 設定したステート
	psoDesc.RasterizerState		= rasterizerDesc;
	psoDesc.BlendState			= blendDesc;
	psoDesc.DepthStencilState	= depthDesc;

	// その他設定
	psoDesc.DSVFormat				= DXGI_FORMAT_D32_FLOAT;
	psoDesc.SampleMask				= UINT_MAX;
	psoDesc.PrimitiveTopologyType	= D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
	psoDesc.NumRenderTargets		= 1;
	psoDesc.RTVFormats[0]			= SwapChain::format; // スワップチェーン作成時のフォーマットと一致させる
	psoDesc.SampleDesc.Count		= 1;

	// PSO作成
	auto res = Device::instance().get()->CreateGraphicsPipelineState(&psoDesc, IID_PPV_ARGS(&_pipelineState));
	if (FAILED(res)) {
		assert(false && "パイプラインステートの作成に失敗");

		return false;
	}

	return true;
}

ComPtr<ID3D12PipelineState> PipelineStateObject::get() const noexcept {
	if (!_pipelineState) {
		assert(false && "パイプラインステートが未作成です。");

		return nullptr;
	}

	return _pipelineState;
};