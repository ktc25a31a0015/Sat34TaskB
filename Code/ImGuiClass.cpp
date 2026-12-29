#include "ImGuiClass.h"

#include "DirectX/CommandList.h"
#include "DirectX/CommandQueue.h"
#include "DirectX/DescriptorHeap.h"
#include "DirectX/Device.h"
#include "DirectX/SwapChain.h"

#include <backends/imgui_impl_dx12.h>
#include <backends/imgui_impl_win32.h>
#include <imgui.h>

void ImGuiClass::initialize(HWND hwnd, CommandQueue commandQueue, UINT frameBuffer, UINT slotIndex) {
	// Setup Dear ImGui context
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO(); (void)io;
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;	// Enable Keyboard Controls
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;	// Enable Gamepad Controls

	// Setup Dear ImGui style
	ImGui::StyleColorsDark();

	// Setup Platform / Renderer backends
	ImGui_ImplWin32_Init(hwnd);

	auto* const device		= Device::instance().get().Get();
	auto* const shaderHeap	= DescriptorHeap::instance().shaderHeap().Get();

	UINT add = device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV) * slotIndex;

	auto cpuHandle = shaderHeap->GetCPUDescriptorHandleForHeapStart();
	cpuHandle.ptr += add;

	auto gpuHandle = shaderHeap->GetGPUDescriptorHandleForHeapStart();
	gpuHandle.ptr += add;

	ImGui_ImplDX12_InitInfo data{};
	data.Device = device;
	data.CommandQueue = commandQueue.get().Get();
	data.NumFramesInFlight = frameBuffer;
	data.RTVFormat = SwapChain::format;
	data.DSVFormat = DXGI_FORMAT_UNKNOWN;
	data.SrvDescriptorHeap = shaderHeap;
	data.LegacySingleSrvCpuDescriptor = cpuHandle;
	data.LegacySingleSrvGpuDescriptor = gpuHandle;
	ImGui_ImplDX12_Init(&data);
}

void ImGuiClass::update(ID3D12GraphicsCommandList* commandList) {
	// Start the Dear ImGui frame
	ImGui_ImplDX12_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();

	// îCà”ÇÃ ImGui ä÷êîÇÃåƒÇ—èoÇµ
	ImGui::Begin("Hello, World!");
	ImGui::End();

	ImGui::Render();

	ImGui_ImplDX12_RenderDrawData(ImGui::GetDrawData(), commandList);
}

void ImGuiClass::shutdown() {
	// Cleanup
	ImGui_ImplDX12_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();
}