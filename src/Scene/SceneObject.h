#pragma once

#include "GlobalUtil.h"
#include "ImGuiDebugInterface.h"
#include "Scene/SceneManager.h"

class SceneObject : ImGuiDebugInterface {
public:
	SceneObject(SceneObjId objectId, SceneObjType type);
	SceneObject(SceneObjId objectId, SceneObjType type, const Geometry::Transform3D& transform);
	//FIXME(scene editor) Delete copy and move ctors because we cannot allow duplicated object id. So we create our own copying method. => lmao ok nah i can't bc emplace_back uses them
	//SceneObject(const SceneObject& other) = delete;
	//SceneObject(SceneObject&& other) noexcept = delete;

	void CopyInto(SceneObject& other) const;

	void SetMaterialId(const unsigned int matID){ m_MaterialId = matID; } //TODO: add bounds check (valid ID inside the assets manager) in DEBUG build?
	unsigned int GetMaterialId() const { return m_MaterialId; }
	SceneObjId GetObjectId() const { return m_ObjectId; }
	SceneObjType GetObjectType() const { return m_ObjectType; }

	void SetPosition(const glm::vec3& newPos){ m_Transform.position = newPos; UpdateModelMatrix(); }
	void Translate(const glm::vec3& translation){ m_Transform.position += translation; UpdateModelMatrix(); }
	void SetEulerRotation(const glm::vec3& newRotation){ m_Transform.rotation = newRotation; UpdateModelMatrix(); }
	void RotateEuler(const glm::vec3& rotation){ m_Transform.rotation += rotation; UpdateModelMatrix(); }
	void SetScale(const glm::vec3& newScale){ m_Transform.scale = newScale; UpdateModelMatrix(); }

	const glm::vec3& GetPosition() const { return m_Transform.position; }
	const glm::vec3& GetEulerRotation() const { return m_Transform.rotation; }
	const glm::vec3& GetScale() const { return m_Transform.scale; }
	const glm::mat4& GetModelMatrix() const { return m_ModelMatrix; }

	void ImGuiDebugDraw() override;

protected:
	const SceneObjId m_ObjectId; // ID of the object in its scene
	unsigned int m_ModelId = 0; // ID of the model in the asset manager (0 is none bc ids start at 1 for safety)
	unsigned int m_MaterialId = 0; // ID of the material in the asset manager
	SceneObjType m_ObjectType;
	Geometry::Transform3D m_Transform;
	glm::mat4 m_ModelMatrix;

	void UpdateModelMatrix(){
		m_ModelMatrix = MathUtil::ComputeModelMatrix(m_Transform);
	}
};
