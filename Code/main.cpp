#include "Window/Window.h"

#include "ImGuiClass.h"

#include "DirectX/CommandAllocator.h"
#include "DirectX/CommandList.h"
#include "DirectX/CommandQueue.h"
#include "DirectX/ConstantBuffer.h"
#include "DirectX/DepthBuffer.h"
#include "DirectX/DescriptorHeap.h"
#include "DirectX/Device.h"
#include "DirectX/DXGI.h"
#include "DirectX/Fence.h"
#include "DirectX/PipelineStateObject.h"
#include "DirectX/RenderTarget.h"
#include "DirectX/RootSignature.h"
#include "DirectX/Shader.h"
#include "DirectX/SwapChain.h"

#include "Draw/Texture/Texture.h"
#include "Draw/Texture/TextureManager.h"

#include "Object/Camera.h"
#include "Object/CollisionManager.h"
#include "Object/Components/CollisionComponent.h"
#include "Object/Components/InputMoveComponent.h"
#include "Object/Components/ShotComponent.h"
#include "Object/GameObjectManager.h"
#include "Object/GameObjects/Bullet.h"
#include "Object/GameObjects/GameObject.h"

#include <cassert>

#pragma comment(lib, "d3d12.lib")   // DirectX12 の本体処理を利用する為に必要なライブラリ
#pragma comment(lib, "dxgi.lib")    // 画面への表示や管理を行う機能を利用する為のライブラリ
#pragma comment(lib, "dxguid.lib")  // DirectX12 オブジェクトを利用する為に必要なライブラリ
#pragma comment(lib, "d3dcompiler.lib")

class Application final {
public:
	Application() = default;
	~Application() = default;

private:
	Window			 _windowInsntance{};
	DXGI			 _dxgiInstance{};
	CommandQueue	 _commandQueueInstance{};
	SwapChain		 _swapChainInstance{};
	RenderTarget	 _renderTargetInstance{};
	CommandAllocator _commandAllocatorInstance[2]{};

	Fence  _fenceInstance{};
	UINT64 _frameFenceValue[2]{};
	UINT64 _nextFenceValue = 1;

	RootSignature		_rootSignatureInstance{};
	Shader				_shaderInstance{};
	PipelineStateObject _pipelineStateObjctInstance{};

	DepthBuffer _depthBufferInstance{};

	Camera _cameraInstance{};
	ConstantBuffer _cameraConstantBufferInstance{};

	CollisionManager _collisionMgrInstance{};

	ImGuiClass _imGuiInstance{};

public:
	bool initialize(HINSTANCE instance) noexcept {
		if (S_OK != _windowInsntance.create(instance, 1920, 1080, "MyApp")) {
			assert(false && "ウィンドウの作成に失敗しました。");

			return false;
		}

		if (!_dxgiInstance.setDisplayAdapter()) {
			assert(false && "DXGIのアダプタ設定に失敗しました。");

			return false;
		}

		if (!Device::instance().create(_dxgiInstance)) {
			assert(false && "デバイスの作成に失敗しました。");

			return false;
		}

		if (!_commandQueueInstance.create()) {
			assert(false && "コマンドキューの作成に失敗しました。");

			return false;
		}

		if (!_swapChainInstance.create(_dxgiInstance, _windowInsntance, _commandQueueInstance)) {
			assert(false && "スワップチェインの作成に失敗しました。");

			return false;
		}

		// 使用する全てのディスクリプタヒープの集約
		if (!DescriptorHeap::instance().create(_swapChainInstance.getDesc().BufferCount, 1, 32)) {
			assert(false && "ディスクリプタヒープの作成に失敗しました。");

			return false;
		}

		if (!_renderTargetInstance.createBackBuffer(_swapChainInstance)) {
			assert(false && "レンダーターゲットの作成に失敗しました。");

			return false;
		}

		if (!_commandAllocatorInstance[0].create(D3D12_COMMAND_LIST_TYPE_DIRECT)) {
			assert(false && "コマンドアロケータ０の作成に失敗しました。");

			return false;
		}

		if (!_commandAllocatorInstance[1].create(D3D12_COMMAND_LIST_TYPE_DIRECT)) {
			assert(false && "コマンドアロケータ１の作成に失敗しました。");

			return false;
		}

		auto& commandList = CommandList::instance();
		if (!commandList.create(_commandAllocatorInstance[0])) {
			assert(false && "コマンドリストの作成に失敗しました。");

			return false;
		}

		if (!_fenceInstance.create()) {
			assert(false && "フェンスの作成に失敗しました。");

			return false;
		}
		

		if (!_rootSignatureInstance.create()) {
			assert(false && "ルートシグネチャの作成に失敗しました。");

			return false;
		}

		if (!_shaderInstance.create()) {
			assert(false && "シェーダーの作成に失敗しました。");

			return false;
		}

		if (!_pipelineStateObjctInstance.create(_shaderInstance, _rootSignatureInstance)) {
			assert(false && "パイプラインステートオブジェクトの作成に失敗しました。");

			return false;
		}

		// ImGui の作成
		// ImGuiをヒープの先頭とする
		if (!_imGuiInstance.initialize(_windowInsntance.handle(), _commandQueueInstance, 2, 0)) {
			assert(false && "ImGui の初期化に失敗しました");

			return false;
		}

		// カメラの生成
		_cameraInstance.initialize(_windowInsntance);

		// デプスバッファの作成
		if (!_depthBufferInstance.create(_windowInsntance)) {
			assert(false && "デプスバッファの作成に失敗しました。");

			return false;
		}

		// カメラ用コンスタントバッファの生成
		if (!_cameraConstantBufferInstance.create(sizeof(Camera::ConstBufferData), 1)) {
			assert(false && "カメラ用コンスタントバッファの生成に失敗しました");

			return false;
		}

		auto& texMgr = TextureManager::instance();

		// テクスチャの読み込み用にコマンドリストをリセット
		_commandAllocatorInstance[0].reset();
		commandList.reset(_commandAllocatorInstance[0]);

		// 全てのテクスチャの生成
		if (!texMgr.createAll(2, { L"default.png", L"texture.png", L"second.png"})) {
			assert(false && "いずれかのテクスチャの読み込みに失敗しました");

			return false;
		}

		// コマンドリストを閉鎖
		auto hr = commandList.get()->Close();
		if (FAILED(hr)) {
			assert(false && "コマンドリストのクローズに失敗しました。");

			return false;
		}
		
		// GPU へコマンドリストを送信
		ID3D12CommandList* commandLists[] = { commandList.get().Get() };
		_commandQueueInstance.get()->ExecuteCommandLists(_countof(commandLists), commandLists);

		// テクスチャのアップロード完了を待つ
		const UINT64 uploadFenceValue = _nextFenceValue++;

		hr = _commandQueueInstance.get()->Signal(_fenceInstance.get().Get(), uploadFenceValue);
		if (FAILED(hr)) {
			assert(false && "フェンスのシグナルに失敗しました。");

			return false;
		}

		_fenceInstance.wait(uploadFenceValue);

		/* ゲームオブジェクトの作成 */
		// ゲームオブジェの管理クラスのインスタンスを取得
		auto& gameObjMgr = GameObjectManager::instance();

		// ゲームオブジェの管理クラスを初期化
		if (!gameObjMgr.initialize(2 + texMgr.getTexCount())) {
			assert(false && "GameObjectManager の初期化に失敗しました");

			return false;
		}

		// １つめのゲームオブジェクトの作成
		gameObjMgr.addObj(PolygonShapeType::Triangle, { 1.0f, 0.f, -0.2f }, { 1, 1, 1, 0.5f }, { new CollisionComponent() }, L"second.png");

		// ２つめのゲームオブジェクトの作成
		gameObjMgr.addObj(PolygonShapeType::Quad, { -0.2f, 0.f, 0.8f }, { 1, 1, 1, 1 }, {}, L"texture.png");

		// ３つめのゲームオブジェクトの作成
		gameObjMgr.addObj(PolygonShapeType::Quad, { -0.5f, 0.f, 0.3f }, { 1, 1, 1, 1 }, { new InputMoveComponent(), new ShotComponent(), new CollisionComponent() });

		return true;
	}

	void loop() noexcept {
		auto* const commandList = CommandList::instance().get().Get();
		auto& gameObjMgr = GameObjectManager::instance();

		while (_windowInsntance.messageLoop()) {
			// オブジェの更新
			gameObjMgr.update();

			// 当たり判定のチェック
			_collisionMgrInstance.checkAll();

			const auto backBufferIndex = _swapChainInstance.get()->GetCurrentBackBufferIndex();

			// 以前のフレームの GPU 処理が完了しているか確認して待機
			if (_frameFenceValue[backBufferIndex] != 0) {
				_fenceInstance.wait(_frameFenceValue[backBufferIndex]);
			}

			// リセット
			_commandAllocatorInstance[backBufferIndex].reset();
			CommandList::instance().reset(_commandAllocatorInstance[backBufferIndex]);

			// リソースバリアでレンダーターゲットを Present から RenderTarget へ変更
			auto pToRT = resourceBarrier(_renderTargetInstance.get(backBufferIndex).Get(), D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_RENDER_TARGET);
			commandList->ResourceBarrier(1, &pToRT);

			// レンダーターゲットの設定
			D3D12_CPU_DESCRIPTOR_HANDLE handles[] = { _renderTargetInstance.getDescriptorHandle(backBufferIndex) };
			// デプスバッファのハンドルも設定
			D3D12_CPU_DESCRIPTOR_HANDLE depthHandle = _depthBufferInstance.getCpuDescriptorHandle();
			commandList->OMSetRenderTargets(1, handles, false, &depthHandle);

			// レンダーターゲットのクリア
			const float clearColor[] = { 0.2f, 0.2f, 0.2f, 1.f };
			commandList->ClearRenderTargetView(handles[0], clearColor, 0, nullptr);
			// デプスバッファのクリア
			commandList->ClearDepthStencilView(depthHandle, D3D12_CLEAR_FLAG_DEPTH, 1.f, 0, 0, nullptr);

			// ルートシグネチャ
			commandList->SetGraphicsRootSignature(_rootSignatureInstance.get().Get());

			// ビューポート
			const auto [w, h] = _windowInsntance.size();
			D3D12_VIEWPORT viewport{};
			viewport.TopLeftX	= 0.f;
			viewport.TopLeftY	= 0.f;
			viewport.Width		= static_cast<float>(w);
			viewport.Height		= static_cast<float>(h);
			viewport.MinDepth	= 0.f;
			viewport.MaxDepth	= 1.f;
			commandList->RSSetViewports(1, &viewport);

			// シザー矩形
			D3D12_RECT scissorRect{};
			scissorRect.left	= 0;
			scissorRect.top		= 0;
			scissorRect.right	= w;
			scissorRect.bottom	= h;
			commandList->RSSetScissorRects(1, &scissorRect);

			// コンスタントバッファ用ディスクリプタヒープの設定
			ID3D12DescriptorHeap* p[] = { DescriptorHeap::instance().shaderHeap().Get() };
			commandList->SetDescriptorHeaps(1, p);

			// カメラのコンスタントバッファへデータ転送
			Camera::ConstBufferData cameraData{
				DirectX::XMMatrixTranspose(_cameraInstance.viewMatrix()),
				DirectX::XMMatrixTranspose(_cameraInstance.projection())
			};
			UINT8* pCameraData{};
			_cameraConstantBufferInstance.constantBuffer()->Map(0, nullptr, reinterpret_cast<void**>(&pCameraData));
			memcpy_s(pCameraData, sizeof(cameraData), &cameraData, sizeof(cameraData));
			_cameraConstantBufferInstance.constantBuffer()->Unmap(0, nullptr);
			commandList->SetGraphicsRootDescriptorTable(0, _cameraConstantBufferInstance.getGpuDescriptorHandle());

			// パイプランステートの設定
			commandList->SetPipelineState(_pipelineStateObjctInstance.get().Get());

			// すべてのゲームオブジェの描画
			gameObjMgr.drawAll();

			// ImGui の更新
			_imGuiInstance.update(commandList);
			
			// リソースバリアでレンダーターゲットを RenderTarget から Present へ変更
			auto rtToP = resourceBarrier(_renderTargetInstance.get(backBufferIndex).Get(), D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PRESENT);
			commandList->ResourceBarrier(1, &rtToP);

			// コマンドリストをクローズ
			commandList->Close();

			// コマンドキューにコマンドリストを送信
			ID3D12CommandList* ppCommandLists[] = { commandList };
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