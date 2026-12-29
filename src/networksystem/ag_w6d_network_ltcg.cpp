// @decomp-ltcg
// Source Engine: Network server client activation and dynamic-light allocation hooks.
#include "tier0/platform.h"
#include <string.h>

// =============================================================================
// 0x140308850 CClient::vfunc_4
// =============================================================================
struct CClientObj4
{
    u8 pad00[0x5a1];
    u8 flag5a1;         // +0x5a1
    u8 pad5a2[0x49e72];
    s32 slotId;         // +0x4a414
};

extern s32 g_ServerNextClientId;     // 0x16073ae10
extern void* g_pLastConnectedClient; // 0x14b37d070

// @decomp va=0x140308850 symbol=CClient_vfunc_4 status=cleaned name=CClient::vfunc_4 subsys=network
extern "C" DECOMP_NOINLINE void __fastcall CClient_vfunc_4(CClientObj4* self)
{
    s32 n = g_ServerNextClientId;
    self->slotId = n - 1;
    g_pLastConnectedClient = self;
    self->flag5a1 = 1;
}

// =============================================================================
// 0x1402c0bc0 Dlight_AllocSlot
// =============================================================================
struct ConVarIntL { u8 pad00[0x6c]; s32 value; };
struct Dlight80L { u8 pad00[0x2c]; s32 key; u8 pad30[0x20]; };
extern Dlight80L g_Dlights2c0[];     // 0x16073a2c0
extern ConVarIntL* g_pDlightCv2c0;   // 0x1418093f8
extern u32 g_DlightMask2c0;          // 0x14b37bd20

extern "C" s32 __fastcall Dlight_FindSlot_Real(s32 key, s32 unused2, s32 keyCopy); // 0x1402c0980
static DECOMP_NOINLINE s32 __fastcall Dlight_FindSlot_Stub(s32 key, s32 /*unused2*/, s32 keyCopy)
{
    return Dlight_FindSlot_Real(key, 0, keyCopy);
}

extern "C" __declspec(dllexport) s32 __cdecl _ag_w6d_keep_dlight_stub(s32 a, s32 b, s32 c)
{
    return Dlight_FindSlot_Stub(a, b, c);
}

// @decomp va=0x1402c0bc0 symbol=Dlight_AllocSlot status=cleaned name=sub_1402c0bc0 subsys=network
extern "C" DECOMP_NOINLINE Dlight80L* __fastcall Dlight_AllocSlot(s32 key)
{
    s32 idx = Dlight_FindSlot_Stub(key, 0, key);
    Dlight80L* dl = &g_Dlights2c0[idx];
    memset(dl, 0, sizeof(*dl));
    dl->key = key;
    if (g_pDlightCv2c0->value != 0)
        g_DlightMask2c0 |= (1u << idx);
    return dl;
}
