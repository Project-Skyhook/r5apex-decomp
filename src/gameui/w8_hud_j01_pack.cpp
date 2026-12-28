// @decomp-flags /fp:precise
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// HUD element animation helpers, progress bar setters, and audio event queues
// ---------------------------------------------------------------------------

namespace W8HudJ01
{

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
    virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual const char* GetName() = 0;                       // +0x0c0
    virtual void vf0c8() = 0;
    virtual u32 GetScheme() = 0;                             // +0x0d0
    virtual void vf0d8() = 0; virtual void vf0e0() = 0; virtual void vf0e8() = 0;
    virtual void vf0f0() = 0; virtual void vf0f8() = 0; virtual void vf100() = 0;
    virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0;
    virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0;
    virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0;
    virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0;
    virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0;
    virtual void vf1b0() = 0; virtual void vf1b8() = 0; virtual void vf1c0() = 0;
    virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0;
    virtual void vf1f8() = 0; virtual void vf200() = 0; virtual void vf208() = 0;
    virtual void vf210() = 0; virtual void vf218() = 0; virtual void vf220() = 0;
    virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0;
    virtual void vf258() = 0; virtual void vf260() = 0; virtual void vf268() = 0;
    virtual void vf270() = 0; virtual void vf278() = 0; virtual void vf280() = 0;
    virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0;
    virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0;
    virtual void vf2b8() = 0; virtual void vf2c0() = 0; virtual void vf2c8() = 0;
    virtual void vf2d0() = 0; virtual void vf2d8() = 0; virtual void vf2e0() = 0;
    virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0;
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0;
    virtual void vf318() = 0; virtual void vf320() = 0; virtual void vf328() = 0;
    virtual void vf330() = 0; virtual void vf338() = 0; virtual void vf340() = 0;
    virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0;
    virtual void vf360() = 0; virtual void vf368() = 0; virtual void vf370() = 0;
    virtual void vf378() = 0; virtual void vf380() = 0; virtual void vf388() = 0;
    virtual void vf390() = 0; virtual void vf398() = 0; virtual void vf3a0() = 0;
    virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0;
    virtual void vf3c0() = 0; virtual void vf3c8() = 0; virtual void vf3d0() = 0;
    virtual void vf3d8() = 0; virtual void vf3e0() = 0; virtual void vf3e8() = 0;
    virtual void vf3f0() = 0; virtual void vf3f8() = 0; virtual void vf400() = 0;
    virtual void vf408() = 0; virtual void vf410() = 0; virtual void vf418() = 0;
    virtual void vf420() = 0; virtual void vf428() = 0; virtual void vf430() = 0;
    virtual void vf438() = 0; virtual void vf440() = 0; virtual void vf448() = 0;
    virtual void vf450() = 0; virtual void vf458() = 0; virtual void vf460() = 0;
    virtual void vf468() = 0; virtual void vf470() = 0; virtual void vf478() = 0;
    virtual void vf480() = 0; virtual void vf488() = 0; virtual void vf490() = 0;
    virtual void vf498() = 0; virtual void vf4a0() = 0; virtual void vf4a8() = 0;
    virtual void vf4b0() = 0; virtual void vf4b8() = 0; virtual void vf4c0() = 0;
    virtual void vf4c8() = 0; virtual void vf4d0() = 0; virtual void vf4d8() = 0;
    virtual void vf4e0() = 0; virtual void vf4e8() = 0; virtual void vf4f0() = 0;
    virtual void vf4f8() = 0; virtual void vf500() = 0; virtual void vf508() = 0;
    virtual void vf510() = 0; virtual void vf518() = 0; virtual void vf520() = 0;
    virtual void vf528() = 0; virtual void vf530() = 0; virtual void vf538() = 0;
    virtual void vf540() = 0; virtual void vf548() = 0; virtual void vf550() = 0;
    virtual void vf558() = 0; virtual void vf560() = 0; virtual void vf568() = 0;
    virtual void vf570() = 0; virtual void vf578() = 0; virtual void vf580() = 0;
    virtual void vf588() = 0; virtual void vf590() = 0; virtual void vf598() = 0;
    virtual void vf5a0() = 0; virtual void vf5a8() = 0; virtual void vf5b0() = 0;
    virtual void vf5b8() = 0; virtual void vf5c0() = 0; virtual void vf5c8() = 0;
    virtual void vf5d0() = 0; virtual void vf5d8() = 0; virtual void vf5e0() = 0;
    virtual void vf5e8() = 0; virtual void vf5f0() = 0; virtual void vf5f8() = 0;
    virtual void vf600() = 0;
    virtual bool IsLabel() = 0;                              // +0x608
    virtual void vf610() = 0; virtual void vf618() = 0; virtual void vf620() = 0;
    virtual void vf628() = 0;
    virtual bool IsProgressBar() = 0;                        // +0x630

    u8  pad_008[0x13c];
    int m_nBaseWide; // +0x144
    int m_nBaseTall; // +0x148
    u8  pad_14c[0x140];
    int m_nScaledLeft;   // +0x28c
    u32 pad_290;
    int m_nScaledRight;  // +0x294
    u8  pad_298[0x038];
    int m_nRawLeft;      // +0x2d0
    int m_nRawRight;     // +0x2d4

    inline void GetPosV(int& x, int& y);
    inline void SetSizeV(int w, int h);
};

struct HudElem
{
    u8         pad_00[0x28];
    PanelBase* m_pPanel; // +0x28
};

struct HudCtx
{
    u8    pad_00[0xfa20];
    void* m_pScriptMgr; // +0xfa20
};

struct SQArrayHandle
{
    void* pObj;
    u32   pad0;
    u32   flags;
};

struct AnimSystem
{
    u8  pad_00[0x2e4];
    u16 symColor; // +0x2e4
    u8  pad_2e6[0x06];
    u16 symWide;  // +0x2ec
    u16 symTall;  // +0x2ee
};

struct Vec3 { float x, y, z; };

struct Color32 { u8 r, g, b, a; };

struct AudioEventState
{
    u8    pad_00[0x44];
    int   m_nEventType; // +0x44
    int   m_nSoundId;   // +0x48
    u8    pad_4c[0x18];
    Vec3  m_vPos;       // +0x64
    Vec3  m_vDir;       // +0x70
    float m_flScale;    // +0x7c
};

} // namespace W8HudJ01

using namespace W8HudJ01;

extern "C"
{
    extern IVGuiPanel* g_pVGuiPanel_w8h1;
    extern ISchemeManager* g_pSchemeMgr_w8h1;
    extern AudioEventState g_AudioEvent_w8h1;

    void w8h1_anim_pos(HudElem* self, int x, int y, float duration, u32 interp);
    void w8h1_clip_screen(int* x, int* y, int minX, int minY, int maxX, int maxY);
    void w8h1_sq_create_array(void* mgr, SQArrayHandle* out, bool flag);
    void w8h1_sq_push_int_pair(void* mgr, SQArrayHandle* arr, int a, int b);
    AnimSystem* w8h1_get_anim_sys();
    void w8h1_anim_cancel(AnimSystem* sys, PanelBase* panel, u16 sym, u16 flags);
    void w8h1_anim_start_float(AnimSystem* sys, PanelBase* panel, const char* prop, float target, float delay, float duration, u32 interp, float accel);
    void w8h1_anim_start_color(AnimSystem* sys, PanelBase* panel, const char* prop, Color32 target, float delay, float duration, u32 interp, float accel);
    void w8h1_warn(const char* fmt, ...);
    void w8h1_queue_audio_event(const char* name);
    int w8h1_lookup_sound(int entIdx);
    u64 w8h1_emit_audio(int count);
}

inline void PanelBase::GetPosV(int& x, int& y)
{
    IVGuiPanel* pV = g_pVGuiPanel_w8h1;
    pV->GetPos(GetVPanel(), x, y);
}

inline void PanelBase::SetSizeV(int w, int h)
{
    IVGuiPanel* pV = g_pVGuiPanel_w8h1;
    pV->SetSize(GetVPanel(), w, h);
}

// @decomp va=0x1409855d0 symbol=W8_Hud_AnimOffsetXY status=matched name=sub_1409855d0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void W8_Hud_AnimOffsetXY(HudElem* self, int dx, int dy, float duration, u32 interp)
{
    int x, y;
    self->m_pPanel->GetPosV(x, y);
    w8h1_anim_pos(self, x + dx, y + dy, duration, interp);
}

// @decomp va=0x140985700 symbol=W8_Hud_AnimSetXKeepY status=matched name=sub_140985700 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void W8_Hud_AnimSetXKeepY(HudElem* self, int newX, float duration, u32 interp)
{
    int x, y;
    self->m_pPanel->GetPosV(x, y);
    w8h1_anim_pos(self, newX, y, duration, interp);
}

// @decomp va=0x140985820 symbol=W8_Hud_AnimSetYKeepX status=matched name=sub_140985820 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void W8_Hud_AnimSetYKeepX(HudElem* self, int newY, float duration, u32 interp)
{
    int x, y;
    self->m_pPanel->GetPosV(x, y);
    w8h1_anim_pos(self, x, newY, duration, interp);
}

// @decomp va=0x140985940 symbol=W8_Hud_AnimOffsetXKeepY status=matched name=sub_140985940 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void W8_Hud_AnimOffsetXKeepY(HudElem* self, int dx, float duration, u32 interp)
{
    int x, y;
    self->m_pPanel->GetPosV(x, y);
    w8h1_anim_pos(self, x + dx, y, duration, interp);
}

// @decomp va=0x140985a60 symbol=W8_Hud_AnimOffsetYKeepX status=matched name=sub_140985a60 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void W8_Hud_AnimOffsetYKeepX(HudElem* self, int dy, float duration, u32 interp)
{
    int x, y;
    self->m_pPanel->GetPosV(x, y);
    w8h1_anim_pos(self, x, y + dy, duration, interp);
}

// @decomp va=0x1409867d0 symbol=W8_Hud_AnimProperty status=matched name=sub_1409867d0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void W8_Hud_AnimProperty(HudElem* self, const char* prop, float target, float duration, float delay, u32 interp, float accel)
{
    if (interp <= 6)
    {
        w8h1_anim_start_float(w8h1_get_anim_sys(), self->m_pPanel, prop, target, duration, delay, interp, accel);
    }
    else
    {
        w8h1_warn("Invalid animation interpolator (%d).", interp);
    }
}

// @decomp va=0x140985cb0 symbol=W8_Hud_AnimScaleXY status=matched name=sub_140985cb0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void W8_Hud_AnimScaleXY(HudElem* self, float sx, float sy, float duration, u32 interp)
{
    if (interp <= 6)
    {
        PanelBase* p1 = self->m_pPanel;
        AnimSystem* s1 = w8h1_get_anim_sys();
        w8h1_anim_cancel(s1, p1, s1->symWide, 0xffff);
        PanelBase* p2 = self->m_pPanel;
        AnimSystem* s2 = w8h1_get_anim_sys();
        w8h1_anim_cancel(s2, p2, s2->symTall, 0xffff);
        PanelBase* p3 = self->m_pPanel;
        float tw = static_cast<float>(p3->m_nBaseWide) * sx;
        w8h1_anim_start_float(w8h1_get_anim_sys(), p3, "wide", tw, 0.0f, duration, interp, 1.0f);
        PanelBase* p4 = self->m_pPanel;
        float th = static_cast<float>(p4->m_nBaseTall) * sy;
        w8h1_anim_start_float(w8h1_get_anim_sys(), p4, "tall", th, 0.0f, duration, interp, 1.0f);
    }
    else
    {
        w8h1_warn("Invalid animation interpolator (%d).", interp);
    }
}
