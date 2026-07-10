#version 460 core

in vec3 vWorldPosition;
in vec3 vNormal;
in vec3 vColor;

uniform vec3 uMaterialColor;
uniform vec3 uLightDirection;

out vec4 FragColor;

void main()
{
    vec3 normal = normalize(vNormal);
    vec3 lightDir = normalize(-uLightDirection);
    float diffuse = max(dot(normal, lightDir), 0.0);
    vec3 color = uMaterialColor * (0.15 + 0.85 * diffuse);
    FragColor = vec4(color * vColor, 1.0);
}
