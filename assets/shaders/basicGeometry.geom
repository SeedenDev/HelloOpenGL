#version 430

layout(points) in;
layout(triangle_strip, max_vertices=4) out;

in VS_OUT {
    vec4 color;
} gs_in[];
// or simply "in vec4 vertexColor[];" if we're not using interface block

out vec4 vertexColor; // to the fragment shader (would need another name if not using interface block)

void build_shit(vec4 position){
    vertexColor = gs_in[0].color + vec4(0.7);
    gl_Position = vec4(position.x, position.y+0.3, 0, 1);
    EmitVertex();
    vertexColor = gs_in[0].color;
    gl_Position = vec4(position.x-0.3, position.y, 0, 1);
    EmitVertex();
    gl_Position = vec4(position.x+0.3, position.y, 0, 1);
    EmitVertex();
    vertexColor = gs_in[0].color - vec4(0.3);
    gl_Position = vec4(position.x, position.y-0.3, 0, 1);
    EmitVertex();
    EndPrimitive();
}

void main(){
    build_shit(gl_in[0].gl_Position);
}