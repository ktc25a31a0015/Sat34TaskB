#include "ImGuiClass.h"

#include "DirectX/CommandList.h"
#include "DirectX/CommandQueue.h"
#include "DirectX/DescriptorHeap.h"
#include "DirectX/Device.h"
#include "DirectX/SwapChain.h"

#include "Draw/Texture/TextureManager.h"

#include "Object/GameObjectManager.h"

#include <backends/imgui_impl_dx12.h>
#include <backends/imgui_impl_win32.h>
#include <cassert>
#include <format>
#include <imgui.h>
#include <numbers>
#include <string>
#include <windows.h>

namespace {
	std::string WStringToString(std::wstring oWString) {
		// wstring -> SJIS
		int iBufferSize = WideCharToMultiByte(CP_OEMCP, 0, oWString.c_str(), -1, (char*)NULL, 0, NULL, NULL);

		// バッファの取得
		CHAR* cpMultiByte = new CHAR[iBufferSize];

		// wstring -> SJIS
		WideCharToMultiByte(CP_OEMCP, 0, oWString.c_str(), -1, cpMultiByte, iBufferSize, NULL, NULL);

		// string の生成
		std::string oRet(cpMultiByte, cpMultiByte + iBufferSize - 1);

		// バッファの破棄
		delete[] cpMultiByte;

		return oRet;
	}

	bool ImGuiComboWString(const char* label, int& currId, std::span<const std::wstring_view> items) {
		bool changed = false;
		std::string prev = (currId >= 0 && currId < static_cast<int>(items.size()))
			? WStringToString(std::wstring(items[currId]))
			: "";

		if (ImGui::BeginCombo(label, prev.c_str())) {
			for (int i = 0; i < static_cast<int>(items.size()); ++i) {
				ImGui::PushID(i); // アイテムの名前を ID にしない
				const bool isSelected = (currId == i);
				std::string item = WStringToString(std::wstring(items[i]));

				if (ImGui::Selectable(item.c_str(), isSelected)) {
					currId = i;
					changed = true;
				}

				if (isSelected) {
					ImGui::SetItemDefaultFocus();
				}
				ImGui::PopID();
			}
			ImGui::EndCombo();
		}

		return changed;
	}
}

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
	auto& texMgr = TextureManager::instance();

	static std::optional<GameObjectId> currObjId{};
	static int currTexId{};
	const std::vector<GameObject*> objects = gameObjMgr.getAllObjs();

	/* Hierarchy */
	ImGui::SetNextWindowSize({ 360.f, 640.f });
	ImGui::Begin("Hierarchy", (bool*)false, ImGuiWindowFlags_NoResize);
	{
		if (ImGui::Button("Remove")) { // 選択オブジェの削除
			if (currObjId.has_value()) {
				GameObject* obj = gameObjMgr.findObjById(currObjId.value());
				if (obj) {
					obj->requestDestroy();
				}

				currObjId = std::nullopt;
			}
		}
		ImGui::SameLine();
		if (ImGui::Button("Add")) { // オブジェの新規作成
			gameObjMgr.addObj(PolygonBase::ShapeType::Quad, { 0.f, 0.f, 0.f }, { 1.f, 1.f, 1.f, 1.f }, {});
			// オブジェを新規作成したとき、ヒエラルキー上の選択対象を新しいものに変更する
			currObjId = gameObjMgr.generatedCount() - 1;
		}

		ImGui::BeginChild(ImGui::GetID((void*)0), { 343.f, 580.f }, ImGuiWindowFlags_NoTitleBar);
		if (objects.size() > 0) {
			for (GameObject* obj : objects) {
				if (!obj) continue;

				GameObjectId id = obj->getUniqueId();

				if (!ImGui::Selectable(std::format("{} [{}]", obj->getClassName(), id).c_str(), id == currObjId)) continue;

				currObjId = id;
				currTexId = texMgr.findAt(obj->getTexture());
			}
		}
		ImGui::EndChild();
	}
	ImGui::End();

	/* Inspector */
	ImGui::SetNextWindowSize({ 360.f, 640.f });
	ImGui::Begin("Inspector", (bool*)false, ImGuiWindowFlags_NoResize);
	if (currObjId.has_value()) {
		GameObject* obj = gameObjMgr.findObjById(currObjId.value());

		if (obj) {
			ImGui::SetWindowFontScale(1.5f);
			ImGui::Text(std::format("{} [{}]", obj->getClassName(), currObjId.value()).c_str());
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

			// テクスチャ
			if (ImGuiComboWString("Texture ## Inspector", currTexId, texMgr.texturePaths)) {
				obj->setTexture(std::wstring(texMgr.texturePaths[currTexId]));
			}
		}
		else {
			currObjId = std::nullopt;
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