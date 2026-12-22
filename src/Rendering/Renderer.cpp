#include "Renderer.h"

#include <glm/gtc/type_ptr.hpp>

#include "ApplicationWindow.h"
#include "GlobalUtil.h"
#include "Rendering/Data/OGLMesh.h"
#include "Rendering/GpuData.h"
#include "Rendering/OGLDataManager.h"
#include "Rendering/OGLResourcesManager.h"
#include "Rendering/RenderData.h"
#include "Rendering/RendererCommands.h"

static unsigned int s_CameraUbo;
static unsigned int s_LightsSSBO;
static unsigned int s_LightsBufferSize = 0;

static unsigned int cubeCount = 0;//FIXME: s_ prefix + useful????

static void InitBaseInfo();
static void InitUBOs();
static void InitFramebuffers();
static void InitSSBOs();
static void InitShaders();
void Renderer::Init() {
    InitBaseInfo();
    InitUBOs();
    InitFramebuffers();
    InitSSBOs();
	InitShaders();
    Renderer::Data::CreateStaticMesh(STATIC_MESH_CUBE).UploadData(CUBE_VERTICES, 24, CUBE_INDICES, 36, GPUVertex::GetLayout());
    Renderer::Data::CreateStaticMesh(STATIC_MESH_QUAD).UploadData(QUAD_VERTICES, 4, QUAD_INDICES, 6, GPUVertex::GetLayout());

    // OpenGL flags
    glEnable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_MULTISAMPLE);
}

void Renderer::Shutdown() {
	Renderer::Data::Clear();
	Renderer::Resources::ClearAll();
	//TODO: other resets (+ call the function somewhere)
}

void Renderer::BeginFrame() {
    // Reset counts
    Renderer::Stats::g_DrawCallCount = 0;
    Renderer::Stats::g_VertexCount = 0;

    // Flags & bindings
    /*if(Renderer::Settings::g_UseCustomFramebuffer) screenFramebuffer.Bind();
    else*/ glViewport(0, 0, ApplicationWindow::Get().GetWidth(), ApplicationWindow::Get().GetHeight()); // bc framebuffer changes its own viewport when binding it

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_STENCIL_TEST);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
    //glDepthFunc(GL_LEQUAL);
    //glDepthMask(GL_FALSE); => depth buffer read-only if needed

    //glStencilMask(0xFF); (default) => bitmask ANDed with the stencil value about to be written. Ex: 0x00 => 0&x=0 => disable writing => read-only
    /* Set the test function to determine if a fragment should pass or not. Params:
        the fct that will test the stencil value with the ref value ; the actual ref value ; a bitmask ANDed with both stencil value & ref before the test */
    // glStencilFunc(GL_EQUAL, 1, 0xFF);
    /* Writing to the buffer : an action for 3 cases : if the stencil test fails; passes but depth fails; passes and depth passes too(default: KEEP everywhere) */
    // glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
    // => glStencilOpSeparate(GLenum face, GLenum sfail, GLenum dpfail, GLenum dppass) also exists, else it is set for both GL_FRONT_AND_BACK
}

//Note: glCullFace needs to be disabled for objects like 2D grass

//TODO: test performances for materials, first by doing 1 draw call per material (set basic uniforms)(possibly several if too many vertices using the mat)
// then by using SSBO: uploading first every mat (rly all of them or only the ones used in the current frame?) and pass the matId as vertex attribute then retrieve it in the shader

void Renderer::DrawScene(const Scene& scene){
    const Camera& camera = scene.GetCamera();
    const glm::vec3& cameraPos = camera.GetPosition();

    // Upload camera data
    glBindBuffer(GL_UNIFORM_BUFFER, s_CameraUbo);
    glBufferSubData(GL_UNIFORM_BUFFER, 0, 64, glm::value_ptr(camera.GetView()));
    glBufferSubData(GL_UNIFORM_BUFFER, 64, 64, glm::value_ptr(camera.GetProj()));
    glBindBuffer(GL_UNIFORM_BUFFER, 0);

    // extern void SetSkybox();//could be null to get clear color back (but problem with envMap) ==> TODO: get it from the scene.....

    // Compute scene objects
    std::vector<RenderData::LightDebugData> lightDebugData;
    std::vector<RenderData::LightSSBOData> lightingData;
	std::vector<glm::mat4> modelMatrices; //TEMP!
	//TODO: find a way to lightsData.reserve(lightsList.size()); => Scene.GetCountOf(Type::LIGHT) (same with GetCountOf(matID/modelID)
	const std::vector<std::unique_ptr<SceneObject>>& sceneObjects = scene.GetObjects();
	for(const auto& objPtr : sceneObjects){
		switch(objPtr->GetObjectType()){
			case SceneObjType::MODEL:
			{
				const SceneObject& obj = *objPtr;
				modelMatrices.push_back(obj.GetModelMatrix());
			} break;
			case SceneObjType::LIGHT:
			{
				const LightObject& light = *dynamic_cast<LightObject*>(objPtr.get());
				const LightObject& l2 = reinterpret_cast<LightObject&>(*objPtr);//TODO(check): which of both is the best
				if(!light.IsEnabled()) continue;
				RenderData::LightSSBOData data;
				data.type = light.GetLightType();
				data.ambient = glm::vec4(light.GetAmbientColor(), 0.0f);
				data.diffuse = glm::vec4(light.GetDiffuseColor(), 0.0f);
				data.specular = glm::vec4(light.GetSpecularColor(), 0.0f);
				data.position = glm::vec4(light.GetPosition(), 0.0f);
				data.direction = glm::vec4(light.GetEulerRotation(), 0.0f);//TODO(check): not sure bc direction was a normalised directional vector
				data.constant = l2.GetConstant();
				data.linear = l2.GetLinear();
				data.quadratic = l2.GetQuadratic();
				data.innerCutOff = l2.GetComputedInnerCutOff();
				data.outerCutOff = l2.GetComputedOuterCutOff();
				lightingData.push_back(data);
				if(Renderer::Settings::g_LightDebugCubeEnabled)
					lightDebugData.emplace_back(MathUtil::ComputeModelMatrix({.position=light.GetPosition(), .scale=light.GetScale()}), light.GetDiffuseColor());
			} break;
			case SceneObjType::UNKNOWN:
			default:
				break;
		}
	}
	// Add camera's flashlight
	const LightObject& cameraFlashlight = camera.GetFlashlight();
	if(cameraFlashlight.IsEnabled()){
		lightingData.emplace_back(glm::vec4(camera.GetPosition(), 0.0f), glm::vec4(camera.GetFront(), 0.0f),
			glm::vec4(cameraFlashlight.GetAmbientColor(), 0.0f), glm::vec4(cameraFlashlight.GetDiffuseColor(), 0.0f), glm::vec4(cameraFlashlight.GetSpecularColor(), 0.0f),
			cameraFlashlight.GetConstant(), cameraFlashlight.GetLinear(), cameraFlashlight.GetQuadratic(),
			cameraFlashlight.GetComputedInnerCutOff(), cameraFlashlight.GetComputedOuterCutOff(), cameraFlashlight.GetLightType());
	}

	// Upload lights data
	if (!lightingData.empty()){
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, s_LightsSSBO);
		size_t neededSize = lightingData.size() * sizeof(RenderData::LightSSBOData);
		if(neededSize>s_LightsBufferSize) {
			glBufferData(GL_SHADER_STORAGE_BUFFER, neededSize, &lightingData[0], GL_DYNAMIC_READ);
			s_LightsBufferSize = neededSize;
		}
		else glBufferSubData(GL_SHADER_STORAGE_BUFFER, 0, neededSize, &lightingData[0]);
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
	}

	const OpenGLStaticMesh& cubeMesh = Renderer::Data::GetStaticMesh(STATIC_MESH_CUBE);
	glBindVertexArray(cubeMesh.GetVao());

	// Render debug cubes for lights
	if(Renderer::Settings::g_LightDebugCubeEnabled){
		Renderer::Commands::BindShader("Unlit");
		Renderer::Commands::SetUniform1i("u_Texture", 5); //FIXME(optimisation): Bad, should be set when the program is created, and reloaded
		for(const RenderData::LightDebugData& debugData : lightDebugData){
			Renderer::Commands::SetUniformMat4f("u_Model", debugData.modelMatrix);
			Renderer::Commands::SetUniformVec4f("u_DynamicColor", glm::vec4(debugData.debugColor, 1.0f));
			glDrawElements(GL_TRIANGLES, cubeMesh.GetIndexCount(), GL_UNSIGNED_INT, (void*)0);
			Renderer::Stats::g_DrawCallCount++;
			Renderer::Stats::g_VertexCount += cubeMesh.GetVertexCount();
		}
	}

	// Render scene objects with lighting
	Renderer::Commands::BindShader("BasicLighting");
	Renderer::Commands::SetUniform1i("u_LightCount", lightingData.size());
	// lightsData.clear(); //useless at least for now bc it is scoped here

	// Upload various settings
	Renderer::Commands::SetUniform1i("u_FogEnabled", Renderer::Settings::g_FogEnabled);
	Renderer::Commands::SetUniform1f("u_FogMin", Renderer::Settings::g_FogMinDist);
	Renderer::Commands::SetUniform1f("u_FogMax", Renderer::Settings::g_FogMaxDist);
	Renderer::Commands::SetUniform1f("u_Time", glfwGetTime()); // for emissive texture cool animation FIXME(coherence): have a single global that is updated to glfwGetTime() that is used in uniforms and in the App loop
	Renderer::Commands::SetUniformVec3f("u_CameraPos", cameraPos);
	Renderer::Commands::SetUniform1i("u_VisualDebugMode", Renderer::Settings::g_VisualDebugMode);

	// everything set by hand because Material can't really retrieve a texture because for now the system
	// is tied to the Model loader and not to an asset system
	Renderer::Commands::SetUniform1i("u_Material.hasDiffuse", 1);
	Renderer::Commands::SetUniform1i("u_Material.hasSpecular", 1);
	Renderer::Commands::SetUniform1i("u_Material.hasEmissive", 1);
	Renderer::Commands::SetUniform1i("u_Material.diffuseMap", 10);
	Renderer::Commands::SetUniform1i("u_Material.specularMap", 11);
	Renderer::Commands::SetUniform1i("u_Material.emissiveMap", 12);
	Renderer::Commands::SetUniform1f("u_Material.shininess", 64.f);
	Renderer::Commands::SetUniform1f("u_Material.specularStrength", 1.0f);
	Renderer::Commands::SetUniform1f("u_Material.alpha", 1.0f);//TODO: OIT bc alpha is tied to draw order (don't want to bother to distance-sort every object every tick)
	Renderer::Commands::SetUniform1f("u_Material.reflectivity", 0.3f);//temp value for testing, would need a reflection map to be accurate
	Renderer::Commands::SetUniform1f("u_Material.ior", 1.0f);
	Renderer::Commands::SetUniform1i("u_Envmap", 25);//skybox set above (later)

	//TODO: draw every instanced stuff + flush the last batches

	for(const glm::mat4& modelMatrix : modelMatrices){
		Renderer::Commands::SetUniformMat4f("u_Model", modelMatrix);
		glDrawElements(GL_TRIANGLES, cubeMesh.GetIndexCount(), GL_UNSIGNED_INT, (void*)0);
		Renderer::Stats::g_DrawCallCount++;
		Renderer::Stats::g_VertexCount += cubeMesh.GetVertexCount();
	}

	// glBindVertexArray(0);

	/* QUADS:
	m_Vao.Bind();
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (void*)0);
	RendererStats::s_DrawCalls++;
	RendererStats::s_TriCount+=2;
	m_Vao.Unbind();
	 */

	// glDepthFunc(GL_LEQUAL); //default GL_LESS
	// skyboxShader.Bind();
	// skyboxShader.SetUniform1i("u_Skybox", 25);
	// skyboxVao.Bind();
	// glDrawArrays(GL_TRIANGLES, 0, 36);
	// RendererStats::s_DrawCalls++;
	// RendererStats::s_TriCount+=12;
	// skyboxShader.Unbind();
	// glDepthFunc(GL_LESS);
}

void Renderer::EndFrame() {
	// will probably have other stuff here, idk, perhaps some profiling for instance?
    // if(useCustomFb){
    //     screenFramebuffer.Unbind();
    //     screenFramebuffer.Draw(screenQuadShader, 0, appWindow.GetWidth(), appWindow.GetHeight());
    // }
}

//region Init section
static void InitBaseInfo() {
    Renderer::Info::g_GpuDevice = glGetString(GL_RENDERER);
    Renderer::Info::g_GpuDriver = glGetString(GL_VERSION);
    glGetIntegerv(GL_MAX_INTEGER_SAMPLES, &Renderer::Info::g_MaxMsaaSample);
    int majorVersion, minorVersion;
    glGetIntegerv(GL_MAJOR_VERSION, &majorVersion);
    glGetIntegerv(GL_MINOR_VERSION, &minorVersion);

    std::cout << "GPU: " << Renderer::Info::g_GpuDevice << std::endl;
    std::cout << "Driver: " << Renderer::Info::g_GpuDriver << std::endl;
    if (GLAD_GL_ARB_bindless_texture != 0) {
        std::cout << "GL_ARB_bindless_texture is available" << std::endl;
    }
    std::cout << "GL version: " << majorVersion << "." << minorVersion << std::endl;
    std::cout << "MSAA max samples: " << Renderer::Info::g_MaxMsaaSample << std::endl;
    //TODO: don't work anymore bc it uses the "ARB_texture_filter_anisotropic" (not included currently in my generated glad) OR is included in core 4.6
    // float maxAnisotropy;
    // glGetFloatv(GL_MAX_TEXTURE_MAX_ANISOTROPY, &maxAnisotropy);
    // std::cout << "Max anisotropy: " << maxAnisotropy << std::endl;

    // GL_MAX_VERTEX_UNIFORM_COMPONENTS not available with glad it's very strange. Seems like it has been hidden in an extension (https://github.com/floooh/sokol/issues/714) but i have OGL>4.1 tho
    // std::cout << "max uniform count: " << std::endl;
}

static void InitUBOs() {
    glGenBuffers(1, &s_CameraUbo);
    glBindBuffer(GL_UNIFORM_BUFFER, s_CameraUbo);
    glBufferData(GL_UNIFORM_BUFFER, 4*4*4*2, nullptr, GL_DYNAMIC_DRAW); // mat4 is 4N per column, 4 column, so 4*4N, there is two of them. N=4bytes
    glBindBuffer(GL_UNIFORM_BUFFER, 0);
    // We would need to do this for each shader but OpenGL 4.2+ allows to set the binding in the shader uniform block so we don't need it here
    // unsigned int uboIndex = glGetUniformBlockIndex(basicLightingShader.GetHandlerID(), "ViewProjMats");
    // glUniformBlockBinding(basicLightingShader.GetHandlerID(), uboIndex);
    glBindBufferBase(GL_UNIFORM_BUFFER, 0, s_CameraUbo);
    // could have used glBindBufferRange(GL_UNIFORM_BUFFER, 0, ubo, offsetInTheBuffer, sizeInTheBuffer); to use one buffer form multiple different uniform blocks
}

static void InitFramebuffers() {
    //Note: Game settings: "Internal" render scale (like, for upscaling algorithms) & window res/size (which is then scaled with the previous parameter to define the internal FB size)
    const int renderResWidth = 1920, renderResHeight = 1080;//TODO: appWindow.GetWidth/Height() + a callback when window is resized to resize the default fb
	Renderer::Resources::CreateFramebuffer("Default", renderResWidth, renderResHeight, 0);
	Renderer::Resources::CreateFramebuffer("MSAA", renderResWidth, renderResHeight, Renderer::Settings::g_MsaaLevel);
}

static void InitSSBOs() {
    //TODO: pbby like the UBO, now there is no need for all of this i can just do binding=n in the shader file (but perhaps better to keep it shader-specific i don't want to pollute the other ones?)
    // GLuint ssbLocation = glGetProgramResourceIndex(basicLightingShader.GetHandlerID(), GL_SHADER_STORAGE_BLOCK, "u_LightsBuffer");
    unsigned int ssbBinding = 0;
    // glShaderStorageBlockBinding(basicLightingShader.GetHandlerID(), ssbLocation, ssbBinding);
    glGenBuffers(1, &s_LightsSSBO);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, s_LightsSSBO);
    // glBufferStorage(GL_SHADER_STORAGE_BUFFER, lightsBufferBaseSize, nullptr, GL_DYNAMIC_STORAGE_BIT); => immutable (can't resize it)
    glBufferData(GL_SHADER_STORAGE_BUFFER, s_LightsBufferSize, nullptr, GL_DYNAMIC_DRAW);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, ssbBinding, s_LightsSSBO);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
}

static void InitShaders() {
	//TODO(confort): set names as defines or constexprs
	Renderer::Resources::CreateProgram("Unlit", "basicUnlit.vert", "basicUnlit.frag");
	Renderer::Resources::CreateProgram("DoubleTexture", "basicUnlit.vert", "doubleTexture.frag");
	//FIXME: both above needs default uniforms: something to set them at program compilation
	/*
	 * doubleTextureShader.SetUniform1i("u_TextureLower", 0);
	 * doubleTextureShader.SetUniform1i("u_TextureUpper", 1);
	 */
	Renderer::Resources::CreateProgram("ScreenQuad", "basic2DQuad.vert", "basic2DQuad.frag");
	Renderer::Resources::CreateProgram("BasicLighting", "basicLighting.vert", "basicLighting.frag");
	Renderer::Resources::CreateProgram("Skybox", "skybox.vert", "skybox.frag");
	//FIXME(windowsANDlinux): sometimes, it silently crashes after compiling basicGeometry.geom (always after this one), before program creation
	Renderer::Resources::CreateProgram("BasicGeom", "basicGeometry.vert", "basicGeometry.frag", "basicGeometry.geom");
	Renderer::Resources::CreateProgram("Explode", "explode.vert", "basicLighting.frag", "explode.geom");
	Renderer::Resources::CleanShaders();
}
//endregion Init section
