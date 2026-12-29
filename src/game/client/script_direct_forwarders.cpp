#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client script forwarding methods: camo, pinged state, swap, crosshair, and melee.
// ---------------------------------------------------------------------------

extern "C" void SQ_FieldError_8DDB70(const char* format, ...); // 0x1408ddb70
extern "C" void Sub_1406713F0(void* self, u8 a, u8 b, u8 c); // 0x1406713f0
extern bool g_InPrediction_1423312E8;
extern const byte* g_CamoTable_14D40B2C0;
extern int g_CrosshairState_14D41510C;

// @decomp va=0x1405f9ed0 symbol=Method_SetCamo_1405F9ED0 status=cleaned name=Method_SetCamo subsys=client_entities
extern "C" DECOMP_NOINLINE void Method_SetCamo_1405F9ED0(byte* self, int camo)
{
    if (camo < -1 || camo >= *reinterpret_cast<const int*>(g_CamoTable_14D40B2C0 + 0x10))
    {
        SQ_FieldError_8DDB70("Tried to set camo out of valid range\n");
        return;
    }
    *reinterpret_cast<int*>(self + 0xe54) = camo;
}

// @decomp va=0x140619e60 symbol=Method_PopPingedState_140619E60 status=cleaned name=Method_PopPingedState subsys=client_entities
extern "C" DECOMP_NOINLINE void Method_PopPingedState_140619E60(byte* self)
{
    if (!*reinterpret_cast<u32*>(self + 0x384))
    {
        SQ_FieldError_8DDB70("Entity is not marked with PushPingedState() (too many pops?).");
        return;
    }
    --*reinterpret_cast<u32*>(self + 0x384);
}

// @decomp va=0x14067b420 symbol=Method_SetSwapSlot_14067B420 status=cleaned name=Method_SetSwapSlot subsys=client_entities
extern "C" DECOMP_NOINLINE void Method_SetSwapSlot_14067B420(byte* self, int slot)
{
    if (static_cast<u32>(slot) + 1u <= 9u)
        *reinterpret_cast<int*>(self + 0x4060) = slot;
    else
        SQ_FieldError_8DDB70("Must set hold to swap slot to a value between -1 and %i. Not %i\n", 9, slot);
}

// @decomp va=0x140772610 symbol=Method_SetCrosshairState_140772610 status=cleaned name=Method_SetCrosshairState subsys=client_entities
extern "C" DECOMP_NOINLINE void Method_SetCrosshairState_140772610(int state)
{
    if (static_cast<u32>(state) <= 2)
        g_CrosshairState_14D41510C = state;
    else
        SQ_FieldError_8DDB70("Enum state value %d does not index CROSSHAIR_STATE_COUNT", state);
}

// @decomp va=0x140869360 symbol=Method_SetMeleeState_140869360 status=cleaned name=Method_SetMeleeState subsys=client_entities
extern "C" DECOMP_NOINLINE void Method_SetMeleeState_140869360(byte* self, int state)
{
    if (static_cast<u32>(state) <= 8)
        *reinterpret_cast<int*>(self + 0x2c90) = state;
    else
        SQ_FieldError_8DDB70("CPlayer::PlayerMelee_SetState: State %d is out of allowed range [0, %d]\n", state, 9);
}

// @decomp va=0x1408693d0 symbol=Method_Forward_1408693D0 status=cleaned name=Method_Forward subsys=client_entities
extern "C" DECOMP_NOINLINE void Method_Forward_1408693D0(void* self, u8 a, u8 b, u8 c)
{
    Sub_1406713F0(self, a, b, c);
}

// @decomp va=0x1408693e0 symbol=Method_SetPredictionFlag_1408693E0 status=cleaned name=Method_SetPredictionFlag_1408693E0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Method_SetPredictionFlag_1408693E0(byte* self)
{
    if (!g_InPrediction_1423312E8)
    {
        SQ_FieldError_8DDB70("Client script can only run this inside of player prediction.");
        return;
    }
    self[0x2814] = 1;
}

