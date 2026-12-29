// @decomp-flags /fp:precise
// Source Engine particles: entity constructor.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct GlobalVars_ct
{
    u8    pad_00[0x10];
    float curtime;
    u8    pad_14[0x64];
    u8*   m_pEdicts;
};
} // namespace

extern "C" {
extern GlobalVars_ct* g_pGlobals_14d4ec368;
extern void*          g_vtbl_1414daa50[];
void __fastcall sub_140ce3770(void* self, s32 flag);
}

static FORCEINLINE void MarkEdictDirty_ct(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
    {
        short* flags = reinterpret_cast<short*>(g_pGlobals_14d4ec368->m_pEdicts + 0x40);
        _InterlockedOr16(&flags[idx], 0x200);
    }
}

namespace
{
struct CNetF_b14
{
    float v;
    FORCEINLINE void Set(const float& x)
    {
        if (v != x)
        {
            MarkEdictDirty_ct(reinterpret_cast<u8*>(this) - 0xb14);
            v = x;
        }
    }
};

struct Ent_ct
{
    void*     vtbl;           // 0x000
    u8        pad_008[0x50];
    s16       edict58;        // 0x058
    u8        pad_05a[0xb10 - 0x5a];
    u32       f_b10;          // 0xb10
    CNetF_b14 f_b14;          // 0xb14
    u8        pad_b18[0x1c];
    u32       h_b34[10];      // 0xb34..0xb5b
    u8        pad_b5c[0x28];
    u32       z_b84[8];       // 0xb84..0xba3
    u32       pad_ba4;
    u32       z_ba8;          // 0xba8
    u32       z_bac;          // 0xbac
    u32       z_bb0;          // 0xbb0
    u32       h_bb4;          // 0xbb4
};
} // namespace

// @decomp va=0x140b6e4f0 symbol=Entity_Ctor_ct2 status=cleaned name=sub_140b6e4f0 subsys=particles
extern "C" DECOMP_NOINLINE Ent_ct* Entity_Ctor_ct2(Ent_ct* self)
{
    sub_140ce3770(self, 0);
    self->vtbl = g_vtbl_1414daa50;
    self->f_b10 = 0;
    self->f_b14.v = 0.0f;
    for (int i = 0; i < 10; ++i)
        self->h_b34[i] = 0xffffffffu;
    for (int i = 0; i < 8; ++i)
        self->z_b84[i] = 0;
    self->z_bac = 0;
    self->z_bb0 = 0;
    self->z_ba8 = 0;
    self->h_bb4 = 0xffffffffu;
    self->f_b14.Set(1.0f);
    return self;
}
