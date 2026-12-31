#pragma once
#include "mathlib/vector.h"

namespace ServerEntityProxy
{
struct Cells { int x, y, z; };

struct State
{
    int tick;
    bool hasOrigin;
    bool hasAngles;
    byte reserved[0xc4 - 6];
    Vector origin;
    Cells cell;
    float angles[3];
};

struct Entity
{
    byte base[0x22c];
    unsigned flags;
    byte gap[0x308 - 0x230];
    byte mode;
    byte pad[0x540 - 0x309];
    int width;
    byte reserved[4];
    Cells localCell;
    Vector localOrigin;
    float angles[3];
    byte tail[0x15e4 - 0x56c];
    Cells cell;
    Vector origin;
};

static_assert(offsetof(State, origin) == 0xc4 && offsetof(State, angles) == 0xdc, "Recorded transforms");
static_assert(offsetof(Entity, localCell) == 0x548 && offsetof(Entity, localOrigin) == 0x554, "Local transforms");
static_assert(offsetof(Entity, width) == 0x540 && offsetof(Entity, origin) == 0x15f0, "Entity transforms");

struct Provider
{
    virtual void Reserved() = 0;
    virtual State* Get(Entity*) = 0;
};

extern "C" bool g_Enabled_14D4EBF4C;
extern "C" Provider* g_Provider_14238DC98;
extern "C" void Update_140D03560(Entity*, State*);
}
