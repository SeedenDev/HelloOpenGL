#include "RendererCommands.h"

#include <iostream>
#include <glad/glad.h>
#include <glm/gtc/type_ptr.hpp>

#include "Asset/AssetsManager.h"
#include "Rendering/OGLResourcesManager.h"

namespace Renderer::Commands {

	namespace {
		uint32_t s_BoundTextureIds[32]; // s_BoundTextureIds[0] is the texture asset's id bound at slot 0. ID==0 means nothing is bound here.
		uint32_t s_BoundShaderId = 0;

		int GetActiveProgramUniformLocation(const std::string& name) {
			if(s_BoundShaderId==0) {
				std::cerr << "GetActiveProgramUniformLocation failed: no program bound" << std::endl;;
				return -1;
			}
			return Renderer::Resources::GetProgram(s_BoundShaderId)->GetUniformLocation(name);
		}
	}

	void BindShader(const std::string& programName) {
		const OpenGLProgram* program = Renderer::Resources::GetProgram(programName);
		if(!program) {
			std::cerr << "Shader binding failed: program " << programName << " not found." << std::endl;;
			return;
		}
		//TODO(later): i don't like it bc it's double find in maps, first for Get(name) the GetId(name) but well, imma optimise this shit another day, perhaps in another project
		const uint32_t& programId = Renderer::Resources::GetProgramId(programName);
		if(s_BoundShaderId==programId) return;
		glUseProgram(program->GetHandle());
		s_BoundShaderId = programId;
	}

	void BindTexture(const uint32_t textureAssetId, const unsigned int slot) {
		const TextureAsset* textureAsset = Assets::Storage::GetTexture(textureAssetId);
		if(!textureAsset) {
			std::cerr << "Texture binding failed: texture asset id " << textureAssetId << " not found." << std::endl;;
			return;
		}
		if(s_BoundTextureIds[slot]==textureAssetId) return;
		const OpenGLTexture* gpuTexture = Renderer::Resources::GetTexture(textureAsset->GetResourceId());
		glActiveTexture(GL_TEXTURE0+slot);
		glBindTexture(GL_TEXTURE_2D, gpuTexture->GetHandle());
		s_BoundTextureIds[slot] = textureAssetId;
	}
	void BindTexture(const std::string& textureAssetName, const unsigned int slot) {
		const uint32_t& textureAssetId = Assets::Storage::GetTextureId(textureAssetName);
		if(textureAssetId==0) {
			std::cerr << "Texture binding failed: texture asset " << textureAssetName << " not found.";
			return;
		}
		BindTexture(textureAssetId, slot);
	}

	void SetUniform1i(const std::string& name, const int v0) {
		glUniform1i(GetActiveProgramUniformLocation(name), v0);
	}
	void SetUniform1f(const std::string& name, const float v0) {
		glUniform1f(GetActiveProgramUniformLocation(name), v0);
	}
	void SetUniform2f(const std::string& name, const float v0, const float v1) {
		glUniform2f(GetActiveProgramUniformLocation(name), v0, v1);
	}
	void SetUniform3f(const std::string& name, const float v0, const float v1, const float v2) {
		glUniform3f(GetActiveProgramUniformLocation(name), v0, v1, v2);
	}
	void SetUniform4f(const std::string& name, const float v0, const float v1, const float v2, const float v3) {
		glUniform4f(GetActiveProgramUniformLocation(name), v0, v1, v2, v3);
	}
	void SetUniformMat4f(const std::string& name, const glm::mat4& mat4) {
		glUniformMatrix4fv(GetActiveProgramUniformLocation(name), 1, GL_FALSE, glm::value_ptr(mat4));
	}
	void SetUniformVec3f(const std::string& name, const glm::vec3& vec3) {
		SetUniform3f(name, vec3.x, vec3.y, vec3.z);
	}
	void SetUniform1ui(const std::string& name, unsigned int v0) {
		glUniform1ui(GetActiveProgramUniformLocation(name), v0);
	}
	void SetUniformVec4f(const std::string& name, const glm::vec4& vec4) {
		SetUniform4f(name, vec4.x, vec4.y, vec4.z, vec4.w);
	}
}