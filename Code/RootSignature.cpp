
#include "RootSignature.h"

#include <cassert>

bool RootSignature::create(const Device& device) {
    _rootSignature = nullptr;

    // ルートパラメータの設定

    // ディスクリプタレンジにコンスタントバッファの情報を設定
    D3D12_DESCRIPTOR_RANGE r0 = {};
    r0.RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_CBV;         // コンスタントバッファを扱う
    r0.NumDescriptors = 1;                                       // ディスクリプタ（≒ビュー）は一つ
    r0.BaseShaderRegister = 0;                                       // シェーダのレジスタ番号（シェーダコード側の b の番号 ）
    r0.RegisterSpace = 0;                                       // 通常はゼロで
    r0.OffsetInDescriptorsFromTableStart = D3D12_DESCRIPTOR_RANGE_OFFSET_APPEND;    // オフセット指定（基本はこのまま）

    // ルートパラメータの設定
    D3D12_ROOT_PARAMETER rootParameter{};
    rootParameter.ParameterType = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE; // ディスクリプタテーブルで設定
    rootParameter.ShaderVisibility = D3D12_SHADER_VISIBILITY_VERTEX;             // 頂点シェーダで利用する
    rootParameter.DescriptorTable.NumDescriptorRanges = 1;                                          // D3D12_DESCRIPTOR_RANGE の定義数
    rootParameter.DescriptorTable.pDescriptorRanges = &r0;                                        // ディスクリプタレンジ設定変数のアドレス

    // ルートシグネチャの設定
    D3D12_ROOT_SIGNATURE_DESC rootSignatureDesc{};
    rootSignatureDesc.NumParameters = 1;                                                            // ルートパラメータ数
    rootSignatureDesc.pParameters = &rootParameter;                                               // ルートパラメータ設定変数のアドレス
    rootSignatureDesc.Flags = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT; // 基本はこれを指定

    rootSignatureDesc.Flags = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT;

    ID3DBlob* signature = nullptr;
    ID3DBlob* error = nullptr;

    HRESULT hr = D3D12SerializeRootSignature(
        &rootSignatureDesc,
        D3D_ROOT_SIGNATURE_VERSION_1,
        &signature,
        &error
    );

    if (FAILED(hr)) {
        if (error) {
            assert(false && (const char*)error->GetBufferPointer());

            error->Release();
        }

        assert(false && "ルートシグネチャのシリアライズに失敗");
        return false;
    }

    if (error) {
        error->Release();
    }

    hr = device.get()->CreateRootSignature(
        0,
        signature->GetBufferPointer(),
        signature->GetBufferSize(),
        IID_PPV_ARGS(&_rootSignature)
    );

    signature->Release();

    if (FAILED(hr)) {
        assert(false && "ルートシグネチャの作成に失敗");
        return false;
    }

    return true;
}