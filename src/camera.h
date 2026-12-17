#pragma once

#include "bn.h"
#include "material.h"
#include "utils.h"
#include "ray.h"

typedef struct {
    f32 aspect_ratio, pixel_samples_scale;
    i32 img_width, img_height, samples_per_pixel, max_depth;
    Point3 center, pixel00_loc;
    Vec3f32 pixel_delta_u, pixel_delta_v;
} Camera;

void cameraInit(Camera* camera);
Color cameraRayColor(
    Camera* camera, Ray* r, i32 depth, bn_array(HitRecord) world
);
Vec3f32 sampleSquare();
Ray cameraGetRay(Camera* camera, i32 i, i32 j);
void cameraRender(Camera* camera, bn_array(HitRecord) world);
