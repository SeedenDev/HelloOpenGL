#include "Scene.h"

#include "ApplicationWindow.h"
#include "Rendering/Renderer.h"

Scene::Scene() : m_Camera(ApplicationWindow::Get().GetAspectRatio()) {
}
Scene::~Scene() {
}

void Scene::Update(const double deltaTime) {
	m_Camera.Update(deltaTime);
    m_Camera.SetAspectRatio(ApplicationWindow::Get().GetAspectRatio()); //TODO: replace with events (very AHH this fucking "singleton")
}

SceneObject* Scene::GetObjectById(const SceneObjId objectId) const {
	const auto& objPtr = std::find_if(m_Objects.begin(), m_Objects.end(), [=](auto& ptr){return ptr->GetObjectId()==objectId; });
	//C++20 style: const auto& objPtr = std::ranges::find_if(m_Objects, [=](auto& ptr){return ptr->GetObjectId()==objectId; });
	return objPtr==m_Objects.end() ? nullptr : objPtr->get();
	// Beginner style ig
	/*for(const std::unique_ptr<SceneObject>& objPtr : m_Objects){
		if(objPtr->GetObjectId()==objectId) return objPtr.get();
	}
	return nullptr;*/
}

// SceneObject& Scene::DuplicateObject(SceneObjId objectId) {
// 	//TODO: get object by id
// 	const SceneObject& obj = *m_Objects[0];
// 	SceneObject& newObj = *m_Objects.emplace_back(NextObjectId(), obj.GetObjectType());
// 	obj.CopyInto(newObj);
// 	return newObj;
// }

SceneObject& Scene::AddObject(const SceneObjType type, const Geometry::Transform3D& transform) {
	return *m_Objects.emplace_back(std::make_unique<SceneObject>(SceneManager::GetNextIdForType(type), type, transform));
}
LightObject& Scene::AddLight(LightType::LightType type, const Geometry::Transform3D& transform){
	return reinterpret_cast<LightObject&>(*m_Objects.emplace_back(std::make_unique<LightObject>(SceneManager::GetNextIdForType(SceneObjType::LIGHT), transform, type)));
}
