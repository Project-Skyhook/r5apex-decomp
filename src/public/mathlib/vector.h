#pragma once

#include "tier0/platform.h"

struct Vector2D
{
    vec_t x;
    vec_t y;
};

struct Vector
{
    vec_t x;
    vec_t y;
    vec_t z;
};

struct Vector4D
{
    vec_t x;
    vec_t y;
    vec_t z;
    vec_t w;
};

struct QAngle
{
    vec_t x;
    vec_t y;
    vec_t z;
};

struct Quaternion
{
    vec_t x;
    vec_t y;
    vec_t z;
    vec_t w;
};

struct Color32
{
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};
