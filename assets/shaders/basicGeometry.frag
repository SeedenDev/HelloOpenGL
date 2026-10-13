#version 430

out vec4 outColor;

in vec4 vertexColor;

void main()
{
//    discard;
    outColor = vertexColor;
}