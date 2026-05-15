#version 450

layout(location = 0) in  vec2 fragUV;
layout(location = 0) out vec4 outColor;

layout(set = 0, binding = 0) uniform CameraUBO {
    mat4  invViewProj;
    vec4  eyePos;        // w unused
    vec4  volumeSize;    // xyz = voxel counts, w unused
    vec4  spacing;       // xyz = mm/voxel, w unused
    float windowCenter;
    float windowWidth;
    float stepScale;
    float _pad;
} cam;

layout(set = 0, binding = 1) uniform sampler3D volumeTex;

// Ray–AABB intersection for unit cube [0,1]^3.
// Returns false if no intersection.
bool intersectBox(vec3 ro, vec3 rd, out float tMin, out float tMax) {
    vec3 invD = 1.0 / rd;
    vec3 t0   = (vec3(0.0) - ro) * invD;
    vec3 t1   = (vec3(1.0) - ro) * invD;
    vec3 tNear = min(t0, t1);
    vec3 tFar  = max(t0, t1);
    tMin = max(max(tNear.x, tNear.y), tNear.z);
    tMax = min(min(tFar.x,  tFar.y),  tFar.z);
    return tMax > max(tMin, 0.0);
}

void main() {
    // Reconstruct ray in world space.
    vec2 ndc    = fragUV * 2.0 - 1.0;
    vec4 nearH  = cam.invViewProj * vec4(ndc, -1.0, 1.0);
    vec4 farH   = cam.invViewProj * vec4(ndc,  1.0, 1.0);
    vec3 nearW  = nearH.xyz / nearH.w;
    vec3 farW   =  farH.xyz /  farH.w;
    vec3 rayDir = normalize(farW - nearW);
    vec3 eyeW   = cam.eyePos.xyz;

    // Transform ray into normalised volume space [0,1]^3.
    // Volume occupies world AABB: origin = -0.5*physicalExtent, size = physicalExtent.
    vec3 physExt = cam.volumeSize.xyz * cam.spacing.xyz;
    vec3 volOrig = -0.5 * physExt;

    vec3 ro = (eyeW - volOrig) / physExt;
    vec3 rd = rayDir / physExt;        // non-unit in volume space
    float rdLen = length(rd);
    rd = normalize(rd);

    float tMin, tMax;
    if (!intersectBox(ro, rd, tMin, tMax)) {
        outColor = vec4(0.0, 0.0, 0.0, 1.0);
        return;
    }
    tMin = max(tMin, 0.0);

    // Step size: one voxel diagonal in normalised space, scaled by stepScale.
    float maxDim  = max(max(cam.volumeSize.x, cam.volumeSize.y), cam.volumeSize.z);
    float stepVol = 1.0 / (maxDim * cam.stepScale);

    float wLo = cam.windowCenter - cam.windowWidth * 0.5;

    vec4 accum = vec4(0.0);
    for (float t = tMin; t < tMax && accum.a < 0.99; t += stepVol) {
        vec3 pos = ro + t * rd;
        float raw = texture(volumeTex, pos).r;

        float v    = clamp((raw - wLo) / cam.windowWidth, 0.0, 1.0);
        float a    = v * stepVol * 150.0;  // density scale
        vec3  col  = vec3(v);

        accum.rgb += (1.0 - accum.a) * col * a;
        accum.a   += (1.0 - accum.a) * a;
    }

    outColor = vec4(accum.rgb, 1.0);
}
