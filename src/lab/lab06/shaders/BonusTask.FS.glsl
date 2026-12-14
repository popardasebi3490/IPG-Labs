#version 330

// Input
in vec3 position;
in vec3 normal;
in vec2 tex_coord;
in vec3 color;

// Uniform properties
uniform float Time;

// Output
layout(location = 0) out vec4 out_color;

void main()
{
    out_color = vec4(position + 0.5f, 1.0f);
}