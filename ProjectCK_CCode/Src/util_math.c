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

float atan2_deg(float x, float y)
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
        angle_rad = 1.57079632679f - inv_z / (1.0f + 0.28125f * inv_z * inv_z);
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
