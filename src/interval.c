#include "interval.h"

Interval intervalEmpty(void) {
    return (Interval){INFINITY, -INFINITY};
}

Interval intervalUniverse(void) {
    return (Interval){-INFINITY, INFINITY};
}

Interval intervalInit(f32 min, f32 max) {
    return (Interval){min, max};
}

f32 intervalSize(Interval i) {
    return i.max - i.min;
}

bool intervalContains(Interval i, f32 x) {
    return i.min <= x && x <= i.max;
}

bool intervalSurrounds(Interval i, f32 x) {
    return i.min < x && x < i.max;
}

f32 intervalClamp(Interval i, f32 x) {
    if (x < i.min)
        return i.min;
    if (x > i.max)
        return i.max;
    return x;
}
