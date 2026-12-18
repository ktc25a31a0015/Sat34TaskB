#include "Window/Window.h"

#include "DirectX/CommandAllocator.h"
#include "DirectX/CommandList.h"
#include "DirectX/CommandQueue.h"
#include "DirectX/ConstantBuffer.h"
#include "DirectX/DescriptorHeap.h"
#include "DirectX/Device.h"
#include "DirectX/DXGI.h"
#include "DirectX/Fence.h"
#include "DirectX/PipelineStateObject.h"
#include "DirectX/RenderTarget.h"
#include "DirectX/RootSignature.h"
#include "DirectX/Shader.h"
#include "DirectX/SwapChain.h"
#include "Draw/Triangle.h"
#include "Object/Camera.h"
#include "Object/Object.h"

#include <cassert>

class Application final {
public:
	Application() = default;
	~Application() = default;

private:
	Window _windowInsntance{};
	DXGI _dxgiInstance{};
	Device _deviceInstance{};
	CommandQueue _commandQueueInstance{};
	SwapChain _swapChainInstance{};
	DescriptorHeap _descriptorHeapInstance{};
	RenderTarget _renderTargetInstance{};
	CommandAllocator _commandAllocatorInstance[2]{};
	CommandList _commandListInstance{};

	Fence _fenceInstance{};
	UINT64 _frameFenceValue[2]{};
	UINT64 _nextFenceValue = 1;

	RootSignature _rootSignatureInstance{};
	Shader _shaderInstance{};
	PipelineStateObject _pipelineStateObjctInstance{};
	DescriptorHeap _constantBufferDescriptorHeapInstance{};

	Triangle _triangleInstance{};
	Object _triangleObjInstance{};
	ConstantBuffer _triangleConstantBufferInstance{};

	Camera _cameraInstance{};
	ConstantBuffer _cameraConstantBufferInstance{};

public:
	bool initialize(HINSTANCE instance) noexcept {
		if (S_OK != _windowInsntance.create(instance, 1280, 720, "MyApp")) {
			assert(false && "ウィンドウの作成に失敗しました。");

			return false;
		}

		if (!_dxgiInstance.setDisplayAdapter()) {
			assert(false && "DXGIのアダプタ設定に失敗しました。");

			return false;
		}

		if (!_deviceInstance.create(_dxgiInstance)) {
			assert(false && "デバイスの作成に失敗しました。");

			return false;
		}

		if (!_commandQueueInstance.create(_deviceInstance)) {
			assert(false && "コマンドキューの作成に失敗しました。");

			return false;
		}

		if (!_swapChainInstance.create(_dxgiInstance, _windowInsntance, _commandQueueInstance)) {
			assert(false && "スワップチェインの作成に失敗しました。");

			return false;
		}

		if (!_descriptorHeapInstance.create(_deviceInstance, D3D12_DESCRIPTOR_HEAP_TYPE_RTV, _swapChainInstance.getDesc().BufferCount)) {
			assert(false && "ディスクリプタヒープの作成に失敗しました。");

			return false;
		}

		if (!_renderTargetInstance.createBackBuffer(_deviceInstance, _swapChainInstance, _descriptorHeapInstance)) {
			assert(false && "レンダーターゲットの作成に失敗しました。");

			return false;
		}

		if (!_commandAllocatorInstance[0].create(_deviceInstance, D3D12_COMMAND_LIST_TYPE_DIRECT)) {
			assert(false && "コマンドアロケータ０の作成に失敗しました。");

			return false;
		}

		if (!_commandAllocatorInstance[1].create(_deviceInstance, D3D12_COMMAND_LIST_TYPE_DIRECT)) {
			assert(false && "コマンドアロケータ１の作成に失敗しました。");

			return false;
		}

		if (!_commandListInstance.create(_deviceInstance, _commandAllocatorInstance[0])) {
			assert(false && "コマンドリストの作成に失敗しました。");

			return false;
		}

		if (!_fenceInstance.create(_deviceInstance)) {
			assert(false && "フェンスの作成に失敗しました。");

			return false;
		}

		if (!_triangleInstance.create(_deviceInstance)) {
			assert(false && "三角形ポリゴンの作成に失敗しました。");

			return false;
		}

		if (!_rootSignatureInstance.create(_deviceInstance)) {
			assert(false && "ルートシグネチャの作成に失敗しました。");

			return false;
		}

		if (!_shaderInstance.create()) {
			assert(false && "シェーダーの作成に失敗しました。");

			return false;
		}

		if (!_pipelineStateObjctInstance.create(_deviceInstance, _shaderInstance, _rootSignatureInstance)) {
			assert(false && "パイプラインステートオブジェクトの作成に失敗しました。");

			return false;
		}

		// カメラの生成
		_cameraInstance.initialize();

		// 定数バッファ用ディスクリプタヒープの生成
		// 定数バッファ要は CBV_SRV_UAV タイプで２つ分確保
		if (!_constantBufferDescriptorHeapInstance.create(_deviceInstance, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, 2, true)) {
			assert(false && "定数バッファ用ディスクリプタヒープの生成に失敗しました");

			return false;
		}

		// カメラ用コンスタントバッファの生成
		// カメラ用はディスクリプタヒープの先頭に生成
		if (!_cameraConstantBufferInstance.create(_deviceInstance, _constantBufferDescriptorHeapInstance, sizeof(Camera::ConstBufferData), 0)) {
			assert(false && "カメラ用コンスタントバッファの生成に失敗しました");

			return false;
		}

		// 三角形ポリゴン用コンスタントバッファの生成
		// 三角形ポリゴン用はディスクリプタヒープの２番目に生成
		if (!_triangleConstantBufferInstance.create(_deviceInstance, _constantBufferDescriptorHeapInstance, sizeof(Triangle::ConstantBufferData), 1)) {
			assert(false && "三角形ポリゴン用コンスタントバッファの生成に失敗しました");

			return false;
		}

		return true;
	}

