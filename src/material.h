#pragma once

#include "ray.h"

typedef enum {
    MaterialType_None,
    MaterialType_Lamberian,
    MaterialType_Metal,
} MaterialType;

struct Material {
    Color albedo;
    f32 fuzz;
    MaterialType type;
};

bool materialScatter(
    Material* mat, Ray* r_in, HitRecord* rec, Color* attenuation, Ray* scattered
);
