#pragma once

#include <cstdint>
#include <filesystem>

class TextureAsset {
public:
	explicit TextureAsset(const std::filesystem::path& texturePath, uint32_t resId);

	uint32_t GetResourceId() const { return m_ResourceId; }

private:
	std::filesystem::path m_TexturePath;
	uint32_t m_ResourceId;
};