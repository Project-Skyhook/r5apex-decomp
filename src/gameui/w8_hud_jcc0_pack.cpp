#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// HUD element straight-line position, size, and Squirrel array getters
// ---------------------------------------------------------------------------

namespace W8HudJ0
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

struct ISchemeManager
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0;
    virtual void vf018() = 0; virtual void vf020() = 0; virtual void vf028() = 0;
    virtual void vf030() = 0; virtual void vf038() = 0; virtual void vf040() = 0;
    virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0;
    virtual void vf078() = 0;
    virtual int GetProportionalScaledValue(u32 scheme, int val) = 0; // +0x80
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

struct HudElem
{
    u8         pad_00[0x28];
    PanelBase* m_pPanel; // +0x28
    u8         pad_30[0x08];
    HudCtx*    m_pCtx;   // +0x38
};

struct HudProgressBar : PanelBase
{
    u8  pad_008[0x294];
    int m_nScaledY; // +0x29c
    u32 pad_2a0;
    int m_nScaledX; // +0x2a4
    u8  pad_2a8[0x30];
    int m_nRawY;    // +0x2d8
    int m_nRawX;    // +0x2dc
};

struct HudState30
{
    u32 m_u00;   // +0x00
    u64 m_u04;   // +0x04
    u32 m_u0c;   // +0x0c
    u8  m_buf[0x50]; // +0x10
};

} // namespace W8HudJ0

using namespace W8HudJ0;

extern "C"
{
    extern IVGuiPanel* g_pVGuiPanel_w8hj;
    extern ISchemeManager* g_pSchemeMgr_w8hj;
    extern u8 g_HudBufA_w8hj[0x50];
    extern HudState30 g_HudStateB_w8hj;
    extern HudState30 g_HudStateC_w8hj;
    extern HudState30 g_HudStateD_w8hj;
    extern u8 g_HudObj_w8hj[];
    extern u32 g_HudSentinel_w8hj;

    AnimSystem* w8hj_get_anim_sys();
    void w8hj_anim_dispatch(AnimSystem* sys, PanelBase* panel, u16 sym, u16 flags);
    void w8hj_sq_create_array(void* mgr, SQArrayHandle* out, bool flag);
    void w8hj_sq_push_int_pair(void* mgr, SQArrayHandle* arr, int a, int b);
    void w8hj_memset(void* dst, int val, size_t n);
    void w8hj_init_obj(void* obj);
}

inline void PanelBase::GetPosV(int& x, int& y)
{
    IVGuiPanel* pV = g_pVGuiPanel_w8hj;
    pV->GetPos(GetVPanel(), x, y);
}

inline void PanelBase::SetPosV(int x, int y)
{
    IVGuiPanel* pV = g_pVGuiPanel_w8hj;
    pV->SetPos(GetVPanel(), x, y);
}

inline void PanelBase::GetSizeV(int& w, int& h)
{
    IVGuiPanel* pV = g_pVGuiPanel_w8hj;
    pV->GetSize(GetVPanel(), w, h);
}

inline void PanelBase::GetMinSizeV(int& w, int& h)
{
    IVGuiPanel* pV = g_pVGuiPanel_w8hj;
    pV->GetMinSize(GetVPanel(), w, h);
}

inline void PanelBase::GetMaxSizeV(int& w, int& h)
{
    IVGuiPanel* pV = g_pVGuiPanel_w8hj;
    pV->GetMaxSize(GetVPanel(), w, h);
}

// @decomp va=0x1409818d0 symbol=W8_Hud_SetX status=matched name=sub_1409818d0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void W8_Hud_SetX(HudElem* self, int newX)
{
    int x, y;
    self->m_pPanel->GetPosV(x, y);
    self->m_pPanel->SetPosV(newX, y);
    PanelBase* p = self->m_pPanel;
    AnimSystem* sys = w8hj_get_anim_sys();
    w8hj_anim_dispatch(sys, p, sys->symXPos, 0xffff);
}

// @decomp va=0x1409819b0 symbol=W8_Hud_SetY status=matched name=sub_1409819b0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void W8_Hud_SetY(HudElem* self, int newY)
{
    int x, y;
    self->m_pPanel->GetPosV(x, y);
    self->m_pPanel->SetPosV(x, newY);
    PanelBase* p = self->m_pPanel;
    AnimSystem* sys = w8hj_get_anim_sys();
    w8hj_anim_dispatch(sys, p, sys->symYPos, 0xffff);
}

// @decomp va=0x140981a90 symbol=W8_Hud_OffsetX status=matched name=sub_140981a90 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void W8_Hud_OffsetX(HudElem* self, int dx)
{
    int x, y;
    self->m_pPanel->GetPosV(x, y);
    self->m_pPanel->SetPosV(x + dx, y);
    PanelBase* p = self->m_pPanel;
    AnimSystem* sys = w8hj_get_anim_sys();
    w8hj_anim_dispatch(sys, p, sys->symXPos, 0xffff);
}

// @decomp va=0x14097f120 symbol=W8_Hud_GetSize status=matched name=sub_14097f120 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE SQArrayHandle* W8_Hud_GetSize(HudElem* self, SQArrayHandle* out)
{
    int w, h;
    self->m_pPanel->GetSizeV(w, h);
    out->flags = 0;
    out->pObj = nullptr;
    w8hj_sq_create_array(self->m_pCtx->m_pScriptMgr, out, true);
    w8hj_sq_push_int_pair(self->m_pCtx->m_pScriptMgr, out, w, h);
    return out;
}

// @decomp va=0x14097f380 symbol=W8_Hud_GetPos status=matched name=sub_14097f380 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE SQArrayHandle* W8_Hud_GetPos(HudElem* self, SQArrayHandle* out)
{
    int x, y;
    self->m_pPanel->GetPosV(x, y);
    out->flags = 0;
    out->pObj = nullptr;
    w8hj_sq_create_array(self->m_pCtx->m_pScriptMgr, out, true);
    w8hj_sq_push_int_pair(self->m_pCtx->m_pScriptMgr, out, x, y);
    return out;
}

// @decomp va=0x14097f600 symbol=W8_Hud_GetMinSize status=matched name=sub_14097f600 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE SQArrayHandle* W8_Hud_GetMinSize(HudElem* self, SQArrayHandle* out)
{
    int w, h;
    self->m_pPanel->GetMinSizeV(w, h);
    out->flags = 0;
    out->pObj = nullptr;
    w8hj_sq_create_array(self->m_pCtx->m_pScriptMgr, out, true);
    w8hj_sq_push_int_pair(self->m_pCtx->m_pScriptMgr, out, w, h);
    return out;
}

// @decomp va=0x14097f6e0 symbol=W8_Hud_GetMaxSize status=matched name=sub_14097f6e0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE SQArrayHandle* W8_Hud_GetMaxSize(HudElem* self, SQArrayHandle* out)
{
    int w, h;
    self->m_pPanel->GetMaxSizeV(w, h);
    out->flags = 0;
    out->pObj = nullptr;
    w8hj_sq_create_array(self->m_pCtx->m_pScriptMgr, out, true);
    w8hj_sq_push_int_pair(self->m_pCtx->m_pScriptMgr, out, w, h);
    return out;
}

