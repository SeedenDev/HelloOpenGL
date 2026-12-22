#pragma once

#include <glm/vec3.hpp>
#include <glm/vec2.hpp>

#include "VertexLayout.h"

struct GPUVertex {
	glm::vec3 position;
	glm::vec3 normal;
	glm::vec2 uv;

	static VertexLayout GetLayout() {
		//TODO: find a way to create it once, and not at each function call (making it static => add the attributes each time the function is called
		VertexLayout layout;
		layout.AddAttr<float>(3);
		layout.AddAttr<float>(3);
		layout.AddAttr<float>(2);
		return layout;
	}
};

inline const GPUVertex CUBE_VERTICES[] = {
    // Back face
	{{0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f}}, // 0 right bottom far
	{{-0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f}}, // 1 left bottom far
	{{-0.5f, 0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f}}, // 2 left top far
	{{0.5f, 0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 1.0f}}, // 3 right top far

	// Front face
	{{-0.5f, -0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}}, // 4 left bottom near
	{{0.5f, -0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}}, // 5 right bottom near
	{{0.5f, 0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}}, // 6 right top near
	{{-0.5f, 0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}}, // 7 left top near

	// Left face
	{{-0.5f, -0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}}, // 8 left bottom far DUP1
	{{-0.5f, -0.5f, 0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}}, // 9 left bottom near DUP4
	{{-0.5f, 0.5f, 0.5f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}}, // 10 left top near DUP7
	{{-0.5f, 0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}}, // 11 left top far DUP2

	// Right face
	{{0.5f, -0.5f, 0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}}, // 12 right bottom near DP5
	{{0.5f, -0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}}, // 13 right bottom far DUP0
	{{0.5f, 0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}}, // 14 right top far DUP3
	{{0.5f, 0.5f, 0.5f}, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}}, // 15 right top near DUP6

	// Bottom face
	{{-0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 1.0f}}, // 16 left bottom far DUP1
	{{0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 1.0f}}, // 17 right bottom far DUP0
	{{0.5f, -0.5f, 0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 0.0f}}, // 18 right bottom near DUP5
	{{-0.5f, -0.5f, 0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 0.0f}}, // 19 left bottom near DUP4

	// Top face
	{{-0.5f, 0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}}, // 20 left top near DUP7
	{{0.5f, 0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}}, // 21 right top near DUP6
	{{0.5f, 0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f}}, // 22 right top far DUP3
	{{-0.5f, 0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 1.0f}} // 23 left top far DUP2
};
inline const unsigned int CUBE_INDICES[] = {
    0, 1, 2,       2, 3, 0,    // Back
    4, 5, 6,       6, 7, 4,    // Front
    8, 9, 10,      10, 11, 8,  // Left
    12, 13, 14,    14, 15, 12, // Right
    16, 17, 18,    18, 19, 16, // Bottom
    20, 21, 22,    22, 23, 20, // Top
};


inline const GPUVertex QUAD_VERTICES[] = {
	//TODO: normals towards the screen (neg z?)
	{{-0.5f, -0.5f, 0.0f}, {}, {0.0f, 0.0f}}, // 0 (bottom-left)
	{{0.5f, -0.5f, 0.0f}, {}, {1.0f, 0.0f}}, // 1 (bottom-right)
	{{0.5f, 0.5f, 0.0f}, {}, {1.0f, 1.0f}}, // 2 (top-right)
	{{-0.5f, 0.5f, 0.0f}, {}, {0.0f, 1.0f}} // 3 (top-left)
};
inline const unsigned int QUAD_INDICES[] = {
    0, 1, 2,
    2, 3, 0
};