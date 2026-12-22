#pragma once

#include <vector>
#include <memory>

#include "GlobalUtil.h"
#include "Scene/Camera.h"
#include "SceneObject.h"
#include "Scene/LightObject.h"

class Scene {
public:
    Scene();
    ~Scene();
    Scene(const Scene& other) = delete;
    Scene(Scene&& other) noexcept = delete;

    void Update(double deltaTime);

    SceneObject* GetObjectById(SceneObjId objectId) const;
    // SceneObject& DuplicateObject(SceneObjId objectId);

    SceneObject& AddObject(SceneObjType type, const Geometry::Transform3D& transform);
    LightObject& AddLight(LightType::LightType type, const Geometry::Transform3D& transform);
    // void RemoveObject(SceneObjId objectId);

    const Camera& GetCamera() const { return m_Camera; }//TODO: not sure to keep it mh
	const std::vector<std::unique_ptr<SceneObject>>& GetObjects() const { return m_Objects; }

private:
    //TODO(next project): arena allocator for scene objects: ensure proximity in memory, should be better when iterating through them despite using pointers, right?

    std::vector<std::unique_ptr<SceneObject>> m_Objects;

	/*
	 * memo2:
	 * have some sorting by mats or models? like some prepared data for rendering, here????
	 * so that, for each mat, we batch render all of the objects using this mat (and eventually batch other mats until 31 textures are reached (first is blank white texture))
	 *					"problem" with this approach, on a scene with every model appearing once, there will be plenty of mats, used for a few numbers of meshes
	 * and so that, for each model, we can already prepare a SSBO (its size) that will store the model matrix of every object using this model,
	 *					and so that we can simply add each model matrix with glSubData, upload it all, and INSTANCE render the model with the SSBO
	 *
	 *	another thing is, uploading render data to gpu:
	 *	- either it has to be done each frame for all objects, sadge, but i'm going with this for now
	 *	- either somehow upload only when an object is added, and track it to allow edit and deletion on GPU when edited/deleted in the scene
	 *			so that the render data is created once and kept in VRAM, not recomputed every frame except for stuff that actually changed
	 *			to track it, the scene could store an index in the buffer for each object but bruh, the scene storing GPU-related data, mhm, not its responsability
	 *  - either manage render data on the RAM, but it'd kinda duplicate already existing data in the scene
	 *	the problem I have anyway is, either data have to be prepared every frame, it takes compute time ; either it is prepared and stored in RAM, so it takes
	 *		more memory than it should, and like there is duplicated data, NAH ; either I'll have to think about it more to have a good live-upload/change system Scene<->GPU VRAM
	 */

	/*
	 * just a memo:
	 * perhaps something to setDirty objects, so that in the next frame they'll get reuploaded on the gpu?
	 * scene#GetObjects() in the renderer instead of scene#Draw() that calls the renderer?
	 */

    Camera m_Camera;//for now only one camera
};
