#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// HUD panel/IPanel forwarders and command buffer dispatch helpers
// ---------------------------------------------------------------------------

namespace W13HudSurf
{

struct IPanelVGui
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0;
    virtual void SetZPos(u64 vpanel, int zpos) = 0;            // +0x088
    virtual void vf090() = 0; virtual void vf098() = 0; virtual void vf0a0() = 0; virtual void vf0a8() = 0;
    virtual void vf0b0() = 0; virtual void vf0b8() = 0; virtual void vf0c0() = 0; virtual void vf0c8() = 0;
    virtual void vf0d0() = 0; virtual void vf0d8() = 0; virtual void vf0e0() = 0; virtual void vf0e8() = 0;
    virtual void vf0f0() = 0; virtual void vf0f8() = 0; virtual void vf100() = 0; virtual void vf108() = 0;
    virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0; virtual void vf128() = 0;
    virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0;
    virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0; virtual void vf168() = 0;
    virtual void vf170() = 0; virtual void vf178() = 0; virtual void vf180() = 0; virtual void vf188() = 0;
    virtual void vf190() = 0; virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0;
    virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void MoveToFront(u64 vpanel) = 0;                  // +0x1c0
    virtual void vf1c8() = 0;
    virtual void SetTabPosition(u64 vpanel, int pos) = 0;      // +0x1d0
};

struct IVGuiPanel
{
    virtual u64 GetVPanel() = 0;
};

struct HudPanelWrap
{
    u8          pad_00[0x28];
    IVGuiPanel* m_pPanel; // +0x28
};

struct CmdFloat8
{
    void (*fn)(void* ctx, float a1, float a2, float a3, float a4, float a5, float a6, float a7, float a8); // +0x00
    void* ctx;  // +0x08
    float a1;   // +0x10
    float a2;   // +0x14
    float a3;   // +0x18
    float a4;   // +0x1c
    float a5;   // +0x20
    float a6;   // +0x24
    float a7;   // +0x28
    float a8;   // +0x2c
};

struct CmdReader
{
    u8   pad_00[8];
    u8*  m_pBuf;    // +0x08
    u8   pad_10[4];
    u32  m_nOffset; // +0x14
};

} // namespace W13HudSurf

using namespace W13HudSurf;

extern "C"
{
    extern IPanelVGui* g_pVGuiPanel_w13hs;
    void w13hs_register_remote_fn(void* self, const char* name, void* fn);
    void w13hs_RemoteFunctionCall(void);
    void w13hs_RemoteUntypedFunctionCall(void);
    void w13hs_RemoteFunctionCallsChecksum(void);
}

// @decomp va=0x140981bb0 symbol=W13HS_SetZPos status=matched name=sub_140981bb0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void W13HS_SetZPos(HudPanelWrap* self, int zpos)
{
    IPanelVGui* p = g_pVGuiPanel_w13hs;
    p->SetZPos(self->m_pPanel->GetVPanel(), zpos);
}

// @decomp va=0x140981d60 symbol=W13HS_SetTabPosition status=matched name=sub_140981d60 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void W13HS_SetTabPosition(HudPanelWrap* self, int pos)
{
    IPanelVGui* p = g_pVGuiPanel_w13hs;
    p->SetTabPosition(self->m_pPanel->GetVPanel(), pos);
}

// @decomp va=0x140981e20 symbol=W13HS_MoveToFront status=matched name=sub_140981e20 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void W13HS_MoveToFront(HudPanelWrap* self)
{
    IPanelVGui* p = g_pVGuiPanel_w13hs;
    p->MoveToFront(self->m_pPanel->GetVPanel());
}

// @decomp va=0x1409507e0 symbol=W13HS_DispatchCmdFloat8 status=matched name=sub_1409507e0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void W13HS_DispatchCmdFloat8(CmdReader* r)
{
    CmdFloat8* c = reinterpret_cast<CmdFloat8*>(r->m_pBuf + r->m_nOffset);
    c->fn(c->ctx, c->a1, c->a2, c->a3, c->a4, c->a5, c->a6, c->a7, c->a8);
    r->m_nOffset += sizeof(CmdFloat8);
}
