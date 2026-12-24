#include "TextureManager.h"

#include <cassert>

namespace {
	const std::wstring folderPath = L"Assets/Textures/";
}

bool TextureManager::createAll(UINT startSlotIndex, std::initializer_list<std::wstring> filePaths) {
	_textureMap.clear();

	for (auto& filePath : filePaths) {
		Texture texture{};
		if (!texture.create(std::wstring(folderPath + filePath).data(), startSlotIndex + _textureCount)) {
			assert(false && "テクスチャの生成に失敗しました");

			return false;
		}

		_textureMap.insert({ filePath, texture });

		_textureCount++;
	}

	return true;
}

Texture* TextureManager::getTexture(std::wstring filePath) {
	if (!_textureMap.contains(filePath)) {
		assert(false && "テクスチャの取得に失敗しました");

		return nullptr;
	}

	return &_textureMap[filePath];
}