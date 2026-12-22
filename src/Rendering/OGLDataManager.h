#pragma once

#include "Rendering/Data/OGLMesh.h"

namespace Renderer::Data {

	//TODO: RemoveAnyData -> clear + erase in the containers

	extern OpenGLStaticMesh& CreateStaticMesh(const std::string& name);
	extern OpenGLStaticMesh& GetStaticMesh(const std::string& name);
	extern void RemoveStaticMesh(const std::string& name);

	extern void Clear();
}