#pragma once

#include "bn.h"
#include "interval.h"
#include "utils.h"

typedef struct {
    Point3 origin;
    Vec3f32 direction;
} Ray;

Point3 rayAt(Ray* ray, f32 t);

typedef enum {
    HitRecordType_Sphere,
} HitRecordType;

typedef struct Material Material;

typedef struct {
    Point3 p;
    Vec3f32 normal;
    f32 t;
    bool front_face;
    HitRecordType type;
    Material* mat;

    Point3 center; // for sphere
    f32 radius;    // for sphere
} HitRecord;

void hitRecordSetFaceNormal(
    HitRecord* hr, const Ray* r, const Vec3f32* outward_normal
);
bool hitRecordHit(Ray* r, Interval ray_t, HitRecord* rec);
bool hitRecordHitArray(
    Ray* r, Interval ray_t, bn_array(HitRecord) objects, HitRecord* rec
);