// @decomp va=0x140869400 symbol=Method_SetPredictionFlag_140869400 status=cleaned name=Method_SetPredictionFlag_140869400 subsys=client_entities
extern "C" DECOMP_NOINLINE void Method_SetPredictionFlag_140869400(byte* self)
{
    if (!g_InPrediction_1423312E8)
    {
        SQ_FieldError_8DDB70("Client script can only run this inside of player prediction.");
        return;
    }
    self[0x2814] = 0;
}

// @decomp va=0x140871370 symbol=Method_SetClientOffset_140871370 status=cleaned name=Method_SetClientOffset_140871370 subsys=client_entities
extern "C" DECOMP_NOINLINE void Method_SetClientOffset_140871370(byte* self, float value)
{
    if (!self[0x3214])
    {
        SQ_FieldError_8DDB70("\"scriptOffsetClientOnly\" mode must be set on the server");
        return;
    }
    *reinterpret_cast<float*>(self + 0x323c) = value;
}

// @decomp va=0x140871390 symbol=Method_SetClientOffset_140871390 status=cleaned name=Method_SetClientOffset_140871390 subsys=client_entities
extern "C" DECOMP_NOINLINE void Method_SetClientOffset_140871390(byte* self, float value)
{
    if (!self[0x3214])
    {
        SQ_FieldError_8DDB70("\"scriptOffsetClientOnly\" mode must be set on the server");
        return;
    }
    *reinterpret_cast<float*>(self + 0x3240) = value;
}

// @decomp va=0x14087aa20 symbol=Method_AddWaypointFlags_14087AA20 status=cleaned name=Method_AddWaypointFlags subsys=client_entities
extern "C" DECOMP_NOINLINE void Method_AddWaypointFlags_14087AA20(byte* self, int flags)
{
    if (flags < 0)
    {
        SQ_FieldError_8DDB70("Invalid waypoint flag passed in of %i\n", flags);
        return;
    }
    *reinterpret_cast<int*>(self + 0xccc) |= flags;
}

// @decomp va=0x14087aa40 symbol=Method_RemoveWaypointFlags_14087AA40 status=cleaned name=Method_RemoveWaypointFlags subsys=client_entities
extern "C" DECOMP_NOINLINE void Method_RemoveWaypointFlags_14087AA40(byte* self, int flags)
{
    if (flags < 0)
    {
        SQ_FieldError_8DDB70("Invalid waypoint flag passed in of %i\n", flags);
        return;
    }
    *reinterpret_cast<int*>(self + 0xccc) &= ~flags;
}

// @decomp va=0x140890940 symbol=Method_SetMoverFlag_140890940 status=cleaned name=Method_SetMoverFlag_140890940 subsys=client_entities
extern "C" DECOMP_NOINLINE void Method_SetMoverFlag_140890940(byte* self, u8 value)
{
    if (!self[0x1440])
    {
        SQ_FieldError_8DDB70("Client script can only call this on client-created script movers.\n");
        return;
    }
    self[0x1448] = value;
}

// @decomp va=0x140890960 symbol=Method_SetMoverFlag_140890960 status=cleaned name=Method_SetMoverFlag_140890960 subsys=client_entities
extern "C" DECOMP_NOINLINE void Method_SetMoverFlag_140890960(byte* self, u8 value)
{
    if (!self[0x1440])
    {
        SQ_FieldError_8DDB70("Client script can only call this on client-created script movers.\n");
        return;
    }
    self[0x14f8] = value;
}

// @decomp va=0x1409695d0 symbol=Method_CheckLightIndex_1409695D0 status=cleaned name=Method_CheckLightIndex subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Method_CheckLightIndex_1409695D0(void*, int light)
{
    if (static_cast<u32>(light) > 3)
        SQ_FieldError_8DDB70("SetScreenLightColor called with invalid lightIndex %d\n", light);
}
