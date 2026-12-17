#include "material.h"

bool materialScatter(
    Material* mat, Ray* r_in, HitRecord* rec, Color* attenuation, Ray* scattered
) {
    mat->fuzz = mat->fuzz < 1 ? mat->fuzz : 1;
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
        reflected = vec3f32Add(
            vec3f32UnitVector(reflected),
            vec3f32MultScalar(vec3f32RandomUnitVector(), mat->fuzz)
        );

        scattered->origin = rec->p;
        scattered->direction = reflected;

        attenuation->r = mat->albedo.r;
        attenuation->g = mat->albedo.g;
        attenuation->b = mat->albedo.b;

        return (vec3f32Dot(scattered->direction, rec->normal) > 0);
    } break;
    default:
        return false;
    }
}
