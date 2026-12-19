#include "Input.h"

bool Input::getKey(uint16_t sKey) const noexcept {
	return (_keyState[sKey] & 0x80) != 0;
}

void Input::updateKeyState(void* pState) noexcept {
	memcpy_s(_keyState, sizeof(_keyState), pState, sizeof(_keyState));
}