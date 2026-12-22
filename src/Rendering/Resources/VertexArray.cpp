#include "VertexArray.h"

#include <glad/glad.h>

VertexArray::VertexArray(){
	unsigned int vao;
	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);

	m_HandlerID = vao;
}

VertexArray::~VertexArray(){
	glDeleteVertexArrays(1, &m_HandlerID);
}

void VertexArray::ApplyLayout(const VertexBuffer& vbo, const VertexLayout& vLayout) const {
	Bind();
	vbo.Bind();
	for(const VertexAttribute& attr : vLayout.GetAttributes()){
		glVertexAttribPointer(attr.location, attr.count, attr.type, attr.normalized, vLayout.GetStride(), (void*) attr.offset);
		glEnableVertexAttribArray(attr.location);
	}
	Unbind();
	vbo.Unbind();
}

void VertexArray::Bind() const {
	glBindVertexArray(m_HandlerID);
}

void VertexArray::Unbind() const {
	glBindVertexArray(0);
}