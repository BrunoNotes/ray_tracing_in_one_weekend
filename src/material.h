#pragma once

#include "bn.h"
#include "ray.h"

struct Material {};

bool materialScatter(
    Ray* r_in, HitRecord* rec, Color* attenuation, Ray* scattered
) {
    return false;
}
