#pragma once

#include "Object/GameObjects/GameObject.h"

#include <d3d12.h>
#include <optional>

class CommandQueue;

class ImGuiClass final {
public:
	ImGuiClass() = default;
	~ImGuiClass() = default;

public:
	bool initialize(HWND hwnd, CommandQueue commandQueue, UINT frameBuffer, UINT slotIndex);
	void update(ID3D12GraphicsCommandList* commandList);

	static void shutdown();
};