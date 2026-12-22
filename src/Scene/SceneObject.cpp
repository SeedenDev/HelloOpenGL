#include "SceneObject.h"

SceneObject::SceneObject(const SceneObjId objectId, const SceneObjType type)
	: m_ObjectId(objectId), m_ObjectType(type) {
	UpdateModelMatrix();
}
SceneObject::SceneObject(const SceneObjId objectId, const SceneObjType type, const Geometry::Transform3D& transform)
	: m_ObjectId(objectId), m_ObjectType(type), m_Transform(transform) {
	UpdateModelMatrix();
}

void SceneObject::CopyInto(SceneObject &other) const {
	if(other.GetObjectType()!=m_ObjectType) return;//TODO: assert/warning
	other.m_Transform = m_Transform;
	other.m_MaterialId = m_MaterialId;
	other.m_ModelMatrix = m_ModelMatrix;
}

void SceneObject::ImGuiDebugDraw() {
	ImGui::Text("Object ID: %ud", m_ObjectId);
	if(ImGui::DragFloat3("Position", &m_Transform.position[0])) UpdateModelMatrix();
	if(ImGui::DragFloat3("Rotation", &m_Transform.rotation[0])) UpdateModelMatrix();
	if(ImGui::DragFloat3("Scale", &m_Transform.scale[0])) UpdateModelMatrix();
	ImGui::InputScalar("Material ID", ImGuiDataType_U32, &m_MaterialId);
}
