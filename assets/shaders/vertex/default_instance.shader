#version 330 core

layout (location = 0) in vec3 vPos;
layout (location = 1) in vec3 vNormal;
layout (location = 2) in vec4 vColor;
layout (location = 3) in vec2 vTextCoords;
layout (location = 4) in mat4 vTransform;
layout (location = 8) in vec4 vTint;

uniform mat4 uView;
uniform mat4 uProjection;

out vec4 fColor;
out vec3 fNormal;
out vec2 fTextCoords;
out vec3 fFragPos;

void main()
{
    gl_Position = uProjection * uView * vTransform * vec4(vPos, 1.0);
    mat3 normalMatrix = transpose(inverse(mat3(vTransform)));
    fNormal = normalMatrix * vNormal;
    fColor = vColor * vTint;
    fTextCoords = vTextCoords;
    fFragPos = vec3(uProjection * vec4(vPos, 1.0));
}
