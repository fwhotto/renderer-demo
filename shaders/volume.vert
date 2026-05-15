#version 450

const vec2 kPos[6] = vec2[](
    vec2(-1.0, -1.0), vec2( 1.0, -1.0), vec2(-1.0,  1.0),
    vec2(-1.0,  1.0), vec2( 1.0, -1.0), vec2( 1.0,  1.0)
);

layout(location = 0) out vec2 fragUV;

void main() {
    vec2 p = kPos[gl_VertexIndex];
    gl_Position = vec4(p, 0.0, 1.0);
    fragUV = p * 0.5 + 0.5;
}
