#pragma once

#include "bn_math.h"
#include "interval.h"

typedef Vec3f32 Point3;
typedef Vec3f32 Color;

extern const f32 infinity;
extern const f32 pi;

f32 f32DegreesToRadians(f32 degrees);
f32 linearToGamma(f32 linear_component);
void writeColor(FILE* f_ptr, Color* pixel_color);
f32 f32Random();
f32 f32RandomReal(f32 min, f32 max);
Vec3f32 vec3f32Random();
Vec3f32 vec3f32RandomReal(f32 min, f32 max);
Vec3f32 vec3f32RandomUnitVector();
Vec3f32 vec3f32RandomOnHemisphere(Vec3f32 normal);
bool vec3f32NearZero(Vec3f32 v);
Vec3f32 vec3f32Reflect(Vec3f32 v, Vec3f32 n);
