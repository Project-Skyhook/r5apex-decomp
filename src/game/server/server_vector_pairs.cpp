#include "mathlib/vector.h"

namespace
{
struct VectorPair
{
    Vector first;
    Vector second;
};

extern "C" VectorPair g_vectorPairs_14D4ECC80[];
extern "C" float g_vectorParameter_14D4ECEF4;
}

// @decomp va=0x140e13ca0 size=33 symbol=SetSecondVector_140E13CA0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetSecondVector_140E13CA0(int index, float x, float y, float z)
{
    VectorPair& pair = g_vectorPairs_14D4ECC80[index];
    pair.second.x = x;
    pair.second.y = y;
    pair.second.z = z;
}

// @decomp va=0x140e13cd0 size=32 symbol=SetFirstVector_140E13CD0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetFirstVector_140E13CD0(int index, float x, float y, float z)
{
    Vector& value = g_vectorPairs_14D4ECC80[index].first;
    value.x = x;
    value.y = y;
    value.z = z;
}

// @decomp va=0x140e13cf0 size=9 symbol=SetVectorParameter_140E13CF0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetVectorParameter_140E13CF0(float scale)
{
    g_vectorParameter_14D4ECEF4 = scale;
}
