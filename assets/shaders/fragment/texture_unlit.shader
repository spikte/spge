#version 330 core
out vec4 FragColor;

in vec4 fColor;
in vec2 fTextCoords;

uniform sampler2D uTexture;
uniform vec4 uTint;

void main()
{
    FragColor = texture(uTexture, fTextCoords) * fColor * uTint;
}
