#pragma once

#include <glad/glad.h>
#include <vector>

#include "GLUtil.h"

struct VertexAttribute {
	unsigned int location;
	GLenum type;
	GLint count;
	GLboolean normalized;
	unsigned int offset;
};

class VertexLayout {
public:
	template<typename T>
	void AddAttr(GLint count);

	const std::vector<VertexAttribute>& GetAttributes() const { return m_Attributes; }
	unsigned int GetStride() const { return m_Stride; }

private:
	std::vector<VertexAttribute> m_Attributes;
	unsigned int m_Stride = 0, index = 0;

	void AddAttribute(const GLenum type, const GLint count, const GLboolean normalized) {
		m_Attributes.push_back({index++, type, count, normalized, m_Stride});
		m_Stride += count * GLUtil::GetSizeOfGLType(type);
	}
};