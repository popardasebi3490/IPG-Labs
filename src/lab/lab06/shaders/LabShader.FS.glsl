#version 330

// Input
// TODO(student): Get values from vertex shader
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
    // TODO(student): Write pixel out color
    // out_color = vec4(color, 1);

    vec3 colorChange = vec3(abs(sin(Time + position.x)), abs(cos(Time + position.y)), abs(sin(Time + position.z)));
    out_color = vec4(colorChange, 1.0f);
}
