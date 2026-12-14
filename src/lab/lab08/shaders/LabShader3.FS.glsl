#version 330

// Input
in vec2 texture_coord;

// Uniform properties
uniform sampler2D texture_1;
uniform sampler2D texture_2;
uniform float time;

// Output
layout(location = 0) out vec4 out_color;

void main()
{
    vec2 tex_coord_cpy = texture_coord;
    tex_coord_cpy.x += time * 0.1;
    vec4 color = texture(texture_1, tex_coord_cpy);

    out_color = color;
}
