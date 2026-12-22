#include "LightObject.h"

LightObject::LightObject(const SceneObjId objectId, const Geometry::Transform3D& transform, const LightType::LightType type)
	: SceneObject(objectId, SceneObjType::LIGHT, transform), m_LightType(type) {

	m_ModelId = 1; //FIXME(urgent): set as the model id for cube so that debug draw is the cube? (perhaps wont be needed)
	SetScale(glm::vec3(type==LightType::GLOBAL ? 0.75 :
						type==LightType::DIRECTIONAL ? 0.5 :
						type==LightType::POINT ? 0.1 :
						type==LightType::SPOTLIGHT ? 0.25 : 1));
}

void LightObject::ImGuiDebugDraw() {
	SceneObject::ImGuiDebugDraw();
	/* FIXME(imgui): add light debug parameters */
	/*
	* LightSource
	ImGui::Checkbox("Toggle", &m_Toggle);
	ImGui::ColorEdit3("AmbientColor", &m_AmbientColor[0]);
	ImGui::ColorEdit3("DiffuseColor", &m_DiffuseColor[0]);
	ImGui::ColorEdit3("SpecularColor", &m_SpecularColor[0]);
	 * GlobalLight
	ImGui::SliderFloat3("Position", &m_Position[0], -15.0f, 15.0f);
	 * DirectionalLight (also, when direction updated, its positon was set to vec3(10)*dir to have it on a circle around 0;0;0
	ImGui::SliderFloat3("Direction", &m_Direction[0], -1.0f, 1.0f);
	* PointLight (called GlobalLight too for pos)
	float* var[] = { &m_Linear, &m_Quadratic };
	ImGui::SliderFloat2("Attenuation", var[0], 0.0f, 2.0f);
	 * Spotlight
	ImGui::SliderFloat3("Position", &m_Position[0], -15.0f, 15.0f);
	ImGui::SliderFloat3("Direction", &m_Direction[0], -1.0f, 1.0f);
	ImGui::SliderFloat("InnerCutOff", &m_InnerCutOff, 0.0f, 180.0f);
	ImGui::SliderFloat("OuterCutOff", &m_OuterCutOff, 0.0f, 180.0f);
	 *
	 */
}
