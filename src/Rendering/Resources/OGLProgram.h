#pragma once
#include <string>
#include <unordered_map>

class OpenGLProgram {
public:
	OpenGLProgram(unsigned int vertexShaderHandle, unsigned int fragmentShaderHandle, unsigned int geometryShaderHandle = 0);

	void Create();
	void Clean();

	int GetUniformLocation(const std::string& name);

	unsigned int GetHandle() const { return m_Handle; };

private:
	unsigned int m_Handle = 0;
	unsigned int m_VertexShaderHandle, m_FragmentShaderHandle, m_GeometryShaderHandle;
    std::unordered_map<std::string, int> m_UniformLocations; //todo: clear when reloading a program
};