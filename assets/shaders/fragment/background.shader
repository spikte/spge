in vec4 fColor;

out vec4 FragColor;

uniform vec4 uTint;
uniform vec3 uAmbientLight;

void main()
{
    FragColor = vec4(fColor.rgb * uTint.rgb * uAmbientLight, 1.0);
}
