#include "OGLDataManager.h"

#include "GlobalUtil.h"

namespace Renderer::Data {

	namespace {
		std::unordered_map<std::string, OpenGLStaticMesh> s_StaticMeshes;//("Static mesh");
	}

	OpenGLStaticMesh& CreateStaticMesh(const std::string& name) {
		// return s_StaticMeshes.Insert(name);
		return s_StaticMeshes.try_emplace(name).first->second;
	}
	OpenGLStaticMesh& GetStaticMesh(const std::string& name) {
		// return s_StaticMeshes.Get(name);
		return s_StaticMeshes[name];
	}
	void RemoveStaticMesh(const std::string& name) {
		// s_StaticMeshes.Remove(name);
		s_StaticMeshes.erase(name);
	}

	void Clear() {
		// s_StaticMeshes.Clear([&](auto mesh){ mesh.Clear(); });
		for(auto& [_, mesh] : s_StaticMeshes) mesh.Clear();
	}
}