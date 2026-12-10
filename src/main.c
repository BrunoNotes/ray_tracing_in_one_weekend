#define BN_IMPLEMENTATION
#include "bn_math.h"

#include "utils.h"
#include "interval.h"
#include "ray.h"
#include "camera.h"

/*
   https://raytracing.github.io/books/RayTracingInOneWeekend.html

   stoped at: 10. Metal
*/

int main(void) {
    BN_Allocator allocator = bn_initAllocator((BN_AllocatorInitParams) {
        .type = BN_AllocatorType_ArenaGrowing,
    });

    // World
    bn_array(HitRecord) world = null;
    bn_arrayInit(world, &allocator);

    HitRecord sphere = (HitRecord){
        .center = (Point3){.x = 0.0, .y = 0.0, .z = -1.0},
        .radius = 0.5,
        .type = HitRecordType_Sphere
    };
    bn_arrayAppend(world, sphere);

    sphere = (HitRecord){
        .center = (Point3){.x = 0.0, .y = -100.5, .z = -1.0},
        .radius = 100.0,
        .type = HitRecordType_Sphere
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
