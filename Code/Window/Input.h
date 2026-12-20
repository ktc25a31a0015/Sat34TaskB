#pragma once

#include <cstdint>
#include <Windows.h>

class Input final {
private:
	Input() = default;
	~Input() = default;

private:
	byte _keyState[256]; // ハードから設定されたキー情報配列

public:
	static Input& instance() noexcept {
		static Input instance;

		return instance;
	}

	/**
	 * @brief キー情報の取得
	 * @param sKey : キーの識別子
	 * @return 入力中か
	 */
	bool getKey(uint16_t sKey) const noexcept;

	void updateKeyState(void* pState) noexcept;
};