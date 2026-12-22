#include <iostream>
#include <memory>
#include <string>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <imgui/imgui.h>
#include <imgui/imgui_impl_glfw.h>
#include <imgui/imgui_impl_opengl3.h>
#include <stb/stb_image.h>

#include "Asset/ModelLoader.h"
#include "ApplicationWindow.h"
#include "Asset/AssetsManager.h"
#include "GlobalUtil.h"
#include "Input.h"
#include "Rendering/Renderer.h"
#include "Rendering/RendererCommands.h"
#include "Rendering/Resources/VertexArray.h"
#include "Rendering/Resources/VertexBuffer.h"
#include "Scene/Scene.h"

//NOTE: many TODOs are more like notes for future projects rather than trying to add them all in this one. I really want to finish learnopengl.com tutorials next
//and from there I may go and rewrite another engine entirely (after this big refactor that was close to a rewrite, yes)

//TODO: proper logger because logging takes so much time it's useful to be able to be able to partially turn it off quickly

//TODO: surface scattering: light goes through objects (and can scatter+exits at a diff point) => use for translucent object, like curtains (currently lit on one side), ears, etc

//TODO: textures: bypass 32 slots limit: bindless, sparse textures?, atlas map (3D texture atlas), tile map
	//old memo (idk what i meant there, texture arrays perhaps?): Also, could be a sampler2D array, each vertex has a texIndex, and each frame glBindTextureUnit?

//TODO: check how can i replace int/unsigned int by size_t/uint32_t/etc everywhere

int main(){
    const std::u8string workingDir = FileUtil::g_WorkingDir.u8string();
    std::cout << "Working dir: " << std::string(workingDir.begin(), workingDir.end()) << std::endl;

    ApplicationWindow appWindow("Hello OpenGL "+std::string(BUILD_VERSION), 1080, 720);

    Renderer::Init();

    //FIXME(camera): on windows (cross-compile build via mingw at least, idk with native msvc), the camera spawns looking up

    Scene* activeScene = nullptr;
    Scene cubesScene;
    //TODO UN EQUIVALENT DE cubes.reserve(11) sur le vector m_Objects de la scène!!!;
    std::vector<std::reference_wrapper<SceneObject>> temp;//i want to die but i have no other way to set such rotations below
    temp.reserve(11);
    temp.emplace_back(cubesScene.AddObject(SceneObjType::MODEL, {.position=glm::vec3(0.0f,  0.0f,  0.0f)}));
    temp.emplace_back(cubesScene.AddObject(SceneObjType::MODEL, {.position=glm::vec3(2.0f,  5.0f, -15.0f)}));
    temp.emplace_back(cubesScene.AddObject(SceneObjType::MODEL, {.position=glm::vec3(-1.5f, -2.2f, -2.5f)}));
    temp.emplace_back(cubesScene.AddObject(SceneObjType::MODEL, {.position=glm::vec3(-3.8f, -2.0f, -12.3f)}));
    temp.emplace_back(cubesScene.AddObject(SceneObjType::MODEL, {.position=glm::vec3(2.4f, -0.4f, -3.5f)}));
    temp.emplace_back(cubesScene.AddObject(SceneObjType::MODEL, {.position=glm::vec3(-1.7f,  3.0f, -7.5f)}));
    temp.emplace_back(cubesScene.AddObject(SceneObjType::MODEL, {.position=glm::vec3(1.3f, -2.0f, -2.5f)}));
    temp.emplace_back(cubesScene.AddObject(SceneObjType::MODEL, {.position=glm::vec3(1.5f,  2.0f, -2.5f)}));
    temp.emplace_back(cubesScene.AddObject(SceneObjType::MODEL, {.position=glm::vec3(1.5f,  0.2f, -1.5f)}));
    temp.emplace_back(cubesScene.AddObject(SceneObjType::MODEL, {.position=glm::vec3(-1.3f,  1.0f, -1.5f)}));
    temp.emplace_back(cubesScene.AddObject(SceneObjType::MODEL, {.position=glm::vec3(0.0f, 1.5f, 0.0f)}));
    for(size_t i = 0; i < temp.size(); i++){
        SceneObject& obj = temp[i];
        float angle = 20.0f*i;
        obj.SetEulerRotation(glm::vec3(angle, angle * 0.3, angle * 0.5));
    }
    temp.clear();

    auto& l1 = cubesScene.AddLight(LightType::GLOBAL, {.position=glm::vec3(0.0f, 0.0f, 0.0f)});
    l1.SetAmbientColor(glm::vec3(0.01f)); l1.SetDiffuseColor(glm::vec3(0.8f, 0.5f, 0.0f)); l1.SetSpecularColor(glm::vec3(0.5f));
    auto& l2 = cubesScene.AddLight(LightType::DIRECTIONAL, {.rotation=glm::vec3(0.0f, 1.0f, 0.0f)});
    l2.SetAmbientColor(glm::vec3(0.01f)); l2.SetDiffuseColor(glm::vec3(0.8f, 0.5f, 0.9f)); l2.SetSpecularColor(glm::vec3(0.5f));//pink
    auto& l3 = cubesScene.AddLight(LightType::DIRECTIONAL, {.rotation=glm::vec3(0.0f, 0.0f, 1.0f)});
    l3.SetAmbientColor(glm::vec3(0.01f)); l3.SetDiffuseColor(glm::vec3(0.8f, 0.9f, 0.0f)); l3.SetSpecularColor(glm::vec3(0.5f));//yellow-green
    auto& l4 = cubesScene.AddLight(LightType::POINT, {.position=glm::vec3(0.7f, 0.2f, 2.0f)});
    l4.SetAmbientColor(glm::vec3(0.01f)); l4.SetDiffuseColor(glm::vec3(0.8f, 0.2f, 0.0f)); l4.SetSpecularColor(glm::vec3(0.5f));
    auto& l5 = cubesScene.AddLight(LightType::POINT, {.position=glm::vec3(2.3f, -3.3f, -4.0f)});
    l5.SetAmbientColor(glm::vec3(0.01f)); l5.SetDiffuseColor(glm::vec3(0.8f, 0.1f, 0.4f)); l5.SetSpecularColor(glm::vec3(0.5f));
    auto& l6 = cubesScene.AddLight(LightType::POINT, {.position=glm::vec3(-4.0f, 2.0f, -12.0f)});
    l6.SetAmbientColor(glm::vec3(0.01f)); l6.SetDiffuseColor(glm::vec3(0.0f, 0.4f, 0.0f)); l6.SetSpecularColor(glm::vec3(0.5f));
    auto& l7 = cubesScene.AddLight(LightType::POINT, {.position=glm::vec3(0.0f, 0.0f, -3.0f)});
    l7.SetAmbientColor(glm::vec3(0.01f)); l7.SetDiffuseColor(glm::vec3(0.0f, 0.5f, 0.9f)); l7.SetSpecularColor(glm::vec3(0.5f));
    auto& l8 = cubesScene.AddLight(LightType::SPOTLIGHT, {.position=glm::vec3(0.0f, 0.0f, 2.0f), .rotation=glm::vec3(0.0f, 0.0f, -1.0f)});
    l8.SetAmbientColor(glm::vec3(0.01f)); l8.SetDiffuseColor(glm::vec3(0.2f, 0.5f, 0.8f)); l8.SetSpecularColor(glm::vec3(0.5f));//blue
    auto& l9 = cubesScene.AddLight(LightType::SPOTLIGHT, {.position=glm::vec3(2.3f, -3.3f, -4.0f), .rotation=glm::vec3(-0.3f, 0.3f, 0.3f)});
    l9.SetAmbientColor(glm::vec3(0.01f)); l9.SetDiffuseColor(glm::vec3(0.5f, 0.0f, 0.4f)); l9.SetSpecularColor(glm::vec3(0.5f));//magenta
    auto& l10 = cubesScene.AddLight(LightType::SPOTLIGHT, {.position=glm::vec3(-4.0f, 2.0f, -12.0f), .rotation=glm::vec3(0.9f, 0.3f, -0.2f)});
    l10.SetAmbientColor(glm::vec3(0.01f)); l10.SetDiffuseColor(glm::vec3(0.7f, 0.5f, 0.2f)); l10.SetSpecularColor(glm::vec3(0.5f));//orange

    // Scene sponzaScene = std::move(cubesScene);
    //TODO: add again the possibility of having 2D draw on screen like HUD => the 2D shader is baaack (pos/color/uv)
    // Quad quad(glm::vec3(0.0f)/*, glm::vec4(0.3f, 0.0f, 0.8f, 1.f)*/);
    // quad.SetEulerRotation(glm::vec3(-35.0f, 0.0f, 0.0f));
    // quad.SetScale(glm::vec3(0.5f));

	//TODO(later bc i'm fucking late): just a LoadTexture(name, url) perhaps?
    std::string imgData = Curl::GetRemoteData("https://media.tenor.com/H-5K98Y4FhQAAAAM/cat-buh.gif");
    std::string imgData2 = Curl::GetRemoteData("https://pbs.twimg.com/media/HBkHsm6bUAAAkXO?format=jpg&name=4096x4096");
	Assets::Loader::LoadTexture("HuhCat", (unsigned char *)imgData.c_str(), imgData.size());//bind 0
	Assets::Loader::LoadTexture("SilverWolf", (unsigned char *)imgData2.c_str(), imgData2.size());//bind 1
	Assets::Loader::LoadTexture("White", "1x1_white.png");//bind 5
    Assets::Loader::LoadTexture("Window", "window.png");//bind 2
    Assets::Loader::LoadTexture("CrateDiffuse", "container_diffuse.png");//bind 10
    Assets::Loader::LoadTexture("CrateSpecular", "container_specular.png");//bind 11
    Assets::Loader::LoadTexture("CrateEmissive", "container_emissive.png");//bind 12
	Renderer::Commands::BindTexture("White", 5);
	Renderer::Commands::BindTexture("CrateDiffuse", 10);
	Renderer::Commands::BindTexture("CrateSpecular", 11);
	Renderer::Commands::BindTexture("CrateEmissive", 12);

    /*SPOTLIGHT TEST(archive of the pre-refactor lol):
    basicLightingShader.Bind();
    Texture spotlightTexture("assets/textures/test2.png");
    spotlightTexture.Bind(5);
    basicLightingShader.SetUniform1i("u_SpotlightTexture", 5);
    basicLightingShader.Unbind();*/

    //TODO: everything below to be refactored

    // Model loading tests
    // Model customModel("assets/models/columbina/columbina.obj", 0);
    Model backpackModel("assets/models/backpack/backpack.obj", 1); // size is insane, x0.1
    Model customModel("assets/models/sponza-glTF/Sponza.gltf", 0); // x1 size nice
    // Model customModel("assets/models/sponza/sponza.obj", 0); // size is FREAKING insane, x0.01, and yet length is +5m compared to sponza-glTF x1

    /* Cubemap tests */
    const std::string skyboxAssetsPath = "assets/textures/skybox/";
    unsigned int skyboxTexture;
    glGenTextures(1, &skyboxTexture);
    glActiveTexture(GL_TEXTURE25);
    glBindTexture(GL_TEXTURE_CUBE_MAP, skyboxTexture);
    int width, height, bytesPerChannel;
    unsigned char* data;
    stbi_set_flip_vertically_on_load(0);
    for (int i = 0; i < 6; i++)
    {
        data = stbi_load((skyboxAssetsPath + std::to_string(i) + std::string(".jpg")).c_str(), &width, &height, &bytesPerChannel, 0);
        if (data)
        {
            //Note: neg_z = front / make it that way in the files
            glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
            stbi_image_free(data);
        } else{
            std::cerr << "Skybox texture " << std::to_string(i) << " couldn't be loaded." << std::endl;
            glDeleteTextures(1, &skyboxTexture);
        }
    }
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    // Don't forget to delete the texture once it'll be implemented as a class

    //TODO: I'm dying seeing this, I need to clean it with a IBO in the future
    float skyboxVertices[] = {
        // positions
        -1.0f, -1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,

        -1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,

         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,

        -1.0f,  1.0f, -1.0f,
        -1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,

        -1.0f,  1.0f, -1.0f,
         1.0f,  1.0f, -1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f, -1.0f,

        -1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
         1.0f, -1.0f,  1.0f
    };
    VertexArray skyboxVao;
    VertexBuffer skyboxVbo(skyboxVertices, sizeof(skyboxVertices));
    VertexLayout skyboxLayout;
    skyboxLayout.AddAttr<float>(3);
    skyboxVao.ApplyLayout(skyboxVbo, skyboxLayout);
    skyboxVao.Unbind();
    skyboxVbo.Unbind();
    /* ------CUBEMAP------- */

    // Test geometry shaders
    float points[] = {
        -0.5f,  0.5f, 1.0f, 0.0f, 0.0f, // top-left
         0.5f,  0.5f, 0.0f, 1.0f, 0.0f, // top-right
         0.5f, -0.5f, 0.0f, 0.0f, 1.0f, // bottom-right
        -0.5f, -0.5f, 1.0f, 1.0f, 0.0f  // bottom-left
    };
    VertexArray geomVao;
    VertexBuffer geomVbo(points, sizeof(points));
    VertexLayout geomLayout;
    geomLayout.AddAttr<float>(2);
    geomLayout.AddAttr<float>(3);
    geomVao.ApplyLayout(geomVbo, geomLayout);
    geomVao.Unbind();
    geomVbo.Unbind();
    //----------GEOM------------

    // ImGui variables (most of them)
    int tab = 0;
    int selectedItem = -1;

    double lastTime = glfwGetTime();
    // Graphics settings for fps: [SET/UNLIMITED/VSYNC]
    int fpsLimit = 60;
    double deltaTimeLimit = 1.0 / fpsLimit;
    bool unlimitedFPS = 0;
    if (unlimitedFPS || fpsLimit != 60) appWindow.ToggleVsync(); // Toggle off V-Sync

    // Average fps
    int averageFps = 0;
    const size_t avgBufferSize = 50;
    unsigned int avgBufferPtr = 0;
    float avgBuffer[avgBufferSize] = { 0 };

    // Shader that will be the one in charge of the lighting: can be switch to the exploded version for testing
    // bool explodedView = 0;

    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glPointSize(3);

    while (!appWindow.ShouldClose()){
        /* Poll for and process events */
        glfwPollEvents();

        if (glfwGetWindowAttrib((GLFWwindow*)appWindow.GetWindowPointer(), GLFW_ICONIFIED) != 0){
            ImGui_ImplGlfw_Sleep(10);
            continue;
        }

        /* DeltaTime into [Vsync/Set/Unlimited]-FPS based render */
        bool vSync = appWindow.IsVsync();
        double currentTime = glfwGetTime();
        double deltaTime = currentTime - lastTime;

        if (vSync || (!vSync && !unlimitedFPS && deltaTime >= deltaTimeLimit) || unlimitedFPS){
            /* Fps counter */
            float fps = 1 / deltaTime;
            double msPerFrame = 1000.0 / fps;

            avgBuffer[avgBufferPtr++] = fps;
            if (avgBufferPtr >= avgBufferSize) avgBufferPtr = 0;
            averageFps = 0;
            for (float v : avgBuffer) averageFps += v;
            averageFps /= avgBufferSize; /*if using msPerFrame: averageFps = 1000 * avgBufferSize / averageFps;*/

            std::string windowTitle =
                "Hello OpenGL (FPS: " + std::to_string(fps) + " (avg:" + std::to_string(averageFps) + ") - " + std::to_string(msPerFrame) + "ms) DeltaTime:" + std::to_string(deltaTime);

            //appWindow.SetTitle(windowTitle); crashes waybar on hyprland lmao
            lastTime = currentTime;

            /* Hot-reload shaders */
            //TODO: watch shader files and reload only if modified bc holy shit it spams the console so much (+ it'd avoid forgetting to add a new shader here..)
            if (Input::isKeyDown(GLFW_KEY_R)){
                //TODO: to avoid setting again the uniforms, either fix my bad code needing for them to be set (lol), or backup the already set uniforms and set them back auto after reloading
            }
            appWindow.Update();

            // activeScene->Update(deltaTime);
            cubesScene.Update(deltaTime);

            /* Render */
            Renderer::BeginFrame();

            // geometry shader tests
            // geometryShader.Bind();
            // geomVao.Bind();
            // glDrawArrays(GL_POINTS, 0, 4);
            // add stats but hmmm the geom shader is adding vertices as triangles
            //----------------------

            Renderer::DrawScene(cubesScene);

            // doubleTextureShader.Bind();
            // doubleTextureShader.SetUniform1f("u_Time", currentTime);

            // My eyes are bleeding with all of these duplicated lines but it'll be changed soon (it's just the Cube/Square implementation should be rewritten it's bad but idc for now)
            // glm::mat4 model = quad.GetModelMatrix();
            // doubleTextureShader.SetUniformMat4f("u_Model", model);
            // doubleTextureShader.SetUniformVec4f("u_DynamicColor", quad.GetColor());
            // quad.Draw();
            // doubleTextureShader.Unbind();

            //[here was the lights + uniforms for the cube scene]

            //Everything below: very bad because it's not instanced rendering
            /*if (SPONZA_MAP)
            {
                drawingShader.SetUniform1i("u_Envmap", 25);

                model = glm::mat4(1.0f);
                // model = glm::translate(model, glm::vec3(0.0f, -1.0f, 0.0f));
                model = glm::scale(model, glm::vec3(1.0f));
                // model = glm::rotate(model, glm::radians(0.0f), glm::vec3(0.0f, 0.0f, 1.0f));
                // MVP = projection * view * model;
                drawingShader.SetUniformMat4f("u_Model", model);
                // drawingShader.SetUniformMat4f("u_MVP", MVP);
                customModel.Draw(drawingShader);

                model = glm::mat4(1.0f);
                model = glm::translate(model, glm::vec3(0.0f, 3.0f, 0.0f));
                model = glm::scale(model, glm::vec3(0.1f));
                // model = glm::rotate(model, glm::radians(0.0f), glm::vec3(0.0f, 0.0f, 1.0f));
                // MVP = projection * view * model;
                drawingShader.SetUniformMat4f("u_Model", model);
                // drawingShader.SetUniformMat4f("u_MVP", MVP);
                backpackModel.Draw(drawingShader);
            }*/
            {
                // Stencil testing experimentation: object outlining (based on learnopengl.com but edited because disabling depth testing caused issues with the light cubes
                /*if (enableOutline)
                {
                    glStencilMask(0xFF);
                    glStencilFunc(GL_ALWAYS, 1, 0xFF);
                    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
                }
                [here was the for-loop of cubes into #draw]*/
            }
            // drawingShader.Unbind();
            /*basicUnlitShader.Bind();
            if (!SPONZA_MAP)
            {
                if (enableOutline)
                {
                    glDepthFunc(GL_ALWAYS);
                    glStencilMask(0x00);
                    glStencilFunc(GL_NOTEQUAL, 1, 0xFF);

                    basicUnlitShader.SetUniformVec4f("u_DynamicColor", outlineColor);
                    for (unsigned int i = 0; i < cubes.size(); i++)
                    {
                        Cube* cube = cubes[i].get();
                        if(!cube) continue;
                        float angle = 20.0f * i;
                        cube->SetEulerRotation(glm::vec3(angle, angle * 0.3, angle * 0.5));
                        model = cube->GetModelMatrix();
                        model = glm::scale(model, glm::vec3(1.1f));
                        basicUnlitShader.SetUniformMat4f("u_Model", model);
                        cube->Draw();
                    }
                    glDepthFunc(GL_LESS);
                    glStencilMask(0xFF);
                    glStencilFunc(GL_ALWAYS, 1, 0xFF);
                    // Both below not needed but I prefer resetting
                    glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
                    glClear(GL_STENCIL_BUFFER_BIT);
                }
            }*/

            /*for(unsigned int i = 0; i < lightsList.size(); i++)
            {
                LightSource* light = lightsList[i].get();//lights[i];
                if(!light) continue;
                if(light->IsToggled()) light->DrawDebugCube(basicUnlitShader, view, projection);
            }
            basicUnlitShader.Unbind();*/

            Renderer::EndFrame();

            ImGui_ImplOpenGL3_NewFrame();
            ImGui_ImplGlfw_NewFrame();
            ImGui::NewFrame();
            {
                ImGui::BeginTabBar("Info");
                const Camera& camera = cubesScene.GetCamera();
                const glm::vec3& camPos = camera.GetPosition();
                ImGui::Text("Camera:");
                ImGui::Text("%.2f;%.2f;%.2f (%.2f;%.2f)", camPos.x, camPos.y, camPos.z, camera.GetYaw(), camera.GetPitch());
                ImGui::Text("FOV: %.1f", camera.GetFOV());
                float imguiFps = ImGui::GetIO().Framerate;
                ImGui::Text("Avg: %.3f ms/frame (%.1f FPS)[%.1iFPS/%.1fms]", 1000.0 / imguiFps, imguiFps, averageFps, msPerFrame);
                // ImGui::Text("Internal resolution: %dx%d", screenFramebuffer.GetWidth(), screenFramebuffer.GetHeight());
                ImGui::Text("Draw calls: %d ; Vertex count: %d", Renderer::Stats::g_DrawCallCount, Renderer::Stats::g_VertexCount);
                ImGui::EndTabBar();
                /*ImGui::Begin("Scene editor");
                ImGui::BeginTabBar("Objects");
                if (ImGui::BeginTabItem("Lights"))
                {
                    if (ImGui::Button("Add Light"))
                    {
                        lightsList.emplace_back(std::make_unique<PointLight>(glm::vec3(0.0f), glm::vec3(0.2f), glm::vec3(0.5f), glm::vec3(1.0f)));
                    }
                    ImGui::SameLine();
                    if (ImGui::Button("Remove Light"))
                    {
                        if (selectedItem != -1 && selectedItem<lightsList.size())
                        {
                            lightsList.erase(lightsList.begin() + selectedItem);
                        }
                    }
                    ImGui::BeginTabBar("lightsseparator");
                    ImGui::EndTabBar();
                    //for (int i = 0; i < sizeof(lights) / sizeof(LightSource*); i++)
                    for (unsigned int i = 0; i < lightsList.size(); i++)
                    {
                        if (ImGui::Button((GetTypeString(/*lights#1#lightsList[i]->GetType()) + "Light " + std::to_string(i)).c_str()))
                        {
                            if (selectedItem == i) selectedItem = -1;
                            else selectedItem = i;
                        }
                        if (selectedItem == i)
                        {
                            /*lights#1#lightsList[selectedItem]->ImGuiDebugDraw();
                        }
                    }
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem("Cubes"))
                {
                    if (ImGui::Button("Add Cube"))
                    {
                        cubes.emplace_back(std::make_unique<Cube>(glm::vec3(0.0f)));
                    }
                    ImGui::SameLine();
                    if (ImGui::Button("Remove Cube"))
                    {
                        if (selectedItem != -1 && selectedItem < cubes.size())
                        {
                            cubes.erase(cubes.begin() + selectedItem);
                        }
                    }
                    ImGui::BeginTabBar("cubesseparator");
                    ImGui::EndTabBar();
                    for (unsigned int i = 0; i < cubes.size(); i++)
                    {
                        if (ImGui::Button(("Cube " + std::to_string(i)).c_str()))
                        {
                            if (selectedItem == i) selectedItem = -1;
                            else selectedItem = i;
                        }
                        if (selectedItem == i)
                        {
                            Cube* cube = cubes[selectedItem].get();
                            if (!cube) continue;
                            glm::vec3 cubePos(cube->GetPosition());
                            glm::vec3 cubeRot(cube->GetEulerRotation());
                            glm::vec3 cubeScale(cube->GetScale());
                            if (ImGui::SliderFloat3("Position", &cubePos[0], -150.0f, 150.0f)) cube->SetPosition(cubePos);
                            if (ImGui::SliderFloat3("Rotation", &cubeRot[0], -360.0f, 360.0f)) cube->SetEulerRotation(cubeRot);
                            if (ImGui::SliderFloat3("Scale", &cubeScale[0], 0.5f, 10000.0f)) cube->SetScale(cubeScale);
                            //ImGui::SliderFloat("SpecShininess", &mat1.GetSpecularShininess(), 0.0f, 512.0f);
                        }
                    }
                    ImGui::EndTabItem();
                }
                ImGui::EndTabBar();
                ImGui::End();*/
                /*ImGui::Begin("Settings");
                float camSpeed[] = { camera.GetHorizontalSpeed(), camera.GetVerticalSpeed() };
                if (ImGui::SliderFloat2("CamSpeed", camSpeed, 0.0f, 1000.0f))
                {
                    camera.SetHorizontalSpeed(camSpeed[0]);
                    camera.SetVerticalSpeed(camSpeed[1]);
                }
                ImGui::Checkbox("Fog", &enableFog);
                if(enableFog){
                    ImGui::SliderFloat("FogMin", &fogMinDist, 0.0f, 1000.0f);
                    ImGui::SliderFloat("FogMax", &fogMaxDist, 0.0f, 1000.0f);
                }
                ImGui::Combo("Visual debug", &visualDebugMode, visualDebugList, IM_ARRAYSIZE(visualDebugList));
                ImGui::Checkbox("Cube outline", &enableOutline);
                if (enableOutline) ImGui::ColorEdit4("Outline", &outlineColor[0]);
                if(ImGui::Checkbox("Exploded view", &explodedView)) drawingShaderPtr = explodedView ? &explodeShader : &basicLightingShader;
                if (ImGui::Checkbox("VSync", &vSync)) appWindow.ToggleVsync();
                if (!vSync)
                {
                    ImGui::Checkbox("Unlimited FPS", &unlimitedFPS);
                    if(!unlimitedFPS)
                    {
                        ImGui::SameLine();
                        if(ImGui::SliderInt("FPS limit", &fpsLimit, 1.0, 200.0)) deltaTimeLimit = 1.0 / fpsLimit;
                    }
                }
                if (ImGui::ColorEdit3("ClearColor", &clearColor[0])) glClearColor(clearColor.r, clearColor.g, clearColor.b, 1.0f);
                ImGui::Checkbox("Use custom framebuffer", &useCustomFb);
                if(useCustomFb){
                    if(ImGui::InputInt("FbWidth", &renderResWidth)) screenFramebuffer.Resize(renderResWidth*renderScale, renderResHeight*renderScale);
                    if(ImGui::InputInt("FbHeight", &renderResHeight)) screenFramebuffer.Resize(renderResWidth*renderScale, renderResHeight*renderScale);
                    if(ImGui::SliderFloat("FbRenderScale", &renderScale, 0.0f, 10.0f)) screenFramebuffer.Resize(renderResWidth*renderScale, renderResHeight*renderScale);
                    if(ImGui::Checkbox("MSAA", &enableMsaa)) {
                        //TODO: idk if it may mess up with ImGui or actually being applied for the framebuffer
                        if(enableMsaa) glEnable(GL_MULTISAMPLE);
                        else glDisable(GL_MULTISAMPLE);
                    }
                    if(enableMsaa) if(ImGui::SliderInt("FbMSAALevel", &msaaLevel, 0, msaaMaxSample)) screenFramebuffer.SetMsaaLevel(msaaLevel);
                }
                ImGui::End();*/
            }
            ImGui::Render();
            ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

            /* Swap front and back buffers */
            glfwSwapBuffers((GLFWwindow*)appWindow.GetWindowPointer());
        }
    }
}
