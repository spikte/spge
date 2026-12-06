#version 330 core

in vec3 fNormal;
out vec4 FragColor;

void main()
{
    FragColor = vec4(fNormal.r, fNormal.g, fNormal.b, 1.0);
}
