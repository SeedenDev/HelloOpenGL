#version 430

layout(triangles) in;
layout(triangle_strip, max_vertices=3) out;

out vec4 vertexBasePos;
out vec3 vertexWorldPos;
out vec4 vertexScreenPos;
out vec2 vertexTex;
out vec3 vertexBaseNormal;
out vec3 vertexComputedNormal;

in VS_OUT {
    vec4 vertexBasePos;
    vec3 vertexWorldPos;
    vec4 vertexScreenPos;
    vec2 vertexTex;
    vec3 vertexBaseNormal;
    vec3 vertexComputedNormal;
} gs_in[];

layout(std140, binding = 0) uniform ProjViewMatrices {
    mat4 u_View;
    mat4 u_Projection;
};
uniform mat4 u_Model;
uniform float u_Time;

vec4 explode(vec4 position, vec3 normal){
    float magnitude = 0.8;
    vec3 direction = normal * ((sin(u_Time) + 1.0) / 2) * magnitude;
    return position + vec4(direction.xyz, 0.0);
}

void makeVertex(int index, vec3 triangleNormal){
    vertexBasePos = gs_in[index].vertexBasePos;
    vertexWorldPos = gs_in[index].vertexWorldPos;
    vertexScreenPos = gs_in[index].vertexScreenPos;
    vertexTex = gs_in[index].vertexTex;
    vertexBaseNormal = gs_in[index].vertexBaseNormal; // model/cube normal (local)
    vertexComputedNormal = gs_in[index].vertexComputedNormal; // world space computed
    gl_Position =  u_Projection * u_View * u_Model * explode(gl_in[index].gl_Position, triangleNormal);
    EmitVertex();
}

void main(){
    // compute triangle's normal from vertices
    vec3 a = vec3(gl_in[0].gl_Position) - vec3(gl_in[1].gl_Position);
    vec3 b = vec3(gl_in[2].gl_Position) - vec3(gl_in[1].gl_Position);
    vec3 triangleNormal = normalize(cross(b, a));

    makeVertex(0, triangleNormal);
    makeVertex(1, triangleNormal);
    makeVertex(2, triangleNormal);
    EndPrimitive();
}