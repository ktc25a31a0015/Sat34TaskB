#pragma once

#include <d3d12.h>

class CommandQueue;

class ImGuiClass final {
public:
	ImGuiClass() = default;
	~ImGuiClass() = default;

public:
	void initialize(HWND hwnd, CommandQueue commandQueue, UINT frameBuffer, UINT slotIndex);
	void update(ID3D12GraphicsCommandList* commandList);

	static void shutdown();
};