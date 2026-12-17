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

void cameraInit(Camera* camera) {
    if (camera->aspect_ratio <= 0)
        camera->aspect_ratio = 1.0;
    if (camera->img_width <= 0)
        camera->img_width = 100;
    if (camera->samples_per_pixel <= 0)
        camera->samples_per_pixel = 10;
    if (camera->max_depth <= 0)
        camera->max_depth = 10;

    camera->img_height = (i32)(camera->img_width / camera->aspect_ratio);
    camera->img_height = (camera->img_height < 1) ? 1 : camera->img_height;

    camera->pixel_samples_scale = 1.0 / camera->samples_per_pixel;

    camera->center = (Point3){.x = 0.0, .y = 0.0, .z = 0.0};

    f32 focal_length = 1.0;
    f32 viewport_height = 2.0;
    f32 viewport_width =
        viewport_height * ((f32)camera->img_width / camera->img_height);

    // Calculate the vectors across the horizontal and down the vertical
    // viewport edges.
    Vec3f32 viewport_u = {.x = viewport_width, .y = 0.0, .z = 0.0};
    Vec3f32 viewport_v = {.x = 0.0, .y = -viewport_height, .z = 0.0};

    // Calculate the horizontal and vertical delta vectors from pixel to pixel.
    camera->pixel_delta_u = vec3f32DivScalar(viewport_u, camera->img_width);
    camera->pixel_delta_v = vec3f32DivScalar(viewport_v, camera->img_height);

    // Calculate the location of the upper left pixel.
    Vec3f32 viewport_upper_left = vec3f32Sub(
        vec3f32Sub(
            vec3f32Sub(camera->center, (Vec3f32){{0, 0, focal_length}}),
            vec3f32DivScalar(viewport_u, 2)
        ),
        vec3f32DivScalar(viewport_v, 2)
    );

    camera->pixel00_loc = vec3f32Add(
        viewport_upper_left,
        vec3f32MultScalar(
            vec3f32Add(camera->pixel_delta_u, camera->pixel_delta_v), 0.5
        )
    );
}

Color cameraRayColor(
    Camera* camera, Ray* r, i32 depth, bn_array(HitRecord) world
) {
    // If we've exceeded the ray bounce limit, no more light is gathered.
    if (depth <= 0)
        return (Color){0};

    HitRecord rec;
    if (hitRecordHitArray(r, intervalInit(0.001, infinity), world, &rec)) {
        Ray scattered = {0};
        Color attenuation = {0};
        if (materialScatter(rec.mat, r, &rec, &attenuation, &scattered)) {
            return vec3f32Mult(
                cameraRayColor(camera, &scattered, depth - 1, world),
                attenuation
            );
        }

        return (Color){0};
    }

    Vec3f32 unit_direction = vec3f32UnitVector(r->direction);
    f32 a = 0.5 * (unit_direction.y + 1.0);

    // “linear blend”, or “linear interpolation”, commonly referred to as a lerp
    // between two values.
    // blended_value = (1-a) * start_value + a * end_value
    return vec3f32Add(
        vec3f32MultScalar((Color){.x = 1.0, .y = 1.0, .z = 1.0}, (1.0 - a)),
        vec3f32MultScalar((Color){.x = 0.5, .y = 0.7, .z = 1.0}, a)
    );
}

Vec3f32 sampleSquare() {
    return (Vec3f32){
        .x = f32Random() - 0.5,
        .y = f32Random() - 0.5,
        .z = 0,
    };
}

Ray cameraGetRay(Camera* camera, i32 i, i32 j) {
    // Construct a camera ray originating from the origin and directed at
    // randomly sampled point around the pixel location i, j.
    Vec3f32 offset = sampleSquare();

    Vec3f32 pixel_sample = vec3f32Add(
        camera->pixel00_loc,
        vec3f32Add(
            vec3f32MultScalar(camera->pixel_delta_u, (i + offset.x)),
            vec3f32MultScalar(camera->pixel_delta_v, (j + offset.y))
        )
    );

    Vec3f32 ray_origin = camera->center;
    Vec3f32 ray_direction = vec3f32Sub(pixel_sample, ray_origin);

    return (Ray){.origin = ray_origin, .direction = ray_direction};
}

void cameraRender(Camera* camera, bn_array(HitRecord) world) {
    cameraInit(camera);

    // render
    // https://en.wikipedia.org/wiki/Netpbm
    FILE* f_ptr = bn_fileOpen(strLit("image.ppm"), BN_FileMode_Write);

    fprintf(f_ptr, "P3\n");
    fprintf(f_ptr, "%d %d\n", camera->img_width, camera->img_height);
    fprintf(f_ptr, "255\n");

    for (i32 j = 0; j < camera->img_height; j++) {
        i32 pct = (j * 100) / camera->img_height;
        bn_logInfof(
            "Scanlines remaining: %d (%d%%)", (camera->img_height - j), pct
        );
        for (i32 i = 0; i < camera->img_width; i++) {
            Color pixel_color = {0};
            for (i32 sample = 0; sample < camera->samples_per_pixel; sample++) {
                Ray r = cameraGetRay(camera, i, j);
                Color ray_color =
                    cameraRayColor(camera, &r, camera->max_depth, world);

                pixel_color = vec3f32Add(pixel_color, ray_color);
            }
            Color scaled_pixel_color =
                vec3f32MultScalar(pixel_color, camera->pixel_samples_scale);
            writeColor(f_ptr, &scaled_pixel_color);
        }
    }
    bn_logInfof("Done");

    bn_fileClose(f_ptr);
}
