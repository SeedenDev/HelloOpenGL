#include "AssetsManager.h"

#include <vector>

#include "Asset/Material.h"
#include "Asset/ModelLoader.h"
#include "Rendering/OGLResourcesManager.h"
#include "Util/ImageUtil.h"
#include "Util/NamedIdMap.h"

namespace Assets {

	namespace Storage {
		//todo monitor files to update resources
		static std::vector<Model> s_Models;
		static std::vector<Material> s_Materials;// stuff references asset IDs
		static Containers::NamedIdMap<TextureAsset> s_Textures("TextureAsset");
		// static std::vector<Model> s_Sounds; FUTURE

		bool ContainsTexture(const uint32_t id) {
			return s_Textures.Contains(id);
		}
		bool ContainsTexture(const std::string& name) {
			return s_Textures.Contains(name);
		}
		uint32_t GetTextureId(const std::string& name) {
			return s_Textures.GetId(name);
		}
		TextureAsset* GetTexture(const uint32_t id) {
			return s_Textures.Get(id);
		}
		TextureAsset* GetTexture(const std::string& name) {
			return s_Textures.Get(name);
		}
	}

	namespace Loader {
		//TODO: default material: white (Assets::Init?)

		uint32_t LoadTexture(const std::string& name, const unsigned char* data, const size_t length) {
			if(Storage::ContainsTexture(name)) return Storage::GetTextureId(name);
			if(const auto info = Image::GetImageInfo(data, length)) {
				uint32_t resId = Renderer::Resources::CreateTexture(name, info.width, info.height, info.data.get());
				return Storage::s_Textures.Insert(name, "", resId);//Memo: should be stored to be able to be unloaded (link to the resource) but path is empty for monitoring
			}
			return 0;
		}
		uint32_t LoadTexture(const std::string& name, const std::string& textureFile, const std::filesystem::path& parentPath) {
			if(Storage::ContainsTexture(name)) return Storage::GetTextureId(name);
			const std::filesystem::path texturePath = parentPath/textureFile;
			if(const auto info = Image::GetImageInfo(texturePath)) {
				uint32_t resId = Renderer::Resources::CreateTexture(name, info.width, info.height, info.data.get());
				return Storage::s_Textures.Insert(name, texturePath, resId);
			}
			return 0;
		}
		void UnloadTexture(const uint32_t id) {
			if(const TextureAsset* textureAsset = Storage::GetTexture(id)) {
				const uint32_t resourceId = textureAsset->GetResourceId();
				Storage::s_Textures.Remove(resourceId);
				Renderer::Resources::DeleteTexture(resourceId);
				return;
			}
			std::cout << "Warning: tried to unload an unknown texture with id " << id << std::endl;
		}
		void UnloadTexture(const std::string& name) {
			UnloadTexture(Storage::GetTextureId(name));
		}
	}
}