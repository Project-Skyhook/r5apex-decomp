// @decomp-ltcg
// Source Engine: Network server client activation hook.
#include "tier0/platform.h"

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
