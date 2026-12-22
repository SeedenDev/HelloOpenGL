#pragma once
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

namespace RenderData {
	// Attributes an in vertex attributes
	struct ModelAttributesData {
		unsigned int renderID, matID; //Still have to design this better, but it's unused for now, waiting for batching&instancing
		/*
		 * Memo:
		 * for render id, it would be the index of the model (actual mesh) in the model (transform) matrix SSBO?
		 *						either this, either 4xvec4 as attributes (splitting the model mat4), either compute world pos (etc) on CPU (DOUBT)
		 * for materials, either this ID = index in the mat ssbo, either set the mat as raw uniforms and 1 draw call = 1 material (meh), either UBO instead of SSBO
		 *				SSBO and UBO are kinda the same, but SSBO can be slower to read from, and 16KB should be enough for an array of the material struct
		 *				however, if one material is used by so many stuff that indeed it would take a whole batch, maybe raw uniforms may be even better?
		 *					okay, but still using a UBO without an array is better than raw uniforms, so create one buffer for all materials, then range-bind it
		 *					to only switch to the material needed for this draw call
		 *					(wiki: "Switching between uniform buffer bindings is typically faster than switching dozens of uniforms in a program")
		 */
	};
	struct LightDebugData {
		glm::mat4 modelMatrix;
		glm::vec3 debugColor;
	};
	struct LightSSBOData {//FIXME(later): perhaps find a better alignment to get rid of a;b
		glm::vec4 position = glm::vec4(0.0f);
		glm::vec4 direction = glm::vec4(1.0f);
		glm::vec4 ambient = glm::vec4(0.2f);
		glm::vec4 diffuse = glm::vec4(0.5f);
		glm::vec4 specular = glm::vec4(0.8f);
		float constant = 0.0f;
		float linear = 0.0f;
		float quadratic = 0.0f;
		float innerCutOff = 0.0f;
		float outerCutOff = 0.0f;
		float type = 0;
		float a = 0;
		float b = 0;
	};
	// probably a model and mat ssbo data struct
}
