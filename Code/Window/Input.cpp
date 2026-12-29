#include "Input.h"

#include "../EventDispatcher.h"

#include <imgui.h>

bool Input::getKey(uint16_t sKey) const noexcept {
	return (_keyState[sKey] & 0x80) != 0;
}

void Input::updateKeyState(void* pState) noexcept {
	memcpy_s(_keyState, sizeof(_keyState), pState, sizeof(_keyState));
}

void Input::setMouseLeft(bool isDown) {
	_isMouseLeftDown = isDown;
	EventDispatcher::instance().publish(isDown
		? EventDispatcher::EEventType::MouseLeftDown
		: EventDispatcher::EEventType::MouseLeftUp);
}

void Input::setMouseRight(bool isDown) {
	_isMouseRightDown = isDown;
	EventDispatcher::instance().publish(isDown
		? EventDispatcher::EEventType::MouseRightDown
		: EventDispatcher::EEventType::MouseRightUp);
}

void Input::updateMouseState(UINT message) {
	// ImGui がマウスを使ってるときはスルー
	if (ImGui::GetIO().WantCaptureMouse) return;

	auto& event = EventDispatcher::instance();

	switch (message) {
	case WM_LBUTTONDOWN:
		setMouseLeft(true);

		return;

	case WM_RBUTTONDOWN:
		setMouseRight(true);

		return;

	case WM_LBUTTONUP:
		setMouseLeft(false);

		return;

	case WM_RBUTTONUP:
		setMouseRight(false);

		return;

	default:
		return;
	}
}