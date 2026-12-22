#pragma once

#include <string>
#include <glm/trigonometric.hpp>
#include <glm/vec3.hpp>

#include "Scene/SceneObject.h"

namespace LightType {
	enum LightType {
		GLOBAL=0, DIRECTIONAL, POINT, SPOTLIGHT, FLASHLIGHT
	};
	inline const std::string g_LightTypeNames[] = { "Global", "Directional", "Point", "Spotlight", "Flashlight" };

	inline const std::string& GetTypeName(const LightType type){ return g_LightTypeNames[type]; }
}

class LightObject : public SceneObject {
public:
	explicit LightObject(SceneObjId objectId, const Geometry::Transform3D& transform={}, LightType::LightType type=LightType::GLOBAL);

	void SetEnabled(const bool enabled) { m_Enabled = enabled; }
	bool IsEnabled() const { return m_Enabled; }

	LightType::LightType GetLightType() const { return m_LightType; };

	void SetAmbientColor(const glm::vec3& color){ m_AmbientColor = color; }
	const glm::vec3& GetAmbientColor() const { return m_AmbientColor; }
	void SetDiffuseColor(const glm::vec3& color){ m_DiffuseColor = color; }
	const glm::vec3& GetDiffuseColor() const { return m_DiffuseColor; }
	void SetSpecularColor(const glm::vec3& color){ m_SpecularColor = color; }
	const glm::vec3& GetSpecularColor() const { return m_SpecularColor; }

	// Attenuation
	void SetConstant(const float constant){ m_Constant = constant; }
	float GetConstant() const { return m_Constant; }

	void SetLinear(const float linear){ m_Linear = linear; }
	float GetLinear() const { return m_Linear; }

	void SetQuadratic(const float quadratic){ m_Quadratic = quadratic; }
	float GetQuadratic() const { return m_Quadratic; }

	// Spotlight radius
	void SetInnerCutOff(const float cutOff){ m_InnerCutOff = cutOff; }
	float GetInnerCutOff() const { return m_InnerCutOff; }
	float GetComputedInnerCutOff() const { return glm::cos(glm::radians(m_InnerCutOff)); }

	void SetOuterCutOff(const float cutOff){ m_OuterCutOff = cutOff; }
	float GetOuterCutOff() const { return m_OuterCutOff; }
	float GetComputedOuterCutOff() const { return glm::cos(glm::radians(m_OuterCutOff)); }

	void ImGuiDebugDraw() override;

private:
	bool m_Enabled = 1;

	LightType::LightType m_LightType;
	// Global = position (transform pos)
	// Directional = direction (transform rot)
	// Point = pos + attenuation
	// Spotlight = pos + dir + radius
	// Flashlight = spotlight but pos/dir are retrieved from a tracked camera (Camera ptr?)

	glm::vec3 m_AmbientColor = {0,0,0};
	glm::vec3 m_DiffuseColor = {1,1,1};
	glm::vec3 m_SpecularColor = {1,1,1};

	// Attenuation parameters
	float m_Constant = 1.0f;
	float m_Linear = 0.225f;
	float m_Quadratic = 0.032f;

	// Spotlight radius
	float m_InnerCutOff = 12.5f; // angle in degree of the light cone
	float m_OuterCutOff = 17.5f; // same but upper for some fading between lit/unlit part (smooth edges)
};