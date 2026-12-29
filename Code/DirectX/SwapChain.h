#pragma once

#include <dxgi1_4.h>

#include <wrl/client.h>
using Microsoft::WRL::ComPtr;

class DXGI;
class Window;
class CommandQueue;

class SwapChain final {
public:
	SwapChain() = default;
	~SwapChain() = default;

public:
	const static DXGI_FORMAT format = DXGI_FORMAT_R8G8B8A8_UNORM;

private:
	ComPtr<IDXGISwapChain3> _swapChain{};
	DXGI_SWAP_CHAIN_DESC1 _swapChainDesc{};

public:
	/**
	 * @brief スワップチェインの生成
	 * @param dxgi dxgiクラスのインスタンス
	 * @param window ウィンドウクラスのインスタンス
	 * @param commandQueue コマンドキュークラスのインスタンス
	 * @return 
	 */
	bool create(const DXGI& dxgi, const Window& window, const CommandQueue& commandQueue) noexcept;

	ComPtr<IDXGISwapChain3> get() const noexcept;
	const DXGI_SWAP_CHAIN_DESC1& getDesc() const noexcept;
};