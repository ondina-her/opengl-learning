#version 330 core
out vec4 FragColor;

in vec3 ourColor;
in vec2 ourTexCoord;

uniform sampler2D ourTexture;
uniform sampler2D ourTexture2;
uniform float setTextureInput; //parameter to vary the amount the two textures are visible

void main()
{
    FragColor = mix(texture(ourTexture, ourTexCoord), texture(ourTexture2, ourTexCoord), setTextureInput);
}