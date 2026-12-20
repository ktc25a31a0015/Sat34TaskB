// カメラコンスタントバッファ
cbuffer CameraBuffer : register(b0) {
	matrix view;
	matrix projection;
};

// ポリゴンコンスタントバッファ
cbuffer PolygonBuffer : register(b1)
{
    matrix world;
    float4 color;
}

Texture2D g_texture : register(t0);
SamplerState g_sampler : register(s0);

struct VSInput {
	float3 position : POSITION; //入力：頂点座標
	float4 color	: COLOR;	// 入力：頂点色
	float2 uv		: TEXCOORD;	// 入力：UV 座標
};

struct VSOutput {
	float4 position : SV_POSITION;	// 出力：変換後座標
	float4 color	: COLOR;		// 出力：頂点色
	float2 uv		: TEXCOORD;		// 出力：UV 座標
};

/* 頂点シェーダー */
VSOutput vs(VSInput input) {
	// 出力フォーマット型の変数宣言
	VSOutput output;

	// 3D座標を4D同時座標に変換
	float4 pos = float4(input.position, 1.f);
	
	pos = mul(pos, world);		// ポリゴンのワールド行列でワールド変換
	pos = mul(pos, view);		// カメラのビュー行列でビュー変換
	pos = mul(pos, projection);	// カメラのプロジェクション行列でプロジェクション変換
	
	output.position = pos;

	// 色情報をそのまま次の段階に渡す
	output.color = input.color;
	output.uv = input.uv;

	return output;
}

/* ピクセルシェーダー */
float4 ps(VSOutput input) : SV_TARGET
{
	return input.color *  g_texture.Sample(g_sampler, input.uv);
}