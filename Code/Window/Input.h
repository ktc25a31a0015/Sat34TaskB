#pragma once

#include "../Singleton.h"

#include <cstdint>
#include <Windows.h>

class Input final : public Singleton<Input> {
	friend class Singleton<Input>;

private:
	Input() = default;
	~Input() = default;

private:
	byte _keyState[256]; // ハードから設定されたキー情報配列

	bool _isMouseLeftDown = false;
	bool _isMouseRightDown = false;

public:
	/**
	 * @brief キー情報の取得
	 * @param sKey : キーの識別子
	 * @return 入力中か
	 */
	bool getKey(uint16_t sKey) const noexcept;

	void updateKeyState(void* pState) noexcept;

	void updateMouseState(UINT message);

private:
	void setMouseLeft(bool isDown);
	void setMouseRight(bool isDown);
};