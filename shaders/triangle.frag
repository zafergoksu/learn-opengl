#version 330 core
out vec4 FragColor;
in vec3 ourColor;
uniform float timeValue;

vec3 hueShift(vec3 color, float angle) {
    const vec3 axis = vec3(0.57735); // unit vector of the grey axis
    float c = cos(angle);
    return color * c + cross(axis, color) * sin(angle) + axis * dot(axis, color) * (1.0 - c);
}

void main()
{
    FragColor = vec4(hueShift(ourColor, timeValue), 1.0);
}
