#define BN_IMPLEMENTATION
#include "bn_math.h"

#include "utils.h"
#include "interval.h"
#include "ray.h"
#include "camera.h"

#include "utils.c"
#include "interval.c"
#include "ray.c"
#include "material.c"
#include "camera.c"

/*
   https://raytracing.github.io/books/RayTracingInOneWeekend.html

   stoped at: 10. Dielectrics
*/

int main(void) {
    BN_Allocator allocator = bn_initAllocator((BN_AllocatorInitParams){
        .type = BN_AllocatorType_ArenaGrowing,
    });

    Material material_ground = {
        .albedo = {{0.8, 0.8, 0.0}}, .type = MaterialType_Lamberian
    };
    Material material_center = {
        .albedo = {{0.1, 0.2, 0.5}}, .type = MaterialType_Lamberian
    };
    Material material_left = {
        .albedo = {{0.8, 0.8, 0.8}}, .fuzz = 0.5, .type = MaterialType_Metal
    };
    Material material_right = {
        .albedo = {{0.8, 0.6, 0.2}}, .fuzz = 1.0, .type = MaterialType_Metal
    };

    // World
    bn_array(HitRecord) world = NULL;
    bn_arrayInit(world, &allocator);

    HitRecord sphere = (HitRecord){
        .center = (Point3){.x = 0.0, .y = -100.5, .z = -1.0},
        .radius = 100.0,
        .type = HitRecordType_Sphere,
        .mat = &material_ground,
    };
    bn_arrayAppend(world, sphere);

    sphere = (HitRecord){
        .center = (Point3){.x = 0.0, .y = 0.0, .z = -1.2},
        .radius = 0.5,
        .type = HitRecordType_Sphere,
        .mat = &material_center,
    };
    bn_arrayAppend(world, sphere);

    sphere = (HitRecord){
        .center = (Point3){.x = -1.0, .y = 0.0, .z = -1.0},
        .radius = 0.5,
        .type = HitRecordType_Sphere,
        .mat = &material_left,
    };
    bn_arrayAppend(world, sphere);

    sphere = (HitRecord){
        .center = (Point3){.x = 1.0, .y = 0.0, .z = -1.0},
        .radius = 0.5,
        .type = HitRecordType_Sphere,
        .mat = &material_right,
    };
    bn_arrayAppend(world, sphere);

    Camera cam = {0};

    cam.aspect_ratio = 16.0 / 9.0;
    cam.img_width = 400;
    cam.samples_per_pixel = 100;
    cam.max_depth = 50;

    cameraRender(&cam, world);

    bn_arrayFree(world);
    bn_destroyAllocator(&allocator);
    return 0;
}
