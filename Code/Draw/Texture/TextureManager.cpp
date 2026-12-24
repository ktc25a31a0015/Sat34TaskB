#include "TextureManager.h"

#include <cassert>

bool TextureManager::createAll(UINT startSlotIndex, std::initializer_list<std::wstring> filePaths) {
	_textureMap.clear();

	for (std::wstring path : filePaths) {
		Texture texture{};
		if (!texture.create(path.data(), startSlotIndex + _textureCount)) {
			assert(false && "テクスチャの生成に失敗しました");

			return false;
		}

		_textureMap.insert({ path, texture });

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