#pragma once

#include "Rendering/GpuData.h"
#include "Rendering/VertexLayout.h"

class OpenGLStaticMesh {
public:
	void UploadData(const std::vector<GPUVertex>& vertices, const std::vector<unsigned int>& indices, const VertexLayout& layout);
	void UploadData(const GPUVertex* vertices, size_t vertexCount, const unsigned int* indices, size_t indexCount, const VertexLayout& layout);
	void Clear();

	unsigned int GetVao() const { return m_Vao; }
	size_t GetVertexCount() const { return m_VertexCount; }
	size_t GetIndexCount() const { return m_IndexCount; }

private:
	unsigned int m_Vao = 0, m_Vbo = 0, m_Ibo = 0;
	size_t m_VertexCount = 0, m_IndexCount = 0;
};

//TODO: dynamic mesh? or change the static to allow for changing data either with DYNAMIC_DRAW or glBufferStorage DYNAMIC STORAGE BIT + reallocate
//(also, GPUVertex is bound to 3D data with normals, that's a bit of a problem)

// size on gpu: vertexCount * sizeof(GPUVertex) (=layout stride) + indexCount*sizeof(unsigned int)