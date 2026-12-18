#include "PipelineStateObject.h"

#include <cassert>

bool PipelineStateObject::create(const Device& device, const Shader& shader, const RootSignature& rootSignature) noexcept {
	D3D12_INPUT_ELEMENT_DESC inputElementDescs[] = {
		{
			"POSITION",									// セマンティック名
			0,											// セマンティックインデックス
			DXGI_FORMAT_R32G32B32_FLOAT,				// データ形式
			0,											// 入力スロット
			0,											// バイトオフセット
			D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,	// 分類
			0											// インスタンスデータ歩進値
		},
		{
			"COLOR",
			0,
			DXGI_FORMAT_R32G32B32A32_FLOAT,
			0,
			12,
			D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
			0
		}
	};

	// ラスタライザステート
	// ポリゴンの塗りつぶし方法や裏面カリングの設定を行う
	D3D12_RASTERIZER_DESC rasterizerDesc{};
	rasterizerDesc.FillMode					= D3D12_FILL_MODE_SOLID;					 // ポリゴンを塗りつぶして描画（WIREFRAME にすると枠線のみ）
	rasterizerDesc.CullMode					= D3D12_CULL_MODE_BACK;						 // 裏面を描画しない（カメラに向いていない面をスキップ）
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
	const D3D12_RENDER_TARGET_BLEND_DESC defRenderTargetBlendDesc = {
		FALSE,                        // ブレンド無効（不透明描画）
		FALSE,                        // 論理演算ブレンド無効
		D3D12_BLEND_ONE,              // 描画元の色をそのまま使う
		D3D12_BLEND_ZERO,             // 描画先の色を無視する
		D3D12_BLEND_OP_ADD,           // 色の合成方式（加算）
		D3D12_BLEND_ONE,              // 描画元のアルファをそのまま使う
		D3D12_BLEND_ZERO,             // 描画先のアルファを無視する
		D3D12_BLEND_OP_ADD,           // アルファの合成方式（加算）
		D3D12_LOGIC_OP_NOOP,          // 論理演算なし
		D3D12_COLOR_WRITE_ENABLE_ALL, // RGBA 全チャンネルに書き込む
	};
	D3D12_BLEND_DESC blendDesc{};
	blendDesc.AlphaToCoverageEnable  = false; // アルファ値を MSAA（Multi-Sample Anti-Aliasing）のカバレッジに変換する機能（通常は FALSE）
	blendDesc.IndependentBlendEnable = false; // 各レンダーターゲットに独立したブレンド設定を使うか（FALSE = 全て[0]番の設定を使う）
	for (UINT i = 0; i < D3D12_SIMULTANEOUS_RENDER_TARGET_COUNT; ++i) {
		blendDesc.RenderTarget[i] = defRenderTargetBlendDesc;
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
	psoDesc.RasterizerState = rasterizerDesc;
	psoDesc.BlendState		= blendDesc;

	// 深度・ステンシル設定（今回は無効）
	psoDesc.DepthStencilState.DepthEnable	= false;
	psoDesc.DepthStencilState.StencilEnable = false;

	// その他設定
	psoDesc.SampleMask				= UINT_MAX;
	psoDesc.PrimitiveTopologyType	= D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
	psoDesc.NumRenderTargets		= 1;
	psoDesc.RTVFormats[0]			= DXGI_FORMAT_R8G8B8A8_UNORM; // スワップチェーン作成時のフォーマットと一致させる
	psoDesc.SampleDesc.Count		= 1;

	// PSO作成
	auto res = device.get()->CreateGraphicsPipelineState(&psoDesc, IID_PPV_ARGS(&_pipelineState));
	if (FAILED(res)) {
		assert(false && "パイプラインステートの作成に失敗");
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