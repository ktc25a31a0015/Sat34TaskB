
#include "RootSignature.h"

#include <cassert>

bool RootSignature::create(const Device& device) {
    _rootSignature = nullptr;

    D3D12_ROOT_SIGNATURE_DESC rootSignatureDesc{};

    rootSignatureDesc.NumParameters = 0;
    rootSignatureDesc.pParameters = nullptr;
    rootSignatureDesc.NumStaticSamplers = 0;
    rootSignatureDesc.pStaticSamplers = nullptr;

    rootSignatureDesc.Flags =
        D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT;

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
            OutputDebugStringA(
                (const char*)error->GetBufferPointer()
            );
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