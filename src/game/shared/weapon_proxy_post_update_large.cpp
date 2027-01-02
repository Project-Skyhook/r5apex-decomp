#include "tier0/index_bits.h"
// Source Engine: Handles predicted first-person proxy post-data-update synchronization.
#include "tier0/platform.h"

namespace
{
struct Slot
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};

extern "C" Slot g_Entities_141F33F58[];

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle != ~0u)
    {
        unsigned indexValue = handle == ~0u ? 0xFFFFu : handle & 0xFFFF;
        auto& slot = g_Entities_141F33F58[indexValue];
        if (slot.serial == IndexOps::ThroughCarry(handle >> 16))
            return slot.entity;
    }
    return nullptr;
}

extern "C" void BasePostDataUpdate_1405F5FC0(byte*, int, float, float);
extern "C" void PlayerUpdate_1406838D0(byte*);
extern "C" void Attach_14061E9A0(byte*, byte*);
}

// @decomp va=0x1409c99b0 symbol=PredictedProxy_PostDataUpdate_1409C99B0 status=cleaned name=C_PredictedFirstPersonProxy::vfunc_9 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void PredictedProxy_PostDataUpdate_1409C99B0(byte* self, int type, float oldTime, float newTime)
{
    BasePostDataUpdate_1405F5FC0(self, type, oldTime, newTime);
    auto& current = *reinterpret_cast<int*>(self + 0x3D0);
    auto& previous = *reinterpret_cast<int*>(self + 0x1350);
    auto& handle = *reinterpret_cast<unsigned*>(self + 0x424);
    if (previous != current)
    {
        if (auto owner = Resolve(handle))
        {
            using Query = byte* (*)(byte*);
            auto player = (*reinterpret_cast<Query**>(owner))[0x550 / 8](owner);
            using Check = bool (*)(byte*);
            if (player && (*reinterpret_cast<Check**>(player))[0x4B8 / 8](player) && player[0x3A92])
                PlayerUpdate_1406838D0(player);
        }
        previous = current;
    }
    if (type == 1)
    {
        if (auto owner = Resolve(handle))
            Attach_14061E9A0(self - 0x18, owner + 0x108);
    }
}
