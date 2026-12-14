#version 330

// Input
layout(location = 0) in vec3 v_position;
layout(location = 1) in vec3 v_normal;
layout(location = 2) in vec2 v_tex_coord;
layout(location = 3) in vec3 v_color;

// Uniform properties
uniform mat4 Model;
uniform mat4 View;
uniform mat4 Projection;
uniform float Time;

// Output
out vec3 position;
out vec3 normal;
out vec2 tex_coord;
out vec3 color;

void main()
{
    position = v_position;
    normal = v_normal;
    tex_coord = v_tex_coord;
    color = v_color;

    float new_position_x = v_position.x + sin(Time * 3.0f + v_position.y * 15.0f) * 0.15f * v_normal.x;
    float new_position_y = v_position.y + sin(Time * 3.0f + v_position.z * 15.0f) * 0.15f * v_normal.y;
    float new_position_z = v_position.z + sin(Time * 3.0f + v_position.x * 15.0f) * 0.15f * v_normal.z;

    gl_Position = Projection * View * Model * vec4(new_position_x, new_position_y, new_position_z, 1.0f);
}