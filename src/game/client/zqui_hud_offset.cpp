#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// HUD element position, size, and Squirrel array getters
// ---------------------------------------------------------------------------

namespace HudOffsetApi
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

} // namespace HudOffsetApi

using namespace HudOffsetApi;

extern "C"
{
    extern IVGuiPanel* g_PanelManager_14D40B358;

    AnimSystem* GetHudAnimSystem_1404847A0();
    void CancelHudAnim_140487C80(AnimSystem* sys, PanelBase* panel, u16 sym, u16 flags);
    void SQ_CreateArray_hg(void* mgr, SQArrayHandle* out, bool flag);
    void SQ_PushIntPair_hg(void* mgr, SQArrayHandle* arr, int a, int b);
}

inline void PanelBase::GetPosV(int& x, int& y)
{
    IVGuiPanel* pV = g_PanelManager_14D40B358;
    pV->GetPos(GetVPanel(), x, y);
}

inline void PanelBase::SetPosV(int x, int y)
{
    IVGuiPanel* pV = g_PanelManager_14D40B358;
    pV->SetPos(GetVPanel(), x, y);
}

// @decomp va=0x140981c40 symbol=HudElement_OffsetY status=cleaned name=HudElement_OffsetY subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_OffsetY(HudElement* self, int newY)
{
    int x, y;
    self->m_pPanel->GetPosV(x, y);
    self->m_pPanel->SetPosV(x, y + newY);
    PanelBase* p = self->m_pPanel;
    AnimSystem* sys = GetHudAnimSystem_1404847A0();
    CancelHudAnim_140487C80(sys, p, sys->symYPos, 0xffff);
}
