#pragma sokol @vs vs

in vec3 position;
in vec4 color0;
in vec2 texcoord0;

layout(binding=0) uniform vs_params {
    mat4 model;
    mat4 view;
    mat4 projection;
    int idx;
    int is_active;
} vs_params_ins;

out vec4 color;
out vec2 uv;

flat out int v_idx;
flat out int v_is_active;

void main() {
    gl_Position = vs_params_ins.projection * vs_params_ins.view * vs_params_ins.model * vec4(position, 1.0);

    color = color0;
    uv = texcoord0;
    v_idx = vs_params_ins.idx;
    v_is_active = vs_params_ins.is_active;
}

#pragma sokol @end

#pragma sokol @fs fs
layout(binding=0) uniform texture2D tex;
layout(binding=0) uniform sampler smp;

in vec4 color;
in vec2 uv;
flat in int v_idx;
flat in int v_is_active;
out vec4 frag_color;

void main() {
    vec2 luv = vec2(uv.x + 0.2 * v_idx, uv.y);
    frag_color = texture(sampler2D(tex, smp), luv);

    if(v_is_active == 0){
        float avg = (frag_color.r + frag_color.g + frag_color.b) / 3.0;
        frag_color.rgb = vec3(avg);
    }
}

#pragma sokol @end

@program triangle vs fs
