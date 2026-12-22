#include "OGLResourcesManager.h"

#include <filesystem>
#include <string>

#include "Rendering/Resources/OGLFramebuffer.h"
#include "Rendering/Resources/OGLProgram.h"
#include "Rendering/Resources/OGLShader.h"
#include "Rendering/Resources/OGLTexture.h"
#include "Util/NamedIdMap.h"

namespace Renderer::Resources {

	namespace {
		Containers::NamedIdMap<OpenGLFramebuffer> s_Framebuffers("Framebuffer");
		Containers::NamedIdMap<OpenGLProgram> s_Programs("Program");
		Containers::NamedIdMap<OpenGLShader> s_Shaders("Shader");
		//std::unordered_map<std::string, UniformBuffer> s_UniformBuffers;
		//std::unordered_map<std::string, SSBO> s_SSBOs;
		Containers::NamedIdMap<OpenGLTexture> s_Textures("Texture");
		//std::unordered_map<std::string, VertexArray> s_VAOs;
		//std::unordered_map<std::string, VertexBuffer> s_VBOs;
		//std::unordered_map<std::string, IndexBuffer> s_IBOs;
		// misses at least cubemap textures
	}

	// Framebuffer
	uint32_t CreateFramebuffer(const std::string& name, const int width, const int height, const unsigned int msaaSampleCount) {
		return s_Framebuffers.Insert(name, width, height, msaaSampleCount);
	}
	OpenGLFramebuffer* GetFramebuffer(const std::string& name) {
		return s_Framebuffers.Get(name);
	}
	OpenGLFramebuffer& GetFramebufferRef(const std::string& name) {
		if(const auto ptr = s_Framebuffers.Get(name)) return *ptr;
		throw std::runtime_error("Error while trying to GetFramebufferRef with name "+name);
	}
	void DeleteFramebuffer(const std::string& name) {
		if(!s_Framebuffers.Remove(name)) std::cout << "Warning: tried to delete a framebuffer with name " << name << " that doesnt exist" << std::endl;
	}

	// 2D Textures
	uint32_t CreateTexture(const std::string& name, int width, int height, const unsigned char* data) {
		return s_Textures.Insert(name, width, height, data);
	}
	uint32_t GetTextureId(const std::string& name) {
		return s_Textures.GetId(name);
	}
	OpenGLTexture* GetTexture(const uint32_t id) {
		return s_Textures.Get(id);
	}
	OpenGLTexture* GetTexture(const std::string& name) {
		return s_Textures.Get(name);
	}
	OpenGLTexture& GetTextureRef(const uint32_t id) {
		if(const auto ptr = s_Textures.Get(id)) return *ptr;
		throw std::runtime_error("Error while trying to GetTextureRef with id "+std::to_string(id));
	}
	OpenGLTexture& GetTextureRef(const std::string& name) {
		if(const auto ptr = s_Textures.Get(name)) return *ptr;
		throw std::runtime_error("Error while trying to GetTextureRef with name "+name);
	}
	void DeleteTexture(const uint32_t id) {
		if(!s_Textures.Remove(id)) std::cout << "Warning: tried to delete a texture with id " << id << " that doesnt exist" << std::endl;
	}
	void DeleteTexture(const std::string& name) {
		if(!s_Textures.Remove(name)) std::cout << "Warning: tried to delete a texture with name " << name << " that doesnt exist" << std::endl;
	}

	// "Single" shaders (what a shader is in OpenGL, a single type: vertex, fragment, etc...) => INTERNAL except CleanShaders
	static OpenGLShader* CreateShaderAndGet(const std::string& shaderFile) {
		if(!s_Shaders.Contains(shaderFile)) s_Shaders.Insert(shaderFile, shaderFile);
		else std::cout << "Shader " << shaderFile << " is already compiled: using it" << std::endl;
		return s_Shaders.Get(shaderFile);
	}
	// cleaning them all (freeing gpu memory)
	void CleanShaders() {
		for(OpenGLShader& shader : s_Shaders) shader.Clean();
		std::cout << "CLEANED SHADERS!!!!!!!" << std::endl;
	}
	
	// Program shaders
	// TODO(later): will need a bit of a rework when adding compute shaders
	uint32_t CreateProgram(const std::string& name, const std::string& vertexShaderFile, const std::string& fragmentShaderFile, const std::string& geometryShaderFile) {
		if(vertexShaderFile.empty()||fragmentShaderFile.empty()) {//TODO(future project): remove those kinds of check in release or distribution run config
			std::cerr << "ERROR: Aborting shader program creation. Either the vertex or the fragment shader's filename is empty." << std::endl;
			return 0;
		}
		OpenGLShader* vertexShader = CreateShaderAndGet(vertexShaderFile);
		OpenGLShader* fragmentShader = CreateShaderAndGet(fragmentShaderFile);
		OpenGLShader* geometryShader = nullptr;
		if(!geometryShaderFile.empty()) geometryShader = CreateShaderAndGet(geometryShaderFile);

		const uint32_t programId = s_Programs.Insert(name, vertexShader->GetHandle(), fragmentShader->GetHandle(), geometryShader ? geometryShader->GetHandle() : 0);
		std::cout << "Created program " << name << "" << std::endl;
		vertexShader->AddBoundProgram(programId);
		fragmentShader->AddBoundProgram(programId);
		if(geometryShader) geometryShader->AddBoundProgram(programId);
		return programId;
	}
	uint32_t GetProgramId(const std::string& name) {
		return s_Programs.GetId(name);
	}
	OpenGLProgram* GetProgram(const uint32_t id) {
		return s_Programs.Get(id);
	}
	OpenGLProgram* GetProgram(const std::string& name) {
		return s_Programs.Get(name);
	}
	OpenGLProgram& GetProgramRef(const uint32_t id) {
		if(OpenGLProgram* program = GetProgram(id)) return *program;
		throw std::runtime_error("Error while trying to GetProgramRef with id "+std::to_string(id));
	}
	OpenGLProgram& GetProgramRef(const std::string& name) {
		if(OpenGLProgram* program = GetProgram(name)) return *program;
		throw std::runtime_error("Error while trying to GetProgramRef with name "+name);
	}
	void DeleteProgram(const uint32_t id) {
		if(!s_Programs.Remove(id)) std::cout << "Warning: tried to delete a texture with id " << id << " that doesnt exist" << std::endl;

	}
	void DeleteProgram(const std::string& name) {
		if(!s_Programs.Remove(name)) std::cout << "Warning: tried to delete a texture with name " << name << " that doesnt exist" << std::endl;
	}

	void ClearAll() {
		//TODO(urgent): change resource#clear to a simple move ctor for handles to avoid freeing gpu resources on vector's growth
		//(and it'll be more practical for individual DeleteX() functions bc for now i absolutely don't call Clean on Delete lol
		s_Framebuffers.Clear([](auto fb){ fb.Clean(); });
		s_Textures.Clear([](auto texture){ texture.Clean(); });
		s_Programs.Clear([](auto program){ program.Clean(); });
		s_Shaders.Clear([](auto shader){ shader.Clean(); });
	}
}