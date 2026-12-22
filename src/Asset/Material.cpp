#include "Material.h"

#include <string>

#include "Rendering/RendererCommands.h"

Material::Material() {
	// std::cout << "material constructor" << std::endl;
}

Material::~Material() {}

void Material::Upload() const {
	// TODO: fucking move this out of here
	Renderer::Commands::SetUniformVec3f("u_Material.ambientColor", m_AmbientColor);
	Renderer::Commands::SetUniformVec3f("u_Material.diffuseColor", m_DiffuseColor);
	Renderer::Commands::SetUniformVec3f("u_Material.specularColor", m_SpecularColor);
	Renderer::Commands::SetUniformVec3f("u_Material.emissiveColor", m_EmissiveColor);
	Renderer::Commands::SetUniform1f("u_Material.shininess", m_SpecularShininess);
	Renderer::Commands::SetUniform1f("u_Material.specularStrength", m_SpecularStrength);

	Renderer::Commands::SetUniform1i("u_Material.hasDiffuse", HasDiffuseTexture());
	Renderer::Commands::SetUniform1i("u_Material.hasSpecular", HasSpecularTexture());
	Renderer::Commands::SetUniform1i("u_Material.hasEmissive", HasEmissiveTexture());
	// Warning: no uniform set for texture samplers here (bc we don't know the binding index)

	Renderer::Commands::SetUniform1f("u_Material.alpha", m_Alpha);
	Renderer::Commands::SetUniform1f("u_Material.reflectivity", m_Reflectivity);
	Renderer::Commands::SetUniform1f("u_Material.ior", m_IOR);
}
