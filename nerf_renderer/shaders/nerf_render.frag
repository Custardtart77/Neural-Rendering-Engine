#version 450

#extension GL_EXT_scalar_block_layout : enable

layout(set = 0, binding = 0) uniform UniformBufferObject {
    mat4 view_projection;
    vec3 camera_position;
    float fov;
    int num_samples;
} ubo;

layout(set = 0, binding = 1) uniform sampler3D density_field;
layout(set = 0, binding = 2) uniform sampler3D color_field;

layout(location = 0) in vec2 inUV;
layout(location = 0) out vec4 outColor;

const float PI = 3.14159265359;

vec3 getRayDirection(vec2 uv, vec3 cam_pos, float fov) {
    vec3 forward = normalize(vec3(0.0, 0.0, -1.0));
    vec3 right = normalize(cross(forward, vec3(0.0, 1.0, 0.0)));
    vec3 up = cross(right, forward);

    float aspect = 16.0 / 9.0;
    vec2 screen_pos = (uv - 0.5) * 2.0 * vec2(aspect, 1.0);

    return normalize(forward * fov + right * screen_pos.x + up * screen_pos.y);
}

vec4 sampleNeRF(vec3 position) {
    float density = texture(density_field, position).r;
    vec3 color = texture(color_field, position).rgb;
    return vec4(color, density);
}

void main() {
    vec3 ray_origin = ubo.camera_position;
    vec3 ray_dir = getRayDirection(inUV, ray_origin, ubo.fov);

    vec4 accumulated_color = vec4(0.0);
    float t = 0.1;
    float step_size = (10.0 - 0.1) / float(ubo.num_samples);

    for (int i = 0; i < ubo.num_samples; i++) {
        vec3 sample_pos = ray_origin + ray_dir * t;
        vec4 sample_color = sampleNeRF(sample_pos);

        float alpha = 1.0 - exp(-sample_color.a * step_size);
        accumulated_color.rgb += (1.0 - accumulated_color.a) * sample_color.rgb * alpha;
        accumulated_color.a += (1.0 - accumulated_color.a) * alpha;

        if (accumulated_color.a > 0.99) break;
        t += step_size;
    }

    outColor = vec4(accumulated_color.rgb, 1.0);
}
