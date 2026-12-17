#pragma once

#include "bn_math.h"

typedef struct {
    f32 min, max;
} Interval;

Interval intervalEmpty(void);
Interval intervalUniverse(void);
Interval intervalInit(f32 min, f32 max);
f32 intervalSize(Interval i);
bool intervalContains(Interval i, f32 x);
bool intervalSurrounds(Interval i, f32 x);
f32 intervalClamp(Interval i, f32 x);
