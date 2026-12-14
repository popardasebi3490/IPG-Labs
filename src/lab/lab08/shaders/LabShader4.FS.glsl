#version 330

// Input
in vec2 texture_coord;

// Uniform properties
uniform sampler2D texture_1;
uniform sampler2D texture_2;
uniform sampler2D texture_3;
uniform sampler2D texture_4;

// Output
layout(location = 0) out vec4 out_color;

void main()
{
    vec4 groundColor = texture(texture_1, texture_coord);
    float height = texture(texture_2, texture_coord).r;
    vec4 waterColor = texture(texture_3, texture_coord);
    vec4 snowColor = texture(texture_4, texture_coord);

    vec4 color;

    if (height < 0.15)
    {
        color = waterColor;
    }
    else if (height < 0.40)
    {
        float t1 = smoothstep(0.15, 0.40, height);    
        color = mix(waterColor, groundColor, t1);
    }
    else if (height < 0.60)
    {
        color = groundColor;
    }
    else if (height < 0.80)
    {
        float t2 = smoothstep(0.60, 0.80, height);
        color = mix(groundColor, snowColor, t2);
    }
    else
    {
        color = snowColor;
    }

    out_color = color;
}
