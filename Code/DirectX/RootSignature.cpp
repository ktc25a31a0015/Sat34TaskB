#include "RootSignature.h"

#include "Device.h"

#include <cassert>

bool RootSignature::create() {
    // 描画に必要なリソースをシェーダに伝える

    // コンスタントバッファ( スロット b0 )
    // 今回の場合はカメラのビュー行列や射影行列が入る想定
    D3D12_DESCRIPTOR_RANGE r0{};
    r0.RangeType                         = D3D12_DESCRIPTOR_RANGE_TYPE_CBV;
    r0.NumDescriptors                    = 1;
    r0.BaseShaderRegister                = 0;
    r0.RegisterSpace                     = 0;
    r0.OffsetInDescriptorsFromTableStart = D3D12_DESCRIPTOR_RANGE_OFFSET_APPEND;

    // コンスタントバッファ( スロット b1 )
    // 今回の場合はポリゴンのワールド行列や色が入る想定
    D3D12_DESCRIPTOR_RANGE r1{};
    r1.RangeType                         = D3D12_DESCRIPTOR_RANGE_TYPE_CBV;
    r1.NumDescriptors                    = 1;
    r1.BaseShaderRegister                = 1;  // スロット番号が 1 に変更
    r1.RegisterSpace                     = 0;
    r1.OffsetInDescriptorsFromTableStart = D3D12_DESCRIPTOR_RANGE_OFFSET_APPEND;

    // ディスクリプタテーブルの設定（スロット t0 ）
    D3D12_DESCRIPTOR_RANGE r2{};
    r2.RangeType                         = D3D12_DESCRIPTOR_RANGE_TYPE_SRV;
    r2.NumDescriptors                    = 1;
    r2.BaseShaderRegister                = 0;
    r2.RegisterSpace                     = 0;
    r2.OffsetInDescriptorsFromTableStart = D3D12_DESCRIPTOR_RANGE_OFFSET_APPEND;

    // ルートパラメータの設定
    constexpr auto paramNum = 3;
    D3D12_ROOT_PARAMETER rootParams[paramNum]{};
    rootParams[0].ParameterType                         = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE;
    rootParams[0].ShaderVisibility                      = D3D12_SHADER_VISIBILITY_VERTEX;   // 頂点シェーダーのみで利用する
    rootParams[0].DescriptorTable.NumDescriptorRanges   = 1;
    rootParams[0].DescriptorTable.pDescriptorRanges     = &r0;

    rootParams[1].ParameterType                         = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE;
    rootParams[1].ShaderVisibility                      = D3D12_SHADER_VISIBILITY_ALL;      // 全てのシェーダーで利用する
    rootParams[1].DescriptorTable.NumDescriptorRanges   = 1;
    rootParams[1].DescriptorTable.pDescriptorRanges     = &r1;

    rootParams[2].ParameterType                         = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE;
    rootParams[2].ShaderVisibility                      = D3D12_SHADER_VISIBILITY_PIXEL;    // ピクセルシェーダーのみで利用する
    rootParams[2].DescriptorTable.NumDescriptorRanges   = 1;
    rootParams[2].DescriptorTable.pDescriptorRanges     = &r2;

    // サンプラーの設定
    D3D12_STATIC_SAMPLER_DESC sampler{};
    sampler.Filter           = D3D12_FILTER_MIN_MAG_MIP_LINEAR; // 線形補間
    sampler.AddressU         = D3D12_TEXTURE_ADDRESS_MODE_CLAMP;
    sampler.AddressV         = D3D12_TEXTURE_ADDRESS_MODE_CLAMP;
    sampler.AddressW         = D3D12_TEXTURE_ADDRESS_MODE_CLAMP;
    sampler.ShaderRegister   = 0;
    sampler.ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL;

    // ルートシグネチャの設定
    D3D12_ROOT_SIGNATURE_DESC rootSigDesc{};
    rootSigDesc.NumParameters       = paramNum;
    rootSigDesc.pParameters         = rootParams;
    rootSigDesc.NumStaticSamplers   = 1;
    rootSigDesc.pStaticSamplers     = &sampler;
    rootSigDesc.Flags               = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT;

    // ルートシグネチャのシリアライズ
    ComPtr<ID3DBlob> signature{};
    ComPtr<ID3DBlob> error{};
    auto res = D3D12SerializeRootSignature(
        &rootSigDesc,
        D3D_ROOT_SIGNATURE_VERSION_1,
        &signature,
        &error);

    bool success = SUCCEEDED(res);
    if (!success) {
        char* p = static_cast<char*>(error->GetBufferPointer());
        assert(false && "ルートシグネチャのシリアライズに失敗");
    }
    else {
        // ルートシグネチャの生成
        res = Device::instance().get()->CreateRootSignature(
            0,
            signature->GetBufferPointer(),
            signature->GetBufferSize(),
            IID_PPV_ARGS(&_rootSignature));

        success &= SUCCEEDED(res);
        if (!success) {
            assert(false && "ルートシグネチャの生成に失敗");
        }
    }

    return success;
}

ComPtr<ID3D12RootSignature> RootSignature::get() const noexcept {
    if (!_rootSignature) {
        assert(false && "ルートシグネチャが未生成です");

        return nullptr;
    }

    return _rootSignature;
}