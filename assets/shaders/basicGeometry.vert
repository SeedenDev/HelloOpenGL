#version 430

layout(location = 0) in vec4 pos;
layout(location = 1) in vec4 color;

out VS_OUT {
    vec4 color;
} vs_out;

void main(){
    gl_Position = pos;
    vs_out.color = color;
}