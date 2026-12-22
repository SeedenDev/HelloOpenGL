#pragma once
#include <cstdint>
#include <string>
#include <vector>

#include "Rendering/Resources/OGLFramebuffer.h"
#include "Rendering/Resources/OGLProgram.h"
#include "Rendering/Resources/OGLShader.h"
#include "Rendering/Resources/OGLTexture.h"

namespace Renderer::Resources {

	//TODO(check): are GetXRef useful?

	extern uint32_t CreateFramebuffer(const std::string& name, int width, int height, unsigned int msaaSampleCount);
	extern OpenGLFramebuffer* GetFramebuffer(const std::string& name);
	extern OpenGLFramebuffer& GetFramebufferRef(const std::string& name);
	extern void DeleteFramebuffer(const std::string& name);

	// 2D Textures: some textures will be created automatically, for instance when loading a modeL. Better to store the texture's ID rather than a weird generated name.
	extern uint32_t CreateTexture(const std::string& name, int width, int height, const unsigned char* data);
	extern uint32_t GetTextureId(const std::string& name);//TODO(check): really useful?
	extern OpenGLTexture* GetTexture(uint32_t id);
	extern OpenGLTexture* GetTexture(const std::string& name);
	extern OpenGLTexture& GetTextureRef(uint32_t id);
	extern OpenGLTexture& GetTextureRef(const std::string& name);
	extern void DeleteTexture(uint32_t id);
	extern void DeleteTexture(const std::string& name);

	// Free the gpu memory of compiled shaders (no more needed when every program has been linked)
	extern void CleanShaders();

	// Shader programs: they have a set name for sure. Not need to add functions taking ID as a parameter.
	uint32_t CreateProgram(const std::string& name, const std::string& vertexShaderFile, const std::string& fragmentShaderFile, const std::string& geometryShaderFile="");
	uint32_t GetProgramId(const std::string& name);
	extern OpenGLProgram* GetProgram(uint32_t id);
	extern OpenGLProgram* GetProgram(const std::string& name);
	extern OpenGLProgram& GetProgramRef(uint32_t id);
	extern OpenGLProgram& GetProgramRef(const std::string& name);
	extern void DeleteProgram(uint32_t id);
	extern void DeleteProgram(const std::string& name);

	//TODO(later): set extern => check for edited single shader files, recompile edited ones from their stored filepath, receive their respective
	//list of programs bound to them, and only when every shader successfully recompiled, recreate all listed programs. Then call CleanShaders() to free memory again
	static void ReloadShaders() {
		std::vector<uint32_t> programs;
		OpenGLShader shader("");
		// shader.StoredLastWriteTime < shaderFile.GetLastWriteTime
		if(shader.Reload()) programs.insert(programs.end(), shader.GetBoundPrograms().begin(), shader.GetBoundPrograms().end());
		// else: cancel all
	}

	extern void ClearAll();
}