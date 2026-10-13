#pragma once

#include <glad/glad.h>
#include <string>
#include <unordered_map>
#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

class Shader
{
private:
    //TODO: aaaaaaaa i don't like this OOP style anymore, it'd be better to just store a KEY=handle and just init the shader with a static CreateShader() function that returns the handle (tho it'd need more thoughts to add hot-reloading)
    std::string m_VertexShaderPath, m_FragmentShaderPath, m_GeometryShaderPath;
    unsigned int m_HandlerID;
    std::unordered_map<std::string, int> m_UniformLocations;

public:
	Shader(const std::string& vertexShaderPath, const std::string& fragmentShaderPath, const std::string& geometryShaderPath=std::string());
	~Shader();

    void Reload();

    void SetUniform1i(const std::string& name, int v0);
    void SetUniform1f(const std::string& name, float v0);
    void SetUniform2f(const std::string& name, float v0, float v1);
    void SetUniform3f(const std::string& name, float v0, float v1, float v2);
    void SetUniform4f(const std::string& name, float v0, float v1, float v2, float v3);
    void SetUniformMat4f(const std::string& name, const glm::mat4& mat4);
    void SetUniformVec3f(const std::string& name, const glm::vec3& vec3);
    void SetUniform1ui(const std::string& name, unsigned int v0);
    void SetUniformVec4f(const std::string& name, const glm::vec4& vec4);

	void Bind() const;
	void Unbind() const;

    unsigned int GetHandlerID() const { return m_HandlerID; }

private:
    unsigned int CreateShader(GLenum shaderType, const std::string& shaderFilePath);
    unsigned int CreateProgram();

    int GetUniformLocation(const std::string& name);
};