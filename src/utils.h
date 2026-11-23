#pragma once

#include "bn.h"
#include "interval.h"

typedef Vec3f32 Point3;
typedef Vec3f32 Color;

const f32 infinity = INFINITY;
const f32 pi = 3.1415926535897932385;

inline f32 f32DegreesToRadians(f32 degrees) {
    return degrees * pi / 180.0;
}

static void writeColor(FILE* f_ptr, Color* pixel_color) {
    f32 r = pixel_color->r;
    f32 g = pixel_color->g;
    f32 b = pixel_color->b;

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