	void loop() noexcept {
		while (_windowInsntance.messageLoop()) {
			// カメラの更新
			_cameraInstance.update();

			// 三角形オブジェの更新
			_triangleObjInstance.update();

			const auto backBufferIndex = _swapChainInstance.get()->GetCurrentBackBufferIndex();

			// 以前のフレームの GPU 処理が完了しているか確認して待機
			if (_frameFenceValue[backBufferIndex] != 0) {
				_fenceInstance.wait(_frameFenceValue[backBufferIndex]);
			}

			// リセット
			_commandAllocatorInstance[backBufferIndex].reset();
			_commandListInstance.reset(_commandAllocatorInstance[backBufferIndex]);

			// リソースバリアでレンダーターゲットを Present から RenderTarget へ変更
			auto pToRT = resourceBarrier(_renderTargetInstance.get(backBufferIndex).Get(), D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_RENDER_TARGET);
			_commandListInstance.get()->ResourceBarrier(1, &pToRT);

			// レンダーターゲットの設定
			D3D12_CPU_DESCRIPTOR_HANDLE handles[] = { _renderTargetInstance.getDescriptorHandle(_deviceInstance, _descriptorHeapInstance, backBufferIndex) };
			_commandListInstance.get()->OMSetRenderTargets(1, handles, false, nullptr);

			// レンダーターゲットのクリア
			const float clearColor[] = { 0.2f, 0.2f, 0.2f, 1.f };
			_commandListInstance.get()->ClearRenderTargetView(handles[0], clearColor, 0, nullptr);

			// パイプライン
			_commandListInstance.get()->SetPipelineState(_pipelineStateObjctInstance.get().Get());

			// ルートシグネチャ
			_commandListInstance.get()->SetGraphicsRootSignature(_rootSignatureInstance.get().Get());

			// ビューポート
			const auto [w, h] = _windowInsntance.size();
			D3D12_VIEWPORT viewport{};
			viewport.TopLeftX	= 0.f;
			viewport.TopLeftY	= 0.f;
			viewport.Width		= static_cast<float>(w);
			viewport.Height		= static_cast<float>(h);
			viewport.MinDepth	= 0.f;
			viewport.MaxDepth	= 1.f;
			_commandListInstance.get()->RSSetViewports(1, &viewport);

			// シザー矩形
			D3D12_RECT scissorRect{};
			scissorRect.left	= 0;
			scissorRect.top		= 0;
			scissorRect.right	= w;
			scissorRect.bottom	= h;
			_commandListInstance.get()->RSSetScissorRects(1, &scissorRect);

			// コンスタントバッファ用ディスクリプタヒープの設定
			ID3D12DescriptorHeap* p[] = { _constantBufferDescriptorHeapInstance.get().Get() };
			_commandListInstance.get()->SetDescriptorHeaps(1, p);

			// カメラのコンスタントバッファへデータ転送
			Camera::ConstBufferData cameraData{
				DirectX::XMMatrixTranspose(_cameraInstance.viewMatrix()),
				DirectX::XMMatrixTranspose(_cameraInstance.projection())
			};
			UINT8* pCameraData{};
			_cameraConstantBufferInstance.constantBuffer()->Map(0, nullptr, reinterpret_cast<void**>(&pCameraData));
			memcpy_s(pCameraData, sizeof(cameraData), &cameraData, sizeof(cameraData));
			_cameraConstantBufferInstance.constantBuffer()->Unmap(0, nullptr);
			_commandListInstance.get()->SetGraphicsRootDescriptorTable(0, _cameraConstantBufferInstance.getGpuDescriptorHandle());

			// 三角形ポリゴンのコンスタントバッファへデータ転送
			Triangle::ConstantBufferData triangleData{
				DirectX::XMMatrixTranspose(_triangleObjInstance.world()),
				_triangleObjInstance.color() };
			UINT8* pTriangleData{};
			_triangleConstantBufferInstance.constantBuffer()->Map(0, nullptr, reinterpret_cast<void**>(&pTriangleData));
			memcpy_s(pTriangleData, sizeof(triangleData), &triangleData, sizeof(triangleData));
			_triangleConstantBufferInstance.constantBuffer()->Unmap(0, nullptr);
			_commandListInstance.get()->SetGraphicsRootDescriptorTable(1, _triangleConstantBufferInstance.getGpuDescriptorHandle());

			// ポリゴンの描画
			_triangleInstance.draw(_commandListInstance);

			// リソースバリアでレンダーターゲットを RenderTarget から Present へ変更
			auto rtToP = resourceBarrier(_renderTargetInstance.get(backBufferIndex).Get(), D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PRESENT);
			_commandListInstance.get()->ResourceBarrier(1, &rtToP);

			// コマンドリストをクローズ
			_commandListInstance.get()->Close();

			// コマンドキューにコマンドリストを送信
			ID3D12CommandList* ppCommandLists[] = { _commandListInstance.get().Get() };
			_commandQueueInstance.get()->ExecuteCommandLists(_countof(ppCommandLists), ppCommandLists);

			// プレゼント
			_swapChainInstance.get()->Present(1, 0);

			// フェンスにフェンス値を設定
			_commandQueueInstance.get()->Signal(_fenceInstance.get().Get(), _nextFenceValue);
			_frameFenceValue[backBufferIndex] = _nextFenceValue;
			_nextFenceValue++;
		}
	}

	D3D12_RESOURCE_BARRIER resourceBarrier(ID3D12Resource* resource, D3D12_RESOURCE_STATES from, D3D12_RESOURCE_STATES to) noexcept {
		D3D12_RESOURCE_BARRIER barrier{};
		barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
		barrier.Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
		barrier.Transition.pResource = resource;
		barrier.Transition.StateBefore = from;
		barrier.Transition.StateAfter = to;
		barrier.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;

		return barrier;
	}
};

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
	Application app;

	if (!app.initialize(hInstance)) {
		assert(false && "アプリケーションの初期化に失敗しました。");
	}

	app.loop();

	return 0;
}