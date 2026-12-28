#version 330 core
out vec4 FragColor;

in vec2 TexCoord;

uniform sampler2D modelTexture;
uniform int hurt;

void main() {
    FragColor = texture(modelTexture, TexCoord);
    if(hurt == 1) { FragColor.gb *= 0.5; } // less green and blue = red
}