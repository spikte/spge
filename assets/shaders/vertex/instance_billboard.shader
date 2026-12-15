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
    // Get center and scale for this instance
    vec3 center = vTransform[3].xyz;
    vec3 scale = vec3(
        length(vTransform[0].xyz),
        length(vTransform[1].xyz),
        length(vTransform[2].xyz)
    );

    // Get the camera right and up vectors
    vec3 right = vec3(uView[0][0], uView[1][0], uView[2][0]);
    vec3 up = vec3(uView[0][1], uView[1][1], uView[2][1]);

    // Get the position (assuming vPos.z is null)
    vec3 worldPos = center + right * vPos.x * scale.x + up * vPos.y * scale.y;
    gl_Position = uProjection * uView * vec4(worldPos, 1.0);
    fColor = vColor * vTint;
    fNormal = vec3(uView[0][2], uView[1][2], uView[2][2]);
    fTextCoords = vTextCoords;
    fFragPos = vec3(uProjection * vec4(worldPos, 1.0));
}
