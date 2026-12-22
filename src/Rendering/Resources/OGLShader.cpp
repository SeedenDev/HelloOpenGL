#include "OGLShader.h"

#include <filesystem>
#include <glad/glad.h>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <span>

#include "Asset/ShaderAsset.h"
#include "GLUtil.h"
#include "GlobalUtil.h"
#include <cassert>
OpenGLShader::OpenGLShader(const std::string& shaderFile)
    : m_ShaderFile(shaderFile) {
	m_ShaderType = GLUtil::GetShaderTypeFromExt(shaderFile);
	assert((void("Shader type if invalid for "+m_ShaderFile), m_ShaderType!=0));
	m_Handle = Compile();
}

void OpenGLShader::AddBoundProgram(const uint32_t programId) {
	m_BoundPrograms.push_back(programId);
}

void OpenGLShader::Clean(){
    glDeleteProgram(m_Handle);
	m_Handle = 0;
}

bool OpenGLShader::Reload(){
    const unsigned int newHandle = Compile();
    if(newHandle==0) return false;
	if(m_Handle!=0) Clean();
    m_Handle = newHandle;
	return true;
}

unsigned int OpenGLShader::Compile() const {
	//TODO(later): update lastWriteTime each time it's compiled?
    const std::string fileContent = FileUtil::LoadFileContent(Assets::g_ShadersPath/m_ShaderFile);
    const char* const shaderSrc = fileContent.c_str();
    const unsigned int shader = glCreateShader(m_ShaderType);
    glShaderSource(shader, 1, &shaderSrc, NULL);
    glCompileShader(shader);

    int success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success){
        int length;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
        char* log = (char*) alloca(length * sizeof(char)); // memory on the stack but freed when leaving the function not the scope /!\ to use with caution
        glGetShaderInfoLog(shader, length, NULL, log);
        const char* shaderTypeName = "UNKNOWN";
        switch(m_ShaderType) {
            case GL_VERTEX_SHADER: shaderTypeName = "VERTEX"; break;
            case GL_FRAGMENT_SHADER: shaderTypeName = "FRAGMENT"; break;
            case GL_GEOMETRY_SHADER: shaderTypeName = "GEOMETRY"; break;
            default: break;
        }
        std::cerr << "ERROR::SHADER::" << shaderTypeName << "::COMPILATION_FAILED\n" << log << std::endl;
        glDeleteShader(shader);
        return 0;
    }
	std::cout << "Compiled shader " << m_ShaderFile << " successfully!" << std::endl;
	return shader;
}