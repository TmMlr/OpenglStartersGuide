#pragma once

namespace shaders {
inline constexpr char vertex[] = R"(
#version 330 core
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 colour;
layout(location = 2) in vec2 texCoord;
out vec3 tint;
out vec2 uv;
// tag::transform-shader[]
uniform mat4 transform;

void main() {
    gl_Position = transform * vec4(position, 1.0);
    tint = colour;
    uv = texCoord;
}
// end::transform-shader[]
)";

inline constexpr char spacesVertex[] = R"(
#version 330 core
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 colour;
out vec3 tint;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
    // tag::spaces-shader[]
    vec4 world = model * vec4(position, 1.0);
    vec4 eye = view * world;
    gl_Position = projection * eye;
    // end::spaces-shader[]
    tint = colour;
}
)";

inline constexpr char fragment[] = R"(
// tag::brightness-shader[]
#version 330 core
in vec3 tint;
out vec4 pixel;
uniform float brightness;

void main() {
    pixel = vec4(tint * brightness, 1.0);
}
// end::brightness-shader[]
)";

inline constexpr char texturedFragment[] = R"(
#version 330 core
in vec3 tint;
in vec2 uv;
out vec4 pixel;
uniform float brightness;
uniform sampler2D checker;

void main() {
    // tag::texture-shader[]
    vec2 tiled = uv * vec2(5.0, 3.0);
    vec3 pattern = texture(checker, tiled).rgb;
    pixel = vec4(pattern * tint * brightness, 1.0);
    // end::texture-shader[]
}
)";
} // namespace shaders
