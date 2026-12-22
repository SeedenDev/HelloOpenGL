#include "TextureAsset.h"

#include <filesystem>

TextureAsset::TextureAsset(const std::filesystem::path& texturePath, const uint32_t resId)
	: m_TexturePath(texturePath), m_ResourceId(resId) {

}