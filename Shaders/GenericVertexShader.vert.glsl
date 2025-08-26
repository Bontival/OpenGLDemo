#version 420 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec4 aColor;
layout (location = 2) in vec3 aNormal;

out vec4 Color;
out vec3 NormalViewTransformed;
out vec3 FragPosViewTransformed;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform mat3 normalMatrix;
uniform vec3 cameraPos;

void main()
{
	FragPosViewTransformed = vec3(view * model * vec4(aPos, 1.0));
	gl_Position = projection * view * model * vec4(aPos, 1.0);
	NormalViewTransformed = mat3(view) * normalMatrix * aNormal;
	Color = aColor;
}