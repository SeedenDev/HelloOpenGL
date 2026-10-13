#version 430 core

layout(location = 0) in vec4 pos;
//layout(location = 1) in vec4 color; // for universal use of the same VAO (lit/unlit scenarios) but useless for this lighting shader (=> use of material properties)
layout(location = 2) in vec2 tex;
layout(location = 3) in vec3 normal;

out VS_OUT {
    vec4 vertexBasePos;
    vec3 vertexWorldPos;
    vec4 vertexScreenPos;
    vec2 vertexTex;
    vec3 vertexBaseNormal;
    vec3 vertexComputedNormal;
} vs_out;

layout(std140, binding = 0) uniform ProjViewMatrices {
                        // base alignement:     // aligned offset
    mat4 u_View;        // 64 (4N per column)   // 0
    mat4 u_Projection;  // Same                 // 64
};
uniform mat4 u_Model;

void main()
{
    vs_out.vertexBasePos = pos;
    vs_out.vertexWorldPos = vec3(u_Model * pos);
    vs_out.vertexScreenPos = u_Projection * u_View * u_Model * pos;
    vs_out.vertexBaseNormal = normal;
    vs_out.vertexComputedNormal = mat3(transpose(inverse(u_Model))) * normal;
    vs_out.vertexTex = tex;
    gl_Position = vs_out.vertexBasePos; // important to set basePos here bc we'll compute the matrices after the explode pos shifting
}