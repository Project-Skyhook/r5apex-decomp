// @decomp-ltcg
// HUD and BaseModUI helpers: progress bar setters, element color/visibility
// synchronization, hierarchy attachment, script vector removal, loading
// progress completion, and video options selection handler.

#include "tier0/platform.h"

namespace AgS4dHudCore
{

struct HudPanel
{
    void** vtable;
    const char* GetName()
    {
        typedef const char* (*Fn)(HudPanel*);
        return (*(Fn*)((u8*)vtable + 0xC0))(this);
    }
    void Invalidate()
    {
        typedef void (*Fn)(HudPanel*);
        (*(Fn*)((u8*)vtable + 0x28))(this);
    }
    void SetColor218(u32 c)
    {
        typedef void (*Fn)(HudPanel*, u32);
        (*(Fn*)((u8*)vtable + 0x218))(this, c);
    }
    void SetFlag470(bool b)
    {
        typedef void (*Fn)(HudPanel*, bool);
        (*(Fn*)((u8*)vtable + 0x470))(this, b);
    }
    bool IsImagePanel()
    {
        typedef bool (*Fn)(HudPanel*);
        return (*(Fn*)((u8*)vtable + 0x628))(this);
    }
    bool IsProgressBar()
    {
        typedef bool (*Fn)(HudPanel*);
        return (*(Fn*)((u8*)vtable + 0x630))(this);
    }
    void SetBarRange(s32 a, s32 b)
    {
        typedef void (*Fn)(HudPanel*, s32, s32);
        (*(Fn*)((u8*)vtable + 0x778))(this, a, b);
    }
    void SetImageColor(u32 c)
    {
        typedef void (*Fn)(HudPanel*, u32);
        (*(Fn*)((u8*)vtable + 0x798))(this, c);
    }
    void OnFinish838()
    {
        typedef void (*Fn)(HudPanel*);
        (*(Fn*)((u8*)vtable + 0x838))(this);
    }
    u8  pad_008[0x2D8];
    f32 m_flProgress; // +0x2E0
    u32 m_nZeroA;     // +0x2E4
    u32 m_nZeroB;     // +0x2E8
    u32 m_nZeroC;     // +0x2EC
};

struct IVGuiPanelMgr
{
    void** vtable;
    void Func250(bool b)
    {
        typedef void (*Fn)(IVGuiPanelMgr*, bool);
        (*(Fn*)((u8*)vtable + 0x250))(this, b);
    }
};

struct HudElemWrapper
{
    u8        pad_00[0x28];
    HudPanel* m_pPanel; // +0x28
};

struct HudNode
{
    u8       pad_00[0x28];
    void*    m_pPanel;    // +0x28
    u8       pad_30[0x10];
    HudNode* m_pOwner;    // +0x40
    u8       pad_48[0x18];
    char     m_szName[1]; // +0x60
};

struct HudPanelHolder
{
    void* m_pPanel; // +0x00
};

struct GlobalHolder
{
    u8   pad_00[0x50];
    char m_DefaultPanel[1]; // +0x50
};

struct PanelMgr
{
    u8  pad_00[0x2E4];
    u16 m_nSlot; // +0x2E4
};

struct ColorRGBA
{
    u8 r, g, b, a;
};

struct ScriptVal20
{
    u32 m_a;
    u32 m_b;
    u32 m_c;
    u32 m_d;
    u32 m_e;
}; // size 0x14

struct ScriptVec
{
    ScriptVal20* m_pData; // +0x00
    u8           pad_08[0x10];
    s32          m_nCount; // +0x18
};

struct VideoMode
{
    s32 w;
    s32 h;
};

struct MatSys
{
    void** vtable;
    VideoMode* GetCurrentMode()
    {
        typedef VideoMode* (*Fn)(MatSys*);
        return (*(Fn*)((u8*)vtable + 0x180))(this);
    }
};

struct VideoOptsPanel
{
    void** vtable;
    void OnApply848()
    {
        typedef void (*Fn)(VideoOptsPanel*);
        (*(Fn*)((u8*)vtable + 0x848))(this);
    }
    u8    pad_008[0x3E8];
    void* m_pResCombo;     // +0x3F0
    void* m_pAspectCombo;  // +0x3F8
    void* m_pModeCombo;    // +0x400
};

struct HybridButton
{
    void** vtable;
    u8    pad_08[0x458];
    u32   m_nFlags; // +0x460 bit 5
    u8    pad_464[0x244];
    void* m_pSubA;  // +0x6A8
    void* m_pSubB;  // +0x6B0
    void* m_pSubC;  // +0x6B8
};

extern "C"
{
    extern u8             g_bLoadFlag_14d4d975e;
    extern u8*            g_pLoadObj_14d4dcfc0;
    extern HudPanel*      g_pLoadPanel_14d4dcfe8;
    extern IVGuiPanelMgr* g_pSurface_14d40b3b0;
    extern GlobalHolder*  g_pGlobalHolder_1693c2a98;
    extern MatSys*        g_pMatSys_14d40b378;

    extern void      HudScriptError_1408ddb70(const char* fmt, ...);
    extern void*     FindChildByName_1404c4d30(void* parent, const char* name, s32 flags);
    extern void      AttachNode_14097da90(HudNode* node, void* panel);
    extern void      LoadProg_14094afe0(HudPanel* self);
    extern PanelMgr* GetPanelMgr_1404847a0();
    extern void      PanelInvalidate_140487c80(PanelMgr* mgr, HudPanel* p, u16 slot, u16 maxSlot);
    extern void      ScriptReleaseVal_1408ad630(void* p);
    extern int       sscanf_1401dbd60(const char* s, const char* fmt, ...);
    extern void      Video_UpdateMode_1409ad2f0(VideoOptsPanel* self);
}

// @decomp va=0x14097fd60 symbol=sub_14097fd60 status=cleaned name=sub_14097fd60 subsys=hud_and_rui
void sub_14097fd60(HudElemWrapper* self, s32 a, s32 b)
{
    if (!self->m_pPanel->IsProgressBar())
    {
        HudScriptError_1408ddb70("Hud element is not a progress bar. (%s)", self->m_pPanel->GetName());
        return;
    }
    self->m_pPanel->SetBarRange(a, b);
}

// @decomp va=0x14098db30 symbol=sub_14098db30 status=cleaned name=sub_14098db30 subsys=hud_and_rui
void sub_14098db30(HudPanelHolder* holder, HudNode* node)
{
    if (node->m_pPanel)
        return;
    void* parent;
    if (node->m_pOwner)
    {
        sub_14098db30(holder, node->m_pOwner);
        parent = node->m_pOwner->m_pPanel;
        if (!parent)
            return;
    }
    else
    {
        parent = holder->m_pPanel;
        if (!parent)
        {
            GlobalHolder* g = g_pGlobalHolder_1693c2a98;
            parent = g ? g->m_DefaultPanel : nullptr;
        }
    }
    void* child = FindChildByName_1404c4d30(parent, node->m_szName, 0);
    if (child)
        AttachNode_14097da90(node, child);
}

// @decomp va=0x14097f9b0 symbol=sub_14097f9b0 status=cleaned name=sub_14097f9b0 subsys=hud_and_rui
void sub_14097f9b0(HudElemWrapper* self, f32 val)
{
    if (!self->m_pPanel->IsProgressBar())
    {
        HudScriptError_1408ddb70("Hud element is not a progress bar. (%s)", self->m_pPanel->GetName());
        return;
    }
    HudPanel* p = self->m_pPanel;
    p->m_flProgress = val;
    p->m_nZeroA = 0;
    p->m_nZeroB = 0;
    p->m_nZeroC = 0;
    p->Invalidate();
}

// @decomp va=0x14094af70 symbol=BaseModUI_LoadingProgress_vfunc_268 status=cleaned name=BaseModUI::LoadingProgress::vfunc_268 subsys=hud_and_rui
void BaseModUI_LoadingProgress_vfunc_268(HudPanel* self)
{
    g_pLoadObj_14d4dcfc0[0x406] = 0;
    if (g_bLoadFlag_14d4d975e)
    {
        g_bLoadFlag_14d4d975e = 0;
        self->SetFlag470(true);
        g_pSurface_14d40b3b0->Func250(true);
        g_pLoadPanel_14d4dcfe8->SetFlag470(true);
    }
    LoadProg_14094afe0(self);
    self->OnFinish838();
}

// @decomp va=0x140982390 symbol=sub_140982390 status=cleaned name=sub_140982390 subsys=hud_and_rui
void sub_140982390(HudElemWrapper* self, u8 r, u8 g, u8 b, u8 a)
{
    ColorRGBA c;
    c.r = r;
    c.g = g;
    c.b = b;
    c.a = a;
    u32 packed = *(u32*)&c;
    if (self->m_pPanel->IsImagePanel())
        self->m_pPanel->SetImageColor(packed);
    else
        self->m_pPanel->SetColor218(packed);
    HudPanel* p = self->m_pPanel;
    PanelMgr* mgr = GetPanelMgr_1404847a0();
    PanelInvalidate_140487c80(mgr, p, mgr->m_nSlot, 0xFFFF);
}

// @decomp va=0x1409b0db0 symbol=sub_1409b0db0 status=cleaned name=sub_1409b0db0 subsys=hud_and_rui
void sub_1409b0db0(ScriptVec* vec, s32 idx)
{
    ScriptReleaseVal_1408ad630((u8*)(vec->m_pData + idx) + 8);
    s32 count = vec->m_nCount;
    if (count > 0)
    {
        if (idx != count - 1)
        {
            vec->m_pData[idx] = vec->m_pData[count - 1];
            count = vec->m_nCount;
        }
        vec->m_nCount = count - 1;
    }
}

// @decomp va=0x1409af5b0 symbol=VideoOptionsPanel_vfunc_266 status=cleaned name=VideoOptionsPanel::vfunc_266 subsys=hud_and_rui
void VideoOptionsPanel_vfunc_266(VideoOptsPanel* self, void* combo, const char* text)
{
    if (combo == self->m_pResCombo)
    {
        VideoMode* mode = g_pMatSys_14d40b378->GetCurrentMode();
        s32 w = 0, h = 0;
        sscanf_1401dbd60(text, "%i x %i", &w, &h);
        if (mode->w != w || mode->h != h)
            self->OnApply848();
    }
    else if (combo == self->m_pModeCombo)
    {
        Video_UpdateMode_1409ad2f0(self);
    }
    else if (combo == self->m_pAspectCombo)
    {
        self->OnApply848();
    }
}

// @decomp va=0x140948760 symbol=sub_140948760 status=cleaned name=sub_140948760 subsys=hud_and_rui
void sub_140948760(HybridButton* self)
{
    typedef bool (*FnBool)(void*);
    typedef void (*FnSetBool)(void*, bool);
    typedef void (*FnState)(void*, s32, bool);

    if (self->m_pSubA)
    {
        ((FnSetBool)(*(void***)self->m_pSubA)[0x1F0 / 8])(self->m_pSubA, ((FnBool)self->vtable[0x1F8 / 8])(self));
        ((FnSetBool)(*(void***)self->m_pSubA)[0xA08 / 8])(self->m_pSubA, ((self->m_nFlags >> 5) & 1) != 0);
    }
    if (self->m_pSubB)
    {
        ((FnSetBool)(*(void***)self->m_pSubB)[0x1F0 / 8])(self->m_pSubB, ((FnBool)self->vtable[0x1F8 / 8])(self));
        ((FnSetBool)(*(void***)self->m_pSubB)[0xA08 / 8])(self->m_pSubB, ((self->m_nFlags >> 5) & 1) != 0);
    }
    if (self->m_pSubC)
    {
        ((FnSetBool)(*(void***)self->m_pSubC)[0x1F0 / 8])(self->m_pSubC, ((FnBool)self->vtable[0x1F8 / 8])(self));
        if (((FnBool)(*(void***)self->m_pSubC)[0x610 / 8])(self->m_pSubC))
            ((FnState)(*(void***)self->m_pSubC)[0x9A8 / 8])(self->m_pSubC, 5, ((self->m_nFlags >> 5) & 1) != 0);
    }
}

} // namespace AgS4dHudCore
