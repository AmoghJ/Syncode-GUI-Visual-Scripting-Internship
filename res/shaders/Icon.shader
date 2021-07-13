#shader vertex
#version 430 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec2 texCoord0;

uniform mat4 u_MVP;

out vec2 uv0;

void main()
{
    gl_Position = u_MVP * vec4(position.x, position.y, position.z, 1.0f);
    uv0 = texCoord0;
};

#shader fragment
#version 330 core

uniform sampler2D mainTex;

in vec2 uv0;
out vec4 fragColor;

void main()
{
    vec4 col = texture(mainTex, uv0);
    
    if (col.w <= 0.1f)
        discard;

    fragColor = col;
};
