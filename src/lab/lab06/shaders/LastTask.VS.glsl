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

    vec4 world_position = Model * vec4(v_position, 1.0f);
    world_position.y += sin(Time);

    gl_Position = Projection * View * world_position;
}