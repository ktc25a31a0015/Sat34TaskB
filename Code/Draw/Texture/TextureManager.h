#pragma once

#include "../../Singleton.h"
#include "Texture.h"

#include <d3d12.h>
#include <initializer_list>
#include <memory>
#include <string>
#include <unordered_map>

class TextureManager final : public Singleton<TextureManager> {
	friend class Singleton<TextureManager>;

private:
	TextureManager() = default;
	~TextureManager() = default;

private:
	std::unordered_map<std::wstring, Texture> _textureMap{};

	UINT _textureCount = 0;

public:
	bool createAll(UINT startSlotIndex, std::initializer_list<std::wstring> filePaths);

	const Texture& getTexture(std::wstring filePath);

	UINT getTexCount() const noexcept { return _textureCount; };
};