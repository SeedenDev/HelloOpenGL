#pragma once
#include <filesystem>
#include <iostream>
#include <memory>

#include <stb/stb_image.h>

namespace Image {

	struct ImageInfo {
		const int width, height, bytesPerChannel;
		const std::unique_ptr<unsigned char> data;

		explicit operator bool() const {
			return data.get();
		}
	};

	//TODO: for both, test if the data is freed (raw pointer handled by the unique ptr), make a test loop of GetImageInfo() to see if the ram implodes
	inline ImageInfo GetImageInfo(const std::filesystem::path& imagePath) {
		stbi_set_flip_vertically_on_load(1);//Set it globally in the assets loading pipeline init
		int width, height, bytesPerChannel;
		unsigned char* data = stbi_load(reinterpret_cast<char const*>(imagePath.u8string().c_str()), &width, &height, &bytesPerChannel, 4);
		if(!data){
			std::cerr << "Failed to load image " << imagePath << " with stbi: " << stbi_failure_reason() << std::endl;
			return ImageInfo{};
		}
		// if(data) stbi_image_free(m_DataBuffer);
		return ImageInfo{width, height, bytesPerChannel, std::unique_ptr<unsigned char>(data)};
	}
	inline ImageInfo GetImageInfo(const unsigned char* data, const size_t length) {
		stbi_set_flip_vertically_on_load(1);//Set it globally in the assets loading pipeline init
		int width, height, bytesPerChannel;
		unsigned char* loadedData = stbi_load_from_memory(data, length, &width, &height, &bytesPerChannel, 4);
		if(!data){
			std::cerr << "Failed to load image from memory with stbi: " << stbi_failure_reason() << std::endl;
			return ImageInfo{};
		}
		// if(data) stbi_image_free(m_DataBuffer);
		return ImageInfo{width, height, bytesPerChannel, std::unique_ptr<unsigned char>(loadedData)};
	}
}