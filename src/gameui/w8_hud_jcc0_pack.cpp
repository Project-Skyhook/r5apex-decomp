#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// HUD element position, size, and Squirrel array getters
// ---------------------------------------------------------------------------

namespace HudGeomApi
{

struct SQArrayHandle
{
    void* pObj;
    u32   pad0;
    u32   flags;
};

struct IVGuiPanel
{
    virtual void vf000() = 0;
    virtual void vf008() = 0;
    virtual void SetPos(void* vp, int x, int y) = 0;         // +0x10
    virtual void GetPos(void* vp, int& x, int& y) = 0;       // +0x18
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0;
    virtual void vf038() = 0; virtual void vf040() = 0; virtual void vf048() = 0;
    virtual void vf050() = 0;
    virtual void SetSize(void* vp, int w, int h) = 0;        // +0x58
    virtual void GetSize(void* vp, int& w, int& h) = 0;      // +0x60
    virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0;
    virtual void GetMinSize(void* vp, int& w, int& h) = 0;   // +0x98
    virtual void GetMaxSize(void* vp, int& w, int& h) = 0;   // +0xa0
};

struct PanelBase
{
    virtual void* GetVPanel() = 0;                           // +0x000
    virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0;
    virtual void vf038() = 0; virtual void vf040() = 0; virtual void vf048() = 0;
    virtual void vf050() = 0; virtual void vf058() = 0; virtual void vf060() = 0;
    virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0;
    virtual void vf098() = 0; virtual void vf0a0() = 0; virtual void vf0a8() = 0;
    virtual void vf0b0() = 0; virtual void vf0b8() = 0; virtual void vf0c0() = 0;
    virtual void vf0c8() = 0;
    virtual u32 GetScheme() = 0;                             // +0x0d0

    inline void GetPosV(int& x, int& y);
    inline void SetPosV(int x, int y);
    inline void GetSizeV(int& w, int& h);
    inline void GetMinSizeV(int& w, int& h);
    inline void GetMaxSizeV(int& w, int& h);
};

struct AnimSystem
{
    u8  pad_00[0x2e8];
    u16 symXPos; // +0x2e8
    u16 symYPos; // +0x2ea
};

struct HudCtx
{
    u8    pad_00[0xfa20];
    void* m_pScriptMgr; // +0xfa20
};

struct HudElement
{
    u8         pad_00[0x28];
    PanelBase* m_pPanel; // +0x28
    u8         pad_30[0x08];
    HudCtx*    m_pCtx;   // +0x38
};

} // namespace HudGeomApi

using namespace HudGeomApi;

extern "C"
{
    extern IVGuiPanel* g_pVGuiPanel_hg;

    AnimSystem* GetHudAnimSystem_hg();
    void CancelHudAnim_hg(AnimSystem* sys, PanelBase* panel, u16 sym, u16 flags);
    void SQ_CreateArray_hg(void* mgr, SQArrayHandle* out, bool flag);
    void SQ_PushIntPair_hg(void* mgr, SQArrayHandle* arr, int a, int b);
}

inline void PanelBase::GetPosV(int& x, int& y)
{
    IVGuiPanel* pV = g_pVGuiPanel_hg;
    pV->GetPos(GetVPanel(), x, y);
}

inline void PanelBase::SetPosV(int x, int y)
{
    IVGuiPanel* pV = g_pVGuiPanel_hg;
    pV->SetPos(GetVPanel(), x, y);
}

inline void PanelBase::GetSizeV(int& w, int& h)
{
    IVGuiPanel* pV = g_pVGuiPanel_hg;
    pV->GetSize(GetVPanel(), w, h);
}

inline void PanelBase::GetMinSizeV(int& w, int& h)
{
    IVGuiPanel* pV = g_pVGuiPanel_hg;
    pV->GetMinSize(GetVPanel(), w, h);
}

inline void PanelBase::GetMaxSizeV(int& w, int& h)
{
    IVGuiPanel* pV = g_pVGuiPanel_hg;
    pV->GetMaxSize(GetVPanel(), w, h);
}

// @decomp va=0x1409818d0 symbol=HudElement_SetX status=cleaned name=HudElement_SetX subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_SetX(HudElement* self, int newX)
{
    int x, y;
    self->m_pPanel->GetPosV(x, y);
    self->m_pPanel->SetPosV(newX, y);
    PanelBase* p = self->m_pPanel;
    AnimSystem* sys = GetHudAnimSystem_hg();
    CancelHudAnim_hg(sys, p, sys->symXPos, 0xffff);
}

// @decomp va=0x1409819b0 symbol=HudElement_SetY status=cleaned name=HudElement_SetY subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_SetY(HudElement* self, int newY)
{
    int x, y;
    self->m_pPanel->GetPosV(x, y);
    self->m_pPanel->SetPosV(x, newY);
    PanelBase* p = self->m_pPanel;
    AnimSystem* sys = GetHudAnimSystem_hg();
    CancelHudAnim_hg(sys, p, sys->symYPos, 0xffff);
}

// @decomp va=0x140981a90 symbol=HudElement_OffsetX status=cleaned name=HudElement_OffsetX subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_OffsetX(HudElement* self, int dx)
{
    int x, y;
    self->m_pPanel->GetPosV(x, y);
    self->m_pPanel->SetPosV(x + dx, y);
    PanelBase* p = self->m_pPanel;
    AnimSystem* sys = GetHudAnimSystem_hg();
    CancelHudAnim_hg(sys, p, sys->symXPos, 0xffff);
}

// @decomp va=0x14097f120 symbol=HudElement_GetSize status=cleaned name=HudElement_GetSize subsys=hud_and_rui
extern "C" DECOMP_NOINLINE SQArrayHandle* HudElement_GetSize(HudElement* self, SQArrayHandle* out)
{
    int w, h;
    self->m_pPanel->GetSizeV(w, h);
    out->flags = 0;
    out->pObj = nullptr;
    SQ_CreateArray_hg(self->m_pCtx->m_pScriptMgr, out, true);
    SQ_PushIntPair_hg(self->m_pCtx->m_pScriptMgr, out, w, h);
    return out;
}

// @decomp va=0x14097f380 symbol=HudElement_GetPos status=cleaned name=HudElement_GetPos subsys=hud_and_rui
extern "C" DECOMP_NOINLINE SQArrayHandle* HudElement_GetPos(HudElement* self, SQArrayHandle* out)
{
    int x, y;
    self->m_pPanel->GetPosV(x, y);
    out->flags = 0;
    out->pObj = nullptr;
    SQ_CreateArray_hg(self->m_pCtx->m_pScriptMgr, out, true);
    SQ_PushIntPair_hg(self->m_pCtx->m_pScriptMgr, out, x, y);
    return out;
}

// @decomp va=0x14097f600 symbol=HudElement_GetMinSize status=cleaned name=HudElement_GetMinSize subsys=hud_and_rui
extern "C" DECOMP_NOINLINE SQArrayHandle* HudElement_GetMinSize(HudElement* self, SQArrayHandle* out)
{
    int w, h;
    self->m_pPanel->GetMinSizeV(w, h);
    out->flags = 0;
    out->pObj = nullptr;
    SQ_CreateArray_hg(self->m_pCtx->m_pScriptMgr, out, true);
    SQ_PushIntPair_hg(self->m_pCtx->m_pScriptMgr, out, w, h);
    return out;
}

// @decomp va=0x14097f6e0 symbol=HudElement_GetMaxSize status=cleaned name=HudElement_GetMaxSize subsys=hud_and_rui
extern "C" DECOMP_NOINLINE SQArrayHandle* HudElement_GetMaxSize(HudElement* self, SQArrayHandle* out)
{
    int w, h;
    self->m_pPanel->GetMaxSizeV(w, h);
    out->flags = 0;
    out->pObj = nullptr;
    SQ_CreateArray_hg(self->m_pCtx->m_pScriptMgr, out, true);
    SQ_PushIntPair_hg(self->m_pCtx->m_pScriptMgr, out, w, h);
    return out;
}
