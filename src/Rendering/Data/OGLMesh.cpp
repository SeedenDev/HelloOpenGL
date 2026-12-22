#include "OGLMesh.h"

/*
 * Static Mesh
 */
void OpenGLStaticMesh::UploadData(const std::vector<GPUVertex>& vertices, const std::vector<unsigned int>& indices, const VertexLayout& layout) {
	UploadData(vertices.data(), vertices.size(), indices.data(), indices.size(), layout);
}
void OpenGLStaticMesh::UploadData(const GPUVertex* vertices, const size_t vertexCount, const unsigned int* indices, const size_t indexCount, const VertexLayout& layout) {
	if(m_Vao==0) {
		m_VertexCount = vertexCount;
		m_IndexCount = indexCount;
		glGenVertexArrays(1, &m_Vao);
		glBindVertexArray(m_Vao);
		glGenBuffers(1, &m_Vbo);
		glBindBuffer(GL_ARRAY_BUFFER, m_Vbo);
		// or could be glBufferStorage bc static size too?
		glBufferData(GL_ARRAY_BUFFER, vertexCount*sizeof(GPUVertex), vertices, GL_STATIC_DRAW);
		glGenBuffers(1, &m_Ibo);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_Ibo);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, indexCount*sizeof(unsigned int), indices, GL_STATIC_DRAW);

		for(const VertexAttribute& attr : layout.GetAttributes()){
			glVertexAttribPointer(attr.location, attr.count, attr.type, attr.normalized, layout.GetStride(), (void*) attr.offset);
			glEnableVertexAttribArray(attr.location);
		}
		glBindVertexArray(0);
		glBindBuffer(GL_ARRAY_BUFFER, 0);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
	}
	else throw std::runtime_error("Static mesh cannot be modified");
}
void OpenGLStaticMesh::Clear() {
	if(m_Vao!=0) {
		glDeleteVertexArrays(1, &m_Vao);
		glDeleteBuffers(1, &m_Vbo);
		glDeleteBuffers(1, &m_Ibo);
		m_Vao = 0;
		m_Vbo = 0;
		m_Ibo = 0;
	}
}