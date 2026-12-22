#pragma once

#include <filesystem>
#include <string>
#include <vector>

class OpenGLShader
{
public:
	explicit OpenGLShader(const std::string& shaderFile);

	void AddBoundProgram(uint32_t programId);
	void Clean();
    bool Reload();

    unsigned int GetHandle() const { return m_Handle; }
	const std::vector<uint32_t>& GetBoundPrograms() const { return m_BoundPrograms; }

private:
	const std::string m_ShaderFile;
	unsigned int m_ShaderType = 0;
	unsigned int m_Handle = 0;
	std::vector<uint32_t> m_BoundPrograms;

	unsigned int Compile() const; //TODO: bc it is const, maybe move it as a global function somewhere else, taking a source and a shader type?
};