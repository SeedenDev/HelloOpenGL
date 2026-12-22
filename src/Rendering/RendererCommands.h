#pragma once
#include <string>
#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>

namespace Renderer::Commands {

	void BindShader(const std::string& programName);
	void BindTexture(const std::string& textureAssetName, unsigned int slot);
	void BindTexture(uint32_t textureAssetId, unsigned int slot);

	void SetUniform1i(const std::string& name, int v0);
	void SetUniform1f(const std::string& name, float v0);
	void SetUniform2f(const std::string& name, float v0, float v1);
	void SetUniform3f(const std::string& name, float v0, float v1, float v2);
	void SetUniform4f(const std::string& name, float v0, float v1, float v2, float v3);
	void SetUniformMat4f(const std::string& name, const glm::mat4& mat4);
	void SetUniformVec3f(const std::string& name, const glm::vec3& vec3);
	void SetUniform1ui(const std::string& name, unsigned int v0);
	void SetUniformVec4f(const std::string& name, const glm::vec4& vec4);

}