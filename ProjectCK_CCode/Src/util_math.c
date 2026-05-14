/*
 * util_math.c
 *
 *  Created on: Apr 24, 2026
 *      Author: Duy
 */
#include "util_math.h"

float sqrt(float n)
{
    if (n <= 0.0f) return 0.0f;
    float x = n;
    for (int i = 0; i < 15; i++)
    {
        x = 0.5f * (x + n / x);
    }
    return x;
}

float atan2_deg(float y, float x)
{
    if (x == 0.0f)
    {
        if (y > 0.0f) return 90.0f;
        if (y < 0.0f) return -90.0f;
        return 0.0f;
    }

    float z = y / x;
    float abs_z = (z < 0.0f) ? -z : z;
    float angle_rad;

    if (abs_z > 1.0f)
    {
        float inv_z = 1.0f / abs_z;
        angle_rad = HALF_PI - inv_z / (1.0f + 0.28125f * inv_z * inv_z);
    }
    else
    {
        angle_rad = abs_z / (1.0f + 0.28125f * abs_z * abs_z);
    }

    if (z < 0.0f) angle_rad = -angle_rad;

    float angle_deg = angle_rad * 57.29577951f;

    if (x < 0.0f)
    {
        if (y >= 0.0f) return angle_deg + 180.0f;
        else return angle_deg - 180.0f;
    }
    return angle_deg;
}

inline float abs(float x) {
    return (x < 0.0f) ? -x : x;
}

float sin(float x) {
    while (x >  PI) x -= TWO_PI;
    while (x < -PI) x += TWO_PI;

    if (x > HALF_PI) {
        x = PI - x;
    } else if (x < -HALF_PI) {
        x = -PI - x;
    }

    float x2 = x * x;

    return x * (1.0f - x2 * (0.166666666f - x2 * 0.008333333f));
}

inline float cos(float x) {
    return sin(x + HALF_PI);
}
