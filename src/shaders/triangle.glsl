#pragma sokol @vs vs

in vec3 position;
in vec4 color0;
in vec2 texcoord0;

layout(binding=0) uniform vs_params {
    mat4 model;
    mat4 view;
    mat4 projection;
} vs_params_ins;

out vec4 color;
out vec2 uv;

void main() {
    gl_Position = vs_params_ins.projection * vs_params_ins.view * vs_params_ins.model * vec4(position, 1.0);

    color = color0;
    uv = texcoord0;
}

#pragma sokol @end

#pragma sokol @fs fs
layout(binding=0) uniform texture2D tex;
layout(binding=0) uniform sampler smp;

in vec4 color;
in vec2 uv;
out vec4 frag_color;

void main() {
    frag_color = texture(sampler2D(tex, smp), uv);
}

#pragma sokol @end

@program triangle vs fs
