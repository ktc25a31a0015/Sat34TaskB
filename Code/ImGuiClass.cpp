#include "ImGuiClass.h"

#include "DirectX/CommandList.h"
#include "DirectX/CommandQueue.h"
#include "DirectX/DescriptorHeap.h"
#include "DirectX/Device.h"
#include "DirectX/SwapChain.h"

#include "Object/GameObjectManager.h"

#include <backends/imgui_impl_dx12.h>
#include <backends/imgui_impl_win32.h>
#include <cassert>
#include <format>
#include <imgui.h>
#include <numbers>
#include <string>

bool ImGuiClass::initialize(HWND hwnd, CommandQueue commandQueue, UINT frameBuffer, UINT slotIndex) {
	// Setup Dear ImGui context
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO(); (void)io;
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;	// Enable Keyboard Controls
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;	// Enable Gamepad Controls

	// Setup Dear ImGui style
	ImGui::StyleColorsDark();

	// Setup Platform / Renderer backends
	if (!ImGui_ImplWin32_Init(hwnd)) {
		assert(false && "ImGui_ImplWin32_Init() Failed.");

		return false;
	}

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
	if (!ImGui_ImplDX12_Init(&data)) {
		assert(false && "ImGui_ImplDX12_Init() Failed.");

		return false;
	}

	return true;
}

void ImGuiClass::update(ID3D12GraphicsCommandList* commandList) {
	// Start the Dear ImGui frame
	ImGui_ImplDX12_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();

	/* Debug Infomation */
	ImGui::SetNextWindowSize({ 180.f, 80.f });
	ImGui::Begin("Debug Info");
	{
		const float framerate = ImGui::GetIO().Framerate;

		// ImGui が内部で計算した平均 FPS を表示する
		ImGui::Text("FPS : %.1f", framerate);
		ImGui::Text("Frame Time : %.3f ms", 1000.0f / framerate);
	}
	ImGui::End();

	auto& gameObjMgr = GameObjectManager::instance();

	static std::optional<GameObjectId> currId{};
	const std::vector<GameObject*> objects = gameObjMgr.getAllObjs();

	/* Hierarchy */
	ImGui::SetNextWindowSize({ 360.f, 640.f });
	ImGui::Begin("Hierarchy", (bool*)false, ImGuiWindowFlags_NoResize);
	{
		ImGui::BeginChild(ImGui::GetID((void*)0), { 340.f, 600.f }, ImGuiWindowFlags_NoTitleBar);
		if (objects.size() > 0) {
			for (GameObject* obj : objects) {
				if (!obj) continue;

				GameObjectId id = obj->getUniqueId();

				if (!ImGui::Selectable(std::format("{} [{}]", obj->getClassName(), id).c_str(), id == currId)) continue;

				currId = id;
			}
		}
		ImGui::EndChild();
	}
	ImGui::End();

	/* Inspector */
	ImGui::SetNextWindowSize({ 360.f, 640.f });
	ImGui::Begin("Inspector", (bool*)false, ImGuiWindowFlags_NoResize);
	if (currId.has_value()) {
		GameObject* obj = gameObjMgr.findObjById(currId.value());

		if (obj) {
			ImGui::SetWindowFontScale(1.5f);
			ImGui::Text(std::format("{} [{}]", obj->getClassName(), currId.value()).c_str());
			ImGui::SetWindowFontScale(1.f);

			DirectX::XMFLOAT3 pos   = obj->getPosition();
			DirectX::XMFLOAT3 euler = obj->getEuler();
			DirectX::XMFLOAT3 scale = obj->getScale();
			DirectX::XMFLOAT4 color = obj->getColor();

			float posArray[] = { pos.x, pos.y, pos.z };
			float rotArray[] = { euler.x, euler.y, euler.z };
			// 弧度法から度数法に変換
			for (int i = 0; i < 3; ++i) {
				rotArray[i] *= 180.f / std::numbers::pi_v<float>;
			}

			float scaleArray[] = { scale.x, scale.y, scale.z };
			float colorArray[] = { color.x, color.y, color.z, color.w };

			ImGui::SeparatorText("Transform");

			// 位置
			if (ImGui::DragFloat3("Position ## Inspector", posArray, 0.01f)) {
				obj->setPosition({ posArray[0], posArray[1], posArray[2] });
			}

			// 角度
			if (ImGui::DragFloat3("Rotation ## Inspector", rotArray, 0.01f)) {
				// 度数法から弧度法に変換
				for (int i = 0; i < 3; ++i) {
					rotArray[i] *= std::numbers::pi_v<float> / 180.f;
				}

				obj->setEuler({ rotArray[0], rotArray[1], rotArray[2] });
			}

			// 大きさ
			if (ImGui::DragFloat3("Scale ## Inspector", scaleArray, 0.01f)) {
				obj->setScale({ scaleArray[0], scaleArray[1], scaleArray[2] });
			}

			ImGui::SeparatorText("Draw");

			// 色
			if (ImGui::ColorEdit4("Color ## Inspector", colorArray)) {
				obj->setColor({ colorArray[0], colorArray[1], colorArray[2], colorArray[3] });
			}
		}
	}
	ImGui::End();

	// 描画
	ImGui::Render();
	ImGui_ImplDX12_RenderDrawData(ImGui::GetDrawData(), commandList);
}

void ImGuiClass::shutdown() {
	// Cleanup
	ImGui_ImplDX12_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();
}