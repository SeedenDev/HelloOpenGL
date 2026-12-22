#pragma once
#include <algorithm>
#include <glm/mat4x4.hpp>
#include <string>

#include "Scene/Camera.h"
#include "Scene/Scene.h"

namespace Renderer {

	inline const std::string STATIC_MESH_CUBE = "STATIC_MESH_CUBE";
	inline const std::string STATIC_MESH_QUAD = "STATIC_MESH_QUAD";

    extern void Init();
	extern void Shutdown();

    extern void BeginFrame();
    extern void DrawScene(const Scene& scene);
    extern void EndFrame();

    namespace Info {
        inline const unsigned char* g_GpuDevice;
        inline const unsigned char* g_GpuDriver;
        inline int g_MaxMsaaSample;
    }
    namespace Settings {
        inline const char* const VISUAL_DEBUG_MODE_LIST[]{ "None", "Depth Buffer", "Normals" };

        inline glm::vec3 g_ClearColor(0.0f);
        inline bool g_UseCustomFramebuffer = 1;
        inline float g_RenderScale = 1.0f;
        inline bool g_MsaaEnabled = 1;
        //TODO: does clamp work here, like, max msaa sample is undefined when this runs
        inline unsigned int g_MsaaLevel = std::clamp(4, 0, Renderer::Info::g_MaxMsaaSample);
        inline bool g_LightDebugCubeEnabled = 1;
        inline bool g_FogEnabled = 0;
        inline float g_FogMinDist = 20.0f;
        inline float g_FogMaxDist = 100.0f;
        inline bool g_CubeOutlineEnabled = 0;
        inline glm::vec4 g_OutlineColor(1.0f, 0.0f, 0.7f, 1.0f);
        inline unsigned int g_VisualDebugMode = 0; // 0=none ; 1=depth buffer ; 2=normals
        inline bool g_ExplodedViewEnabled = 0;
    }
    namespace Stats {
        inline unsigned int g_DrawCallCount = 0;
        inline unsigned int g_VertexCount = 0;
        //TODO: other metrics (vram usage, timings, etc)
    }
}
