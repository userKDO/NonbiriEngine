#version 450

struct RectInstance {
    vec4 rect;       // x, y, w, h
    vec4 color;      // r, g, b, a
    vec2 screenSize; // w, h
    vec2 _pad;
};

layout(std430, set = 0, binding = 0) readonly buffer RectBuffer {
    RectInstance rects[];
};

layout(location = 0) out vec4 vColor;

void main() {
    uint rectIndex = gl_VertexIndex / 6;
    uint cornerIndex = gl_VertexIndex % 6;

    const vec2 corners[6] = vec2[6](
        vec2(0.0, 0.0), vec2(1.0, 0.0), vec2(0.0, 1.0),
        vec2(1.0, 0.0), vec2(1.0, 1.0), vec2(0.0, 1.0)
    );

    RectInstance inst = rects[rectIndex];
    vec2 pixelPos = inst.rect.xy + corners[cornerIndex] * inst.rect.zw;

    vec2 ndc = (pixelPos / inst.screenSize) * 2.0 - 1.0;
    ndc.y = -ndc.y;

    gl_Position = vec4(ndc, 0.0, 1.0);
    vColor = inst.color;
}
