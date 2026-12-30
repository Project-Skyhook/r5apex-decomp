// @decomp-flags /d2SSAOptimizer-
#include "mathlib/vector.h"

extern "C" Vector g_ClientAngles_16A2DA490;
extern "C" Vector g_ClientViewOverride_16A2E4E70;
extern "C" void Entity_ComputeAngles_140856C10(u8*, Vector*);

static FORCEINLINE Vector* ReadViewAngles(u8* self, Vector& output, bool allowOverride)
{
    u8* state = *reinterpret_cast<u8**>(self + 0x2f50);
    if (!state)
        state = self + 0x2cc0;
    if (state[0x18a])
    {
        auto& angles = *reinterpret_cast<Vector*>(state + 0x234);
        output.x = angles.x;
        output.y = angles.y;
        output.z = angles.z;
    }
    else if (allowOverride && self[0x3a92])
    {
        auto& angles = *reinterpret_cast<Vector*>(self + 0x1b74);
        output.x = angles.x;
        output.y = angles.y;
        output.z = angles.z;
    }
    else
    {
        using Query = bool (*)(u8*);
        Vector angles;
        if ((*reinterpret_cast<Query**>(self))[0x4b8 / 8](self) && self[0x3a92] &&
            (*reinterpret_cast<Query**>(self))[0x4b8 / 8](self) && self[0x3a93])
            Entity_ComputeAngles_140856C10(self, &angles);
        else
            angles = *reinterpret_cast<Vector*>(self + 0x1ebc);
        output.x = angles.x;
        output.y = angles.y;
        output.z = angles.z;
    }
    return &output;
}

// @decomp va=0x14085f130 symbol=GetClientViewAngles_14085F130 status=cleaned name=GetClientViewAngles subsys=client_entities
extern "C" DECOMP_NOINLINE Vector* GetClientViewAngles_14085F130(u8* self)
{
    return ReadViewAngles(self, g_ClientAngles_16A2DA490, false);
}

// @decomp va=0x14085f010 symbol=GetClientViewOverride_14085F010 status=cleaned name=GetClientViewOverride subsys=client_entities
extern "C" DECOMP_NOINLINE Vector* GetClientViewOverride_14085F010(u8* self)
{
    return ReadViewAngles(self, g_ClientViewOverride_16A2E4E70, true);
}
