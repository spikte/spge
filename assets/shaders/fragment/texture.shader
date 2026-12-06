#version 330 core
out vec4 FragColor;

in vec4 fColor;
in vec3 fNormal;
in vec2 fTextCoords;
in vec3 fFragPos;

uniform sampler2D uTexture;
uniform vec4 uTint;
uniform vec3 uAmbientLight;
uniform vec3 uLightPos;
uniform vec3 uLightColor;
uniform vec3 uViewPos;
uniform float uSpecularStrength;

void main()
{
    vec3 norm = normalize(fNormal);
    vec3 lightDir = normalize(uLightPos - fFragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * uLightColor;
    vec3 viewDir = normalize(uViewPos - fFragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
    vec3 specular = uSpecularStrength * spec * uLightColor;
    vec4 albedo = uTint * fColor * texture(uTexture, fTextCoords);
    vec3 color = albedo.rgb * (uAmbientLight + diffuse) + specular;
    FragColor = vec4(color, albedo.a);
}
