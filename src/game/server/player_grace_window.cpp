// @decomp-flags /fp:precise
#include "game/server/entity_handle_lookup.h"
#include <intrin.h>

namespace
{
struct GlobalVars
{
    u8    pad_00[0x44];
    float interval; // +0x44
};

extern "C" GlobalVars* g_pGlobals_14d4ec368;

static FORCEINLINE void* LookupHandle(u32 h)
{
    // Keep a separate slot index while checking the original handle.
    unsigned id;
    _addcarry_u32(0, h, 0, &id);
    if (h == 0xffffffffu)
        return nullptr;
    u16 i = static_cast<u16>(id);
    u32 s = h >> 16;
    const auto* e = &ServerHandles::g_EntInfoList_14241F1A8[i];
    if (e->serial != s)
        return nullptr;
    return e->entity;
}
}

// @decomp va=0x140bf45d0 symbol=Player_IsInGraceWindow_140BF45D0 status=cleaned name=Player_IsInGraceWindow subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Player_IsInGraceWindow_140BF45D0(u8* self)
{
    if (self[0x6efc] == 0)
    {
        auto* target = static_cast<u8*>(LookupHandle(*reinterpret_cast<u32*>(self + 0x6ef8)));
        if (!target || target[0x499] != 0)
            return false;
    }
    float w1 = *reinterpret_cast<float*>(self + 0x6f44);
    GlobalVars* g = g_pGlobals_14d4ec368;
    if (w1 > 0.0f)
    {
        float now = static_cast<float>(*reinterpret_cast<s32*>(self + 0x6be4)) * g->interval +
                    *reinterpret_cast<float*>(self + 0x6be8);
        if ((now - *reinterpret_cast<float*>(self + 0x6f30)) > w1)
            return false;
    }
    if (self[0x6ecc] != 0)
    {
        float w2 = *reinterpret_cast<float*>(self + 0x6f34);
        if (w2 > 0.0f)
        {
            float now = static_cast<float>(*reinterpret_cast<s32*>(self + 0x6be4)) * g->interval +
                        *reinterpret_cast<float*>(self + 0x6be8);
            if (now > w2)
                return false;
        }
    }
    return true;
}
