#include "Window.h"

#include "Input.h"
#include "../ImGuiClass.h"

#include <backends/imgui_impl_dx12.h>
#include <backends/imgui_impl_win32.h>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

namespace {
	/**
	 * @brief ウィンドウプロシージャ
	 * @param hwnd		ウィンドウハンドル
	 * @param msg		メッセージ
	 * @param wParam	メッセージパラメータ
	 * @param lParam	メッセージパラメータ
	 * @return 処理結果
	 */
	LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
		if (ImGui_ImplWin32_WndProcHandler(hwnd, msg, wParam, lParam)) return true;

		switch (msg) {
		case WM_DESTROY: // ウィンドウが閉じられたとき
			ImGuiClass::shutdown();

			PostQuitMessage(0);

			return 0;

		case WM_LBUTTONDOWN:
		case WM_RBUTTONDOWN:
		case WM_LBUTTONUP:
		case WM_RBUTTONUP:
			Input::instance().updateMouseState(msg);

			return 0;
		}

		return DefWindowProc(hwnd, msg, wParam, lParam);
	}
}

HRESULT Window::create(HINSTANCE instance, int width, int height, std::string_view name) noexcept {
	// ウィンドウの定義
	WNDCLASS wc{};
	wc.lpfnWndProc	 = WindowProc;
	wc.hInstance	 = instance;
	wc.lpszClassName = name.data();
	wc.hCursor		 = LoadCursor(nullptr, IDC_ARROW);
	wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);

	RegisterClass(&wc);

	_handle = CreateWindow(wc.lpszClassName, wc.lpszClassName,
		WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, width, height,
		nullptr, nullptr, instance, nullptr);

	if (!_handle) return E_FAIL;

	ShowWindow(_handle, SW_SHOW);
	UpdateWindow(_handle);

	_width = width;
	_height = height;

	return S_OK;
}

bool Window::messageLoop() const noexcept {
	MSG msg{};
	while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
		if (msg.message == WM_QUIT) return false;

		// メッセージ処理
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	// キー情報の取得
	static byte keyState[256]{};
	if (GetKeyboardState(keyState)) {
		Input::instance().updateKeyState(keyState);
	}

	return true;
}