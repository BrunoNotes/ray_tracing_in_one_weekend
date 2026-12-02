#pragma once

#include "bn.h"
#include "ray.h"

struct Material {};

bool materialScatter(
    Ray* r_in, BN_arrayHitRecord* rec, Color* attenuation, Ray* scattered
) {
    return false;
}
