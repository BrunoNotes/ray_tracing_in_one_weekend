#pragma once

#include "bn.h"
#include <math.h>

#define bn_vec2Prototype(T)                                                    \
    typedef union U_Vec2##T {                                                  \
        T elements[2];                                                         \
        struct {                                                               \
            union {                                                            \
                T x;                                                           \
            };                                                                 \
            union {                                                            \
                T y;                                                           \
            };                                                                 \
        };                                                                     \
    } Vec2##T;

bn_vec2Prototype(f32);
bn_vec2Prototype(f64);

#define bn_vec3Prototype(T)                                                    \
    typedef union U_Vec3##T {                                                  \
        T elements[3];                                                         \
        struct {                                                               \
            union {                                                            \
                T x, r;                                                        \
            };                                                                 \
            union {                                                            \
                T y, g;                                                        \
            };                                                                 \
            union {                                                            \
                T z, b;                                                        \
            };                                                                 \
        };                                                                     \
    } Vec3##T;

bn_vec3Prototype(f32);

Vec3f32 vec3f32Add(Vec3f32 u, Vec3f32 v);
Vec3f32 vec3f32AddScalar(Vec3f32 u, f32 s);
Vec3f32 vec3f32Sub(Vec3f32 u, Vec3f32 v);
Vec3f32 vec3f32Mult(Vec3f32 u, Vec3f32 v);
Vec3f32 vec3f32MultScalar(Vec3f32 u, f32 s);
Vec3f32 vec3f32DivScalar(Vec3f32 u, f32 s);
f32 vec3f32LengthSquared(Vec3f32 v);
f32 vec3f32Length(Vec3f32 v);
Vec3f32 vec3f32UnitVector(Vec3f32 v);
f32 vec3f32Dot(Vec3f32 u, Vec3f32 v);
Vec3f32 vec3f32Cross(Vec3f32 u, Vec3f32 v);
Vec3f32 vec3f32Negative(Vec3f32 v);

bn_vec3Prototype(f64);

#define bn_vec4Prototype(T)                                                    \
    typedef union U_Vec4##T {                                                  \
        T elements[4];                                                         \
        struct {                                                               \
            union {                                                            \
                T x, r;                                                        \
            };                                                                 \
            union {                                                            \
                T y, g;                                                        \
            };                                                                 \
            union {                                                            \
                T z, b;                                                        \
            };                                                                 \
            union {                                                            \
                T w, a;                                                        \
            };                                                                 \
        };                                                                     \
    } Vec4##T;

bn_vec4Prototype(f32);
bn_vec4Prototype(f64);

#if defined(BN_IMPLEMENTATION)

Vec3f32 vec3f32Add(Vec3f32 u, Vec3f32 v) {
    return (Vec3f32){{u.x + v.x, u.y + v.y, u.z + v.z}};
}

Vec3f32 vec3f32AddScalar(Vec3f32 u, f32 s) {
    return (Vec3f32){{u.x + s, u.y + s, u.z + s}};
}

Vec3f32 vec3f32Sub(Vec3f32 u, Vec3f32 v) {
    return (Vec3f32){{u.x - v.x, u.y - v.y, u.z - v.z}};
}

Vec3f32 vec3f32Mult(Vec3f32 u, Vec3f32 v) {
    return (Vec3f32){{u.x * v.x, u.y * v.y, u.z * v.z}};
}

Vec3f32 vec3f32MultScalar(Vec3f32 u, f32 s) {
    return (Vec3f32){{u.x * s, u.y * s, u.z * s}};
}

Vec3f32 vec3f32DivScalar(Vec3f32 u, f32 s) {
    return (Vec3f32)vec3f32MultScalar(u, (1 / s));
}

f32 vec3f32LengthSquared(Vec3f32 v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

f32 vec3f32Length(Vec3f32 v) {
    return sqrt(vec3f32LengthSquared(v));
}

Vec3f32 vec3f32UnitVector(Vec3f32 v) {
    return vec3f32DivScalar(v, vec3f32Length(v));
}

f32 vec3f32Dot(Vec3f32 u, Vec3f32 v) {
    return u.x * v.x + u.y * v.y + u.z * v.z;
}

Vec3f32 vec3f32Cross(Vec3f32 u, Vec3f32 v) {
    return (Vec3f32){
        {u.y * v.z - u.z * v.y, u.z * v.x - u.x * v.z, u.x * v.y - u.y * v.x}
    };
}

Vec3f32 vec3f32Negative(Vec3f32 v) {
    return (Vec3f32){
        .x = -v.x,
        .y = -v.y,
        .z = -v.z,
    };
}

#endif
