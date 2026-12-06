#version 330 core

layout (location = 0) in vec3 vPos;
layout (location = 1) in vec4 vColor;
layout (location = 2) in vec3 vNormal;
layout (location = 3) in vec2 vTextCoords;

uniform mat4 uTransform;
uniform mat4 uView;
uniform mat4 uProjection;

out vec4 fColor;
out vec3 fNormal;
out vec2 fTextCoords;
out vec3 fFragPos;

void main()
{
    gl_Position = uProjection * uView * uTransform * vec4(vPos, 1.0);
    mat3 normalMatrix = transpose(inverse(mat3(uTransform)));
    fNormal = normalMatrix * vNormal;
    fColor = vColor;
    fTextCoords = vTextCoords;
    fFragPos = vec3(uProjection * vec4(vPos, 1.0));
}
