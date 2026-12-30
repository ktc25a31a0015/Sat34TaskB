#include "TextureManager.h"

#include <cassert>
#include <stdexcept>

namespace {
	const std::wstring folderPath = L"Assets/Textures/";
}

bool TextureManager::createAll(UINT startSlotIndex) {
	_textureMap.clear();

	for (auto& pathView : texturePaths) {
		std::wstring filePath(pathView);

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

const Texture& TextureManager::getTexture(const std::wstring& filePath) {
	const auto it = _textureMap.find(filePath);

	if (it == _textureMap.end()) {
		assert(false && "テクスチャの取得に失敗しました");
		throw std::out_of_range("Texture not found");
	}

	return it->second;
}

int TextureManager::findAt(std::wstring_view filePath) {
	for (int i = 0; i < texturePaths.size(); ++i) {
		if (texturePaths[i] == filePath) return i;
	}

	assert(false && "未登録のテクスチャを指定しています");

	return -1;
}