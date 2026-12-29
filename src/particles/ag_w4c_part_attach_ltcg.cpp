// @decomp-ltcg
// Source Engine entity attachment helper with LTCG register preservation.

#include "tier0/platform.h"
#include <intrin.h>

struct GlobalVars
{
    u8    pad_00[0x10];
    float curtime;
    u8    pad_14[0x64];
    u8*   edictList;
};

struct TimeCfg
{
    u8    pad_00[0x68];
    float duration;
};

struct EntAttachObj
{
    void**       vtbl;
    u8           pad_08[0x50];
    s16          entIndex;      // +0x58
    u8           pad_5a[0x7e];
    volatile u32 flagsD8;       // +0xd8
    u8           pad_dc[0x500];
    volatile u8  flag5dc;       // +0x5dc
    u8           pad_5dd[0xda7];
    float        nextTime1384;  // +0x1384
};

extern "C" {
extern GlobalVars* g_pGlobals_14d4ec368;
extern TimeCfg*    g_pTimeCfg_1427bccb8;

void __fastcall sub_140b7a450(EntAttachObj* self, EntAttachObj* other);
}

static volatile u64 g_attachSink;

// Leaf helper preserving caller registers under LTCG.
static DECOMP_NOINLINE void sub_140de3350(void*, EntAttachObj* self)
{
    g_attachSink = reinterpret_cast<u64>(self);
}

extern "C" __declspec(dllexport) void __keep_ag_w4c_part_attach_ltcg(EntAttachObj* s)
{
    sub_140de3350(nullptr, s);
}

// @decomp va=0x140b7add0 symbol=Ent_Attach_140B7ADD0 status=cleaned name=sub_140b7add0 subsys=particles
extern "C" DECOMP_NOINLINE void Ent_Attach_140B7ADD0(EntAttachObj* self, EntAttachObj* other)
{
    if (!other || !reinterpret_cast<bool(*)(EntAttachObj*)>(other->vtbl[0x2e8 / 8])(other))
        other = nullptr;
    sub_140b7a450(self, other);
    self->flag5dc = 1;
    u32 oldFlags = self->flagsD8;
    u32 newFlags = oldFlags | (1u << 22);
    if (oldFlags != newFlags)
    {
        if (self->entIndex != -1)
        {
            volatile s16* edictFlags = reinterpret_cast<volatile s16*>(
                g_pGlobals_14d4ec368->edictList + static_cast<s64>(self->entIndex) * 2 + 0x40);
            _InterlockedOr16(edictFlags, 0x200);
        }
        self->flagsD8 = newFlags;
    }
    sub_140de3350(nullptr, self);
    self->nextTime1384 = g_pTimeCfg_1427bccb8->duration + g_pGlobals_14d4ec368->curtime;
}
