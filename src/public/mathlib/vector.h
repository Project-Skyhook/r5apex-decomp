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

    Vector Add(const Vector& v) const { return { x + v.x, y + v.y, z + v.z }; }
    Vector Sub(const Vector& v) const { return { x - v.x, y - v.y, z - v.z }; }
    Vector Scale(vec_t s) const { return { x * s, y * s, z * s }; }
    vec_t Dot(const Vector& v) const { return x * v.x + y * v.y + z * v.z; }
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

static_assert(sizeof(Vector2D) == 8, "Unexpected sizeof(Vector2D)");
static_assert(sizeof(Vector) == 12, "Unexpected sizeof(Vector)");
static_assert(sizeof(Vector4D) == 16, "Unexpected sizeof(Vector4D)");
static_assert(sizeof(QAngle) == 12, "Unexpected sizeof(QAngle)");
static_assert(sizeof(Quaternion) == 16, "Unexpected sizeof(Quaternion)");
static_assert(sizeof(Color32) == 4, "Unexpected sizeof(Color32)");
