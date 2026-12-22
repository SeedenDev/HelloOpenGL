#pragma once
#include <filesystem>

#include "Asset/TextureAsset.h"
#include "GlobalUtil.h"

namespace Assets {
	//TODO(check): if it works
	inline const std::filesystem::path g_AssetsPath = FileUtil::g_WorkingDir/"assets";
	inline const std::filesystem::path g_TexturesDefaultPath = g_AssetsPath/"textures";
	inline const std::filesystem::path g_ShadersPath = g_AssetsPath/"shaders";

	namespace Storage {
		extern bool ContainsTexture(uint32_t id);
		extern bool ContainsTexture(const std::string& name);
		extern uint32_t GetTextureId(const std::string& name);
		extern TextureAsset* GetTexture(uint32_t id);
		extern TextureAsset* GetTexture(const std::string& name);
	}

	/*Memo
	 * Load = insert into the container, return the asset id. Do other stuff eventually, like creating the associated renderer resource for textures
	 *			if the asset already exists (name or id), return its id directly and warning
	 * Get = get a pointer to the asset. Or nullptr if it doesnt exist. GetRef throw an error.
	 * GetId = get the asset id from the name
	 * Unload = delete the asset, remove from the container = unmonitor, and eventually do stuff. For instance, deleting the corresponding renderer resource.
	*/
	/*
	 * This architecture should work for models too: LoadModel() => check if the asset already exists => create the mesh if not
	 * Models will also load textures, through materials, or by themselves if embedded (and referenced by a material somehow)
	 *
	 * Pretty sure it'll be quite the same for fonts and sounds.
	 *
	 * Maybe later, create an "abstract class" BasicAsset, which has a name and an ID, so that we can easily retrieve an asset's name or id without doing GetId() in the container
	 * And maybe then add a special RenderingAsset, which adds a GetResourceId()
	 */

	namespace Loader {
		// Load a texture from memory data
		extern uint32_t LoadTexture(const std::string& name, const unsigned char* data, size_t length);
		// Load a texture within the specified directory (parentPath, default to assets/textures/)
		extern uint32_t LoadTexture(const std::string& name, const std::string& textureFile, const std::filesystem::path& parentPath = g_TexturesDefaultPath);
		// Both respectively unload a texture from its id or name (unload=remove from asset storage (monitoring) + from gpu resources (free memory))
		extern void UnloadTexture(uint32_t id);
		extern void UnloadTexture(const std::string& name);

		// Load a shader within the shaders directory
		// TODO: keep? idk it's a storage overhead to have a ShaderAsset{shaderFile;lastWriteTime} + ShaderResource{gpuHandle;boundPrograms} (+its type somewhere in the asset or res)
		//i want to split it bc of the architecture: assets are actual files, with a path and a lastWriteTime, it is strange to have a gpu res storing them in an asset's stead
		/*extern*/static bool LoadShader(const std::string& shaderFile){return false;}

		// std::filesystem::file_time_type lastWriteTime = std::filesystem::last_write_time(texturePath);
		// std::time_t lastWriteTime    = fs::file_time_type::clock::to_time_t(sShaderEntries[p].LastWriteTime);;
		// std::time_t currentWriteTime = fs::file_time_type::clock::to_time_t(currFileTimeType);
		// if(currentWriteTime - lastWriteTime > 1); // In seconds
		//TODO(later): extern => loop through all loaded assets, check those edited since last time, get their gpu resource id if any, and update/reupload those
		//for models/meshes => reupload if dynamic, recreate if static (don't forget to update the resource id in the involved assets in this case!)
		static void ReloadAssets() {
		}
	}
}