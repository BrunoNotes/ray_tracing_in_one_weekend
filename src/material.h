#pragma once

#include "ray.h"

typedef enum {
    MaterialType_None,
    MaterialType_Lamberian,
    MaterialType_Metal,
} MaterialType;

struct Material {
    Color albedo;
    MaterialType type;
};

bool materialScatter(
    Material* mat, Ray* r_in, HitRecord* rec, Color* attenuation, Ray* scattered
) {
    switch (mat->type) {
    case MaterialType_Lamberian: {
        Vec3f32 scatter_direction =
            vec3f32Add(rec->normal, vec3f32RandomUnitVector());

        // Catch degenerate scatter direction
        if (vec3f32NearZero(scatter_direction)) {
            scatter_direction = rec->normal;
        }

        scattered->origin = rec->p;
        scattered->direction = scatter_direction;

        attenuation->r = mat->albedo.r;
        attenuation->g = mat->albedo.g;
        attenuation->b = mat->albedo.b;

        return true;
    } break;
    case MaterialType_Metal: {
        Vec3f32 reflected = vec3f32Reflect(r_in->direction, rec->normal);

        scattered->origin = rec->p;
        scattered->direction = reflected;

        attenuation->r = mat->albedo.r;
        attenuation->g = mat->albedo.g;
        attenuation->b = mat->albedo.b;
        return true;
    } break;
    default:
        return false;
    }
}

