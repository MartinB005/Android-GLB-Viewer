#version 300 es

layout (location = 0) in vec3 in_position;
layout (location = 1) in vec3 in_normal;
layout (location = 2) in vec2 in_texcoord;
layout (location = 3) in uvec4 in_joints;
layout (location = 4) in vec4 in_weights;

uniform mat4 jointMatrices[128];
uniform mat4 MVP;

out vec3 normal;
out vec3 position;
out vec2 texcoord;


void main() {
    mat4 skin = in_weights.x * jointMatrices[in_joints.x] +
    in_weights.y * jointMatrices[in_joints.y] +
    in_weights.z * jointMatrices[in_joints.z] +
    in_weights.w * jointMatrices[in_joints.w];

    vec4 skinnedPosition = skin * vec4(in_position, 1.0);

    gl_Position = MVP * skinnedPosition;

    normal = normalize(mat3(MVP) * in_normal);
    position = in_position;
    texcoord = in_texcoord;
}