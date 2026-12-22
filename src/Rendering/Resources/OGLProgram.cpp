#include "OGLProgram.h"

#include <iostream>
#include <glad/glad.h>

OpenGLProgram::OpenGLProgram(const unsigned int vertexShaderHandle, const unsigned int fragmentShaderHandle, const unsigned int geometryShaderHandle)
	: m_VertexShaderHandle(vertexShaderHandle), m_FragmentShaderHandle(fragmentShaderHandle), m_GeometryShaderHandle(geometryShaderHandle) {
	Create();
}

void OpenGLProgram::Create(){
//TODO: smth to recreate it, bc the handles change when the shaders are recompiled
	if(m_VertexShaderHandle==0 || m_FragmentShaderHandle==0) {
		std::cerr << "ERROR: Aborting shader program creation: either the vertex or the fragment shader is invalid" << std::endl;
		return;
	}
	if(m_Handle!=0) Clean(); // Probably a reload, no warning
	const unsigned int shaderProgram = glCreateProgram();
	glAttachShader(shaderProgram, m_VertexShaderHandle);
	glAttachShader(shaderProgram, m_FragmentShaderHandle);
	if(m_GeometryShaderHandle!=0) glAttachShader(shaderProgram, m_GeometryShaderHandle);
	glLinkProgram(shaderProgram);

	glDetachShader(shaderProgram, m_VertexShaderHandle);
	glDetachShader(shaderProgram, m_FragmentShaderHandle);
	if(m_GeometryShaderHandle!=0) glDetachShader(shaderProgram, m_GeometryShaderHandle);

	int success;
	glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
	if(!success){
		int length;
		glGetShaderiv(shaderProgram, GL_INFO_LOG_LENGTH, &length);
		char* log = (char*) alloca(length * sizeof(char)); // memory on the stack but freed when leaving the function not the scope /!\ to use with caution
		glGetProgramInfoLog(shaderProgram, length, &length, log);
		std::cerr << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << log << std::endl;
		glDeleteProgram(shaderProgram);
		return;
	}
	m_Handle = shaderProgram;
}

void OpenGLProgram::Clean() {
	glDeleteProgram(m_Handle);
	m_Handle = 0;
}

//TODO: perhaps just cache all the uniform locations (w/name) on shader loading?
int OpenGLProgram::GetUniformLocation(const std::string& name) {
	if(const auto x = m_UniformLocations.find(name); x != m_UniformLocations.end()) return x->second;
	const int location = glGetUniformLocation(m_Handle, name.c_str());
	if (location==-1) std::cout << "Warning: uniform " << name << " not found!" << std::endl;//TODO: add a program name for easier debugging
	m_UniformLocations[name] = location;
	return location;
}