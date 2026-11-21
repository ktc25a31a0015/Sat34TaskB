#include "PipelineStateObject.h"

bool PipelineStateObject::create(const Device& device, const Shader& shader, const RootSignature& rootSignature) {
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

	D3D12_GRAPHICS_PIPELINE_STATE_DESC psoDesc = {};
	psoDesc.InputLayout = { inputElementDescs, _countof(inputElementDescs) };

	psoDesc.pRootSignature = rootSignature.get().Get();

	psoDesc.VS = { shader.vertexShader().Get()->GetBufferPointer(), shader.vertexShader().Get()->GetBufferSize()};
	psoDesc.PS = { shader.pixelShader().Get()->GetBufferPointer(), shader.pixelShader().Get()->GetBufferSize()};

	// レンダリング状態設定
	psoDesc.RasterizerState.FillMode = D3D12_FILL_MODE_SOLID;       // ポリゴンを塗りつぶして描画（WIREFRAME にすると枠線のみ）
	psoDesc.RasterizerState.CullMode = D3D12_CULL_MODE_BACK;        // 裏面を描画しない（カメラに向いていない面をスキップ）
	psoDesc.RasterizerState.FrontCounterClockwise = FALSE;                       // 時計回りの頂点順を表面とする（FALSE が DirectX の既定）
	psoDesc.RasterizerState.DepthBias = 0;                           // 深度値のオフセット（ポリゴン重なり対策。通常は 0）
	psoDesc.RasterizerState.DepthBiasClamp = 0.0f;                        // DepthBias の最大値（通常は 0.0f）
	psoDesc.RasterizerState.SlopeScaledDepthBias = 0.0f;                        // 傾きに応じた深度オフセット（通常は 0.0f）
	psoDesc.RasterizerState.DepthClipEnable = TRUE;                        // 奥行き（深度）方向の範囲外をクリップする
	psoDesc.RasterizerState.MultisampleEnable = FALSE;                       // ライン描画のアンチエイリアス方式の切り替え（MSAA の有無は SampleDesc で決まる）
	psoDesc.RasterizerState.AntialiasedLineEnable = FALSE;                       // ライン描画時のアンチエイリアスを使わない
	psoDesc.RasterizerState.ForcedSampleCount = 0;                           // サンプル数の強制指定なし（0 = 既定値を使用）
	psoDesc.RasterizerState.ConservativeRaster = D3D12_CONSERVATIVE_RASTERIZATION_MODE_OFF; // 保守的ラスタライズを使わない（通常は OFF）

	psoDesc.BlendState.AlphaToCoverageEnable = FALSE; // アルファ値を MSAA（Multi-Sample Anti-Aliasing）のカバレッジに変換する機能（通常は FALSE）
	psoDesc.BlendState.IndependentBlendEnable = FALSE; // 各レンダーターゲットに独立したブレンド設定を使うか（FALSE = 全て[0]番の設定を使う）

	// 以下はレンダーターゲット[0]のブレンド設定（半透明合成をしない通常の不透明描画）
	psoDesc.BlendState.RenderTarget[0].BlendEnable = FALSE;                       // ブレンド無効（不透明描画）
	psoDesc.BlendState.RenderTarget[0].LogicOpEnable = FALSE;                       // 論理演算ブレンド無効
	psoDesc.BlendState.RenderTarget[0].SrcBlend = D3D12_BLEND_ONE;             // 描画元の色をそのまま使う
	psoDesc.BlendState.RenderTarget[0].DestBlend = D3D12_BLEND_ZERO;            // 描画先の色を無視する
	psoDesc.BlendState.RenderTarget[0].BlendOp = D3D12_BLEND_OP_ADD;          // 色の合成方式（加算）
	psoDesc.BlendState.RenderTarget[0].SrcBlendAlpha = D3D12_BLEND_ONE;             // 描画元のアルファをそのまま使う
	psoDesc.BlendState.RenderTarget[0].DestBlendAlpha = D3D12_BLEND_ZERO;            // 描画先のアルファを無視する
	psoDesc.BlendState.RenderTarget[0].BlendOpAlpha = D3D12_BLEND_OP_ADD;          // アルファの合成方式（加算）
	psoDesc.BlendState.RenderTarget[0].LogicOp = D3D12_LOGIC_OP_NOOP;         // 論理演算なし
	psoDesc.BlendState.RenderTarget[0].RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL; // RGBA 全チャンネルに書き込む

	// 深度・ステンシル設定（今回は無効）
	psoDesc.DepthStencilState.DepthEnable = FALSE;
	psoDesc.DepthStencilState.StencilEnable = FALSE;

	// その他設定
	psoDesc.SampleMask = UINT_MAX;
	psoDesc.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
	psoDesc.NumRenderTargets = 1;
	psoDesc.RTVFormats[0] = DXGI_FORMAT_R8G8B8A8_UNORM; // スワップチェーン作成時のフォーマットと一致させる
	psoDesc.SampleDesc.Count = 1;

	// PSO作成
	device.get()->CreateGraphicsPipelineState(&psoDesc, IID_PPV_ARGS(&_pipelineState));

	return true;
}