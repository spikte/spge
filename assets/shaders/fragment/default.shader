#version 330 core

in vec4 fColor;
in vec3 fNormal;
in vec3 fFragPos;

uniform vec3 uAmbientLight;
uniform vec3 uLightPos;
uniform vec3 uLightColor;

out vec4 FragColor;

void main()
{
    vec3 norm = normalize(fNormal);
    vec3 lightDir = normalize(uLightPos - fFragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * uLightColor;
    FragColor = fColor * vec4(uAmbientLight + diffuse, 1.0);
}
