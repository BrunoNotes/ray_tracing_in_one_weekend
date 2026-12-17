#pragma once

#include "bn_math.h"
#include "interval.h"

typedef Vec3f32 Point3;
typedef Vec3f32 Color;

const f32 infinity = INFINITY;
const f32 pi = 3.1415926535897932385;

static inline f32 f32DegreesToRadians(f32 degrees) {
    return degrees * pi / 180.0;
}

static inline f32 linearToGamma(f32 linear_component) {
    if (linear_component > 0)
        return sqrtf(linear_component);

    return 0;
}

static void writeColor(FILE* f_ptr, Color* pixel_color) {
    f32 r = pixel_color->r;
    f32 g = pixel_color->g;
    f32 b = pixel_color->b;

    // Apply a linear to gamma transform for gamma 2
    r = linearToGamma(r);
    g = linearToGamma(g);
    b = linearToGamma(b);

    // Translate the [0,1] component values to the byte range [0,255].
    static const Interval intensity = {.min = 0.000, .max = 0.999};
    i32 rb = (i32)(256 * intervalClamp(intensity, r));
    i32 gb = (i32)(256 * intervalClamp(intensity, g));
    i32 bb = (i32)(256 * intervalClamp(intensity, b));

    fprintf(f_ptr, "%d %d %d\n", rb, gb, bb);
}

static inline f32 f32Random() {
    return rand() / (RAND_MAX + 1.0);
}

static inline f32 f32RandomReal(f32 min, f32 max) {
    return min + (max - min) * f32Random();
}

static Vec3f32 vec3f32Random() {
    return (Vec3f32){.x = f32Random(), .y = f32Random(), .z = f32Random()};
}

static Vec3f32 vec3f32RandomReal(f32 min, f32 max) {
    return (Vec3f32){
        .x = f32RandomReal(min, max),
        .y = f32RandomReal(min, max),
        .z = f32RandomReal(min, max)
    };
}

static inline Vec3f32 vec3f32RandomUnitVector() {
    while (true) {
        Vec3f32 p = vec3f32RandomReal(-1.0, 1.0);
        f32 lensq = vec3f32LengthSquared(p);

        // if (1e-160 < lensq && lensq <= 1.0)
        if (1e-30f < lensq && lensq <= 1.0)
            return vec3f32DivScalar(p, sqrtf(lensq));
    }
}

static inline Vec3f32 vec3f32RandomOnHemisphere(Vec3f32 normal) {
    Vec3f32 on_unit_sphere = vec3f32RandomUnitVector();
    // In the same hemisphere as the normal
    if (vec3f32Dot(on_unit_sphere, normal) > 0.0)
        return on_unit_sphere;
    else
        return vec3f32Negative(on_unit_sphere);
}

static inline bool vec3f32NearZero(Vec3f32 v) {
    f32 s = 1e-8;
    return (bn_abs(v.elements[0]) < s) && (bn_abs(v.elements[1]) < s) &&
           (bn_abs(v.elements[2]) < s);
}

static inline Vec3f32 vec3f32Reflect(Vec3f32 v, Vec3f32 n) {
    return vec3f32Sub(v, vec3f32MultScalar(n, 2 * vec3f32Dot(v, n)));
}
