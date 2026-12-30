#pragma once

#include "../../Singleton.h"
#include "Texture.h"

#include <array>
#include <d3d12.h>
#include <memory>
#include <string>
#include <unordered_map>

class TextureManager final : public Singleton<TextureManager> {
	friend class Singleton<TextureManager>;

private:
	TextureManager() = default;
	~TextureManager() = default;

public:
	// ゲーム内で使用するすべてのテクスチャのファイル名
	static constexpr std::array<std::wstring_view, 3> texturePaths = {
		L"default.png",
		L"texture.png", L"second.png"
	};

private:
	std::unordered_map<std::wstring, Texture> _textureMap{};

	UINT _textureCount = 0;

public:
	bool createAll(UINT startSlotIndex);

	const Texture& getTexture(const std::wstring& filePath);

	UINT getTexCount() const noexcept { return _textureCount; };

	/**
	 * @brief 指定したファイル名のテクスチャが登録されているか
	 * @return -1 なら登録なし
	 */
	int findAt(std::wstring_view filePath);
};