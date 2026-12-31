layout (location = 0) in vec3 vPos;
layout (location = 2) in vec4 vColor;
layout (location = 3) in vec2 aTextCoords;

out vec4 fColor;
out vec2 fTextCoords;

void main()
{
    gl_Position = vec4(vPos, 1.0);
    fColor = vColor;
    fTextCoords = aTextCoords;
}
