#version 420 core
out vec4 FragColor;

in vec4 Color;
in vec3 FragPosViewTransformed;
in vec3 NormalViewTransformed;

// uniform vec3 cameraPos;
uniform mat4 view;
uniform vec3 lightSource;
uniform vec3 lightColor;

vec3 lightSourceViewTransformed = vec3(view * vec4(lightSource, 1.0));

void main()
{
    float ambientLighting = 0.4;
    vec3 ambient = ambientLighting * lightColor;

    // vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightSourceViewTransformed - FragPosViewTransformed);
    float diff = max(dot(NormalViewTransformed, lightDir), 0.0);
    vec3 diffuse = diff * lightColor;

    float specularStrength = 0.3;
    vec3 viewDir = normalize(FragPosViewTransformed);
    vec3 reflectDir = reflect(lightDir, NormalViewTransformed);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 2);
    // float spec = max(dot(viewDir, reflectDir), 0.0);
    vec3 specular = specularStrength * spec * lightColor;
        
    vec3 result = (ambient + diffuse + specular) * Color.xyz;
    FragColor = vec4(result, 1.0);
}