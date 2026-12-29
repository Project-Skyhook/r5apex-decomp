// Client entities: computes and returns a player vector.
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace ClientPlayerVector
{
struct Vector
{
    float x, y, z;

    void Copy(const Vector& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};

extern "C" Vector g_PlayerVector_16A2E4E60;
extern "C" void GetPlayerVector_140858710(byte*, Vector*, bool);

static FORCEINLINE byte* GetState(byte* player)
{
    if (byte* state = *reinterpret_cast<byte**>(player + 0x2f50))
        return state;
    return player + 0x2cc0;
}

// @decomp va=0x14085ef20 symbol=GetPlayerVector_14085EF20 status=cleaned name=GetPlayerVector subsys=client_entities
extern "C" DECOMP_NOINLINE Vector* GetPlayerVector_14085EF20(byte* player)
{
    byte* state = GetState(player);
    if (state[0x18a])
        g_PlayerVector_16A2E4E60.Copy(*reinterpret_cast<Vector*>(state + 0x228));
    else if (player[0x3a92])
        g_PlayerVector_16A2E4E60.Copy(*reinterpret_cast<Vector*>(player + 0x1b68));
    else
    {
        Vector result;
        GetPlayerVector_140858710(player, &result, true);
        g_PlayerVector_16A2E4E60.Copy(result);
    }
    return &g_PlayerVector_16A2E4E60;
}
}

