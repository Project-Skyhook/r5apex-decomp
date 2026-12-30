// Consolidated Source Engine decompilation unit.
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "tier0/platform.h"
#include "tier1/utl_tree_clear.h"
#include "vgui/panel_lookup.h"
#include "tier1/stricmp.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <stdarg.h>

// --- Merged from vgui_ops.cpp ---
namespace ag_u0 {
// VGUI control methods: BuildModeNavCombo, CaptionGripPanel, Frame,
// FrameSystemButton, ListViewPanel, RadioButton, RotatingProgressBar,
// ScalableImagePanel, ScrollBar, SectionedListPanel, and Slider.


// ---------------------------------------------------------------------------
// ScalableImagePanel, FrameSystemButton drop handling, and BuildModeNavCombo
// ---------------------------------------------------------------------------

namespace AgS4VguiControls
{

struct KeyValues
{
    u32   m_iKeyName;
    u8    pad_04[0x14];
    union
    {
        s32   m_iValue;
        void* m_pValue;
        char* m_sValue;
    }; // +0x18
    u8    pad_20[0x08];
    u8    m_iDataType; // +0x28
    u8    pad_29[0x27];
}; // size 0x50

struct ISurface
{
    void** vtable;
    s32 GetFontTall(u32 font)
    {
        typedef s32 (*Fn)(ISurface*, u32);
        return (*(Fn*)((u8*)vtable + 0x2C0))(this, font);
    }
};

struct PanelBase
{
    void** vtable;
    void* GetVPanel()
    {
        typedef void* (*Fn)(PanelBase*);
        return (*(Fn*)((u8*)vtable + 0x00))(this);
    }
    void OnThink()
    {
        typedef void (*Fn)(PanelBase*);
        (*(Fn*)((u8*)vtable + 0x28))(this);
    }
    bool IsVisibleSB()
    {
        typedef bool (*Fn)(PanelBase*);
        return (*(Fn*)((u8*)vtable + 0x138))(this);
    }
    bool IsEnabled()
    {
        typedef bool (*Fn)(PanelBase*);
        return (*(Fn*)((u8*)vtable + 0x1F8))(this);
    }
    void SetPaintBackgroundType(s32 type)
    {
        typedef void (*Fn)(PanelBase*, s32);
        (*(Fn*)((u8*)vtable + 0x220))(this, type);
    }
    bool IsVisible()
    {
        typedef bool (*Fn)(PanelBase*);
        return (*(Fn*)((u8*)vtable + 0x230))(this);
    }
    void InvalidateLayout(bool bNow, bool bReloadScheme)
    {
        typedef void (*Fn)(PanelBase*, bool, bool);
        (*(Fn*)((u8*)vtable + 0x240))(this, bNow, bReloadScheme);
    }
    void GetSize(s32& w, s32& h)
    {
        typedef void (*Fn)(PanelBase*, s32&, s32&);
        (*(Fn*)((u8*)vtable + 0x288))(this, w, h);
    }
    void GetTextInset(s32* x, s32* y)
    {
        typedef void (*Fn)(PanelBase*, s32*, s32*);
        (*(Fn*)((u8*)vtable + 0x788))(this, x, y);
    }
    u32 GetFont()
    {
        typedef u32 (*Fn)(PanelBase*);
        return (*(Fn*)((u8*)vtable + 0x7F8))(this);
    }
    void SetWide(s32 w)
    {
        typedef void (*Fn)(PanelBase*, s32);
        (*(Fn*)((u8*)vtable + 0x8C8))(this, w);
    }
    bool IsKeyFocus()
    {
        typedef bool (*Fn)(PanelBase*);
        return (*(Fn*)((u8*)vtable + 0x8F0))(this);
    }
};

struct ScalableImagePanel : PanelBase
{
    u8    pad_008[0x274];
    s32   m_iSrcCornerHeight;  // +0x27C
    s32   m_iSrcCornerWidth;   // +0x280
    s32   m_iDrawCornerHeight; // +0x284
    s32   m_iDrawCornerWidth;  // +0x288
    u8    pad_28C[0x0C];
    char* m_pszImageName;      // +0x298
    char* m_pszDrawColorName;  // +0x2A0
};

struct FrameSystemButton : PanelBase
{
    u8         pad_008[0x468];
    PanelBase* m_pMenu; // +0x470

    void SetButtonState(s32 idx, bool bOn)
    {
        typedef void (*Fn)(FrameSystemButton*, s32, bool);
        (*(Fn*)((u8*)vtable + 0x9A8))(this, idx, bOn);
    }
    void CloseMenu()
    {
        typedef void (*Fn)(FrameSystemButton*);
        (*(Fn*)((u8*)vtable + 0xA28))(this);
    }
};

struct CBuildModeNavCombo : PanelBase
{
    u8         pad_008[0x770];
    PanelBase* m_pButton; // +0x778
};

struct CButtonVirtual
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61();
    virtual void SetEnabled(bool bState); // +0x1F0 (slot 62)
    virtual bool IsEnabled();             // +0x1F8 (slot 63)
};

extern "C"
{
    extern ISurface* g_pVGuiSurface;

    void       Panel_GetSettings_Base(PanelBase* self, KeyValues* outResourceData);
    KeyValues* KeyValues_FindKey(KeyValues* self, const char* keyName, bool bCreate);
    void       KeyValues_SetStringValue(KeyValues* kv, const char* value);
    void       ComboBox_PerformLayout_Base(PanelBase* self);
    void       TextEntry_SetBounds(PanelBase* self, s32 x, s32 y, s32 w, s32 h);
    void       BuildModeNavCombo_PostLayout(PanelBase* self);
}

static __forceinline void KV_SetString(KeyValues* kv, const char* key, const char* value)
{
    KeyValues* dat = KeyValues_FindKey(kv, key, true);
    if (dat)
        KeyValues_SetStringValue(dat, value);
}

static __forceinline void KV_SetInt(KeyValues* kv, const char* key, s32 value)
{
    KeyValues* dat = KeyValues_FindKey(kv, key, true);
    if (dat)
    {
        dat->m_iValue = value;
        dat->m_iDataType = 2;
    }
}

static __forceinline void* KV_GetPtr(KeyValues* kv, const char* key)
{
    KeyValues* dat = KeyValues_FindKey(kv, key, false);
    if (dat && dat->m_iDataType == 4)
        return dat->m_pValue;
    return nullptr;
}

// @decomp va=0x1404e2ea0 symbol=ScalableImagePanel_GetSettings status=cleaned name=vgui::ScalableImagePanel::GetSettings subsys=vgui_and_input
extern "C" void ScalableImagePanel_GetSettings(ScalableImagePanel* self, KeyValues* outResourceData)
{
    Panel_GetSettings_Base(self, outResourceData);
    if (self->m_pszDrawColorName)
        KV_SetString(outResourceData, "drawcolor", self->m_pszDrawColorName);
    KV_SetInt(outResourceData, "src_corner_height", self->m_iSrcCornerHeight);
    KV_SetInt(outResourceData, "src_corner_width", self->m_iSrcCornerWidth);
    KV_SetInt(outResourceData, "draw_corner_height", self->m_iDrawCornerHeight);
    KV_SetInt(outResourceData, "draw_corner_width", self->m_iDrawCornerWidth);
    if (self->m_pszImageName)
        KV_SetString(outResourceData, "image", self->m_pszImageName);
}

// @decomp va=0x1404bb9e0 symbol=FrameSystemButton_OnPanelDropped status=cleaned name=vgui::FrameSystemButton::OnPanelDropped subsys=vgui_and_input
extern "C" void FrameSystemButton_OnPanelDropped(FrameSystemButton* self, KeyValues* params)
{
    void* newPanel = KV_GetPtr(params, "newPanel");
    if (self->m_pMenu && !self->m_pMenu->IsVisible() && newPanel != self->m_pMenu->GetVPanel())
        self->CloseMenu();

    self->SetWide(0);
    self->InvalidateLayout(false, false);
    self->OnThink();

    if (self->IsEnabled())
    {
        self->SetButtonState(1, true);
        self->SetButtonState(3, false);
        self->SetButtonState(2, false);
    }
    else
    {
        self->SetButtonState(1, false);
        self->SetButtonState(3, false);
        self->SetButtonState(2, true);
    }
}

// @decomp va=0x14049bd50 symbol=CBuildModeNavCombo_PerformLayout status=cleaned name=CBuildModeNavCombo::PerformLayout subsys=vgui_and_input
extern "C" void CBuildModeNavCombo_PerformLayout(CBuildModeNavCombo* self)
{
    s32 btnTall = 1;
    s32 w, h;
    self->GetSize(w, h);
    ComboBox_PerformLayout_Base(self);

    u32 font = self->m_pButton->GetFont();
    if (font != 0)
        btnTall = g_pVGuiSurface->GetFontTall(font);

    if (h < btnTall)
        btnTall = h;
    s32 y = (h - btnTall - 1) / 2;

    s32 insetX, insetY;
    self->m_pButton->GetTextInset(&insetX, &insetY);
    if (btnTall > insetX)
        insetX = btnTall;

    TextEntry_SetBounds(self->m_pButton, w - insetX, y, insetX, btnTall);
    if (self->IsKeyFocus())
        self->SetPaintBackgroundType(3);
    else
        self->SetPaintBackgroundType(2);

    reinterpret_cast<CButtonVirtual*>(self->m_pButton)->SetEnabled(
        reinterpret_cast<CButtonVirtual*>(self)->IsEnabled());
    BuildModeNavCombo_PostLayout(self);
}

} // namespace AgS4VguiControls

// ---------------------------------------------------------------------------
// SectionedListPanel item bounds
// ---------------------------------------------------------------------------

namespace AgS4VguiBatch2
{

struct PanelBase
{
    void** vtable;
    bool IsVisible()
    {
        typedef bool (*Fn)(PanelBase*);
        return (*(Fn*)((u8*)vtable + 0x138))(this);
    }
    s32 GetColumnCount(s32 headerIdx)
    {
        typedef s32 (*Fn)(PanelBase*, s32);
        return (*(Fn*)((u8*)vtable + 0x810))(this, headerIdx);
    }
    s32 GetColumnWidth(s32 headerIdx, s32 colIdx)
    {
        typedef s32 (*Fn)(PanelBase*, s32, s32);
        return (*(Fn*)((u8*)vtable + 0x830))(this, headerIdx, colIdx);
    }
};

struct SectionedItemPanel : PanelBase
{
    u8         pad_008[0x318];
    PanelBase* m_pHeader;    // +0x320
    u8         pad_328[0x04];
    s32        m_nSectionID; // +0x32C
};

struct SectionedItemSlot
{
    SectionedItemPanel* m_pPanel; // +0x00
    s32                 m_nNext;  // +0x08
    s32                 m_nPrev;  // +0x0C
}; // size 0x10

struct SectionedListPanel : PanelBase
{
    u8                 pad_008[0x2B0];
    SectionedItemSlot* m_pItems; // +0x2B8

    bool IsItemIDValid(s32 itemID)
    {
        typedef bool (*Fn)(SectionedListPanel*, s32);
        return (*(Fn*)((u8*)vtable + 0x880))(this, itemID);
    }
};

extern "C" void SectionedItem_GetBounds(SectionedItemPanel* item, s32* x, s32* y, s32* w, s32* h);

// @decomp va=0x1404eb6c0 symbol=SectionedListPanel_GetItemBounds status=cleaned name=vgui::SectionedListPanel::GetItemBounds subsys=vgui_and_input
extern "C" bool SectionedListPanel_GetItemBounds(
    SectionedListPanel* self, s32 itemID, s32 columnID, s32* x, s32* y, s32* w, s32* h)
{
    *h = 0;
    *w = 0;
    *y = 0;
    *x = 0;
    if (!self->IsItemIDValid(itemID))
        return false;

    SectionedItemPanel* item = self->m_pItems[itemID].m_pPanel;
    if (!item->IsVisible())
        return false;

    SectionedItem_GetBounds(item, x, y, w, h);
    *x = 0;
    *w = 0;
    s32 nCols = item->m_pHeader->GetColumnCount(item->m_nSectionID);
    for (s32 i = 0; i < nCols; ++i)
    {
        s32 cw = item->m_pHeader->GetColumnWidth(item->m_nSectionID, i);
        if (i == columnID)
        {
            *w = cw;
            break;
        }
        *x += cw;
    }
    return true;
}

} // namespace AgS4VguiBatch2

// ---------------------------------------------------------------------------
// RotatingProgressBar, RadioButton, FrameSystemButton key press, and
// SectionedListPanel think scrolling
// ---------------------------------------------------------------------------

namespace AgS4VguiBatch3
{

struct KVNode
{
    u8             pad_00[0x08];
    const char*    m_sValue;   // +0x08
    const wchar_t* m_wsValue;  // +0x10
    union
    {
        s32   m_iValue;
        float m_flValue;
    };                         // +0x18
    u8             pad_1C[0x0C];
    s8             m_iDataType;// +0x28
    u8             pad_29[0x27];
}; // size 0x50

struct Color
{
    u32 m_Raw;
};

struct IScheme
{
    void** vtable;
    void* GetBorder(const char* name)
    {
        typedef void* (*Fn)(IScheme*, const char*);
        return (*(Fn*)((u8*)vtable + 0x10))(this, name);
    }
};

struct ISurface
{
    void** vtable;
    void DrawSetTextureFile(s32 id, const char* filename, s32 hardwareFilter, bool forceReload)
    {
        typedef void (*Fn)(ISurface*, s32, const char*, s32, bool);
        (*(Fn*)((u8*)vtable + 0x140))(this, id, filename, hardwareFilter, forceReload);
    }
    s32 CreateNewTextureID(bool procedural)
    {
        typedef s32 (*Fn)(ISurface*, bool);
        return (*(Fn*)((u8*)vtable + 0x1A0))(this, procedural);
    }
};

struct IInput
{
    void** vtable;
    void GetCursorPos(s32& x, s32& y)
    {
        typedef void (*Fn)(IInput*, s32&, s32&);
        (*(Fn*)((u8*)vtable + 0x50))(this, x, y);
    }
    bool IsKeyDown(s32 code)
    {
        typedef bool (*Fn)(IInput*, s32);
        return (*(Fn*)((u8*)vtable + 0x90))(this, code);
    }
};

struct ISystem
{
    void** vtable;
};

struct PanelBase
{
    void** vtable;
    void SetScrollValue(s32 val)
    {
        typedef void (*Fn)(PanelBase*, s32);
        (*(Fn*)((u8*)vtable + 0x778))(this, val);
    }
    s32 GetScrollValue()
    {
        typedef s32 (*Fn)(PanelBase*);
        return (*(Fn*)((u8*)vtable + 0x780))(this);
    }
    void ClearSelected(s32 val)
    {
        typedef void (*Fn)(PanelBase*, s32);
        (*(Fn*)((u8*)vtable + 0x7C8))(this, val);
    }
    void SetTabPosition(s32 a, void* b, s32 c)
    {
        typedef void (*Fn)(PanelBase*, s32, void*, s32);
        (*(Fn*)((u8*)vtable + 0x828))(this, a, b, c);
    }
};

struct RotatingProgressBar : PanelBase
{
    u8    pad_008[0x29C];
    s32   m_iTextureID;   // +0x2A4
    char* m_pszImageName; // +0x2A8
};

struct RadioButton : PanelBase
{
    u8    pad_008[0x470];
    void* m_pSubPanel;    // +0x478
    s32   m_nTabPosition; // +0x480
    u8    pad_484[0x04];
    s32   m_nSubTabPos;   // +0x488
};

struct FrameSystemButton : PanelBase
{
    u8 pad_008[0x478];
    u8 m_bFlags; // +0x480
};

struct SectionedListPanel : PanelBase
{
    u8         pad_008[0x358];
    PanelBase* m_pScrollBar;     // +0x360
    u8         pad_368[0x20];
    float      m_flScrollDir;    // +0x388
    float      m_flScrollAccum;  // +0x38C
    float      m_flMaxScrollVel; // +0x390
    u8         pad_394[0x04];
    double     m_flLastTime;     // +0x398
};

extern "C"
{
    extern ISurface* g_pVGuiSurface;
    extern IInput*   g_pVGuiInput;
    extern ISystem*  g_pVGuiSystem;

    void    Panel_ApplySchemeSettings_Base(PanelBase* self, IScheme* pScheme);
    void    Button_ApplySettings_Base(PanelBase* self, KVNode* inResourceData);
    KVNode* KeyValues_FindKey(KVNode* self, const char* name, bool bCreate);
    void    MenuBar_ActivateMenu(PanelBase* pButton);
    void    MenuButton_OnKeyCodePressed_Base(PanelBase* self, s32 code);
    void    Panel_OnThink_Base(PanelBase* self);
    bool    Panel_IsWithinTraverse(PanelBase* self, s32 x, s32 y);
}

static __forceinline s32 KV_GetInt(KVNode* dat)
{
    if (dat)
    {
        switch (dat->m_iDataType)
        {
        case 1:
            return atoi(dat->m_sValue);
        case 3:
            return (s32)dat->m_flValue;
        case 5:
            return _wtoi(dat->m_wsValue);
        case 7:
            return 0;
        default:
            return dat->m_iValue;
        }
    }
    return 0;
}

// @decomp va=0x1404e2380 symbol=RotatingProgressBar_ApplySchemeSettings status=cleaned name=vgui::RotatingProgressBar::ApplySchemeSettings subsys=vgui_and_input
extern "C" void RotatingProgressBar_ApplySchemeSettings(RotatingProgressBar* __restrict self, IScheme* __restrict pScheme)
{
    Panel_ApplySchemeSettings_Base(self, pScheme);
    Color tmp;
    typedef Color* (*GetColFn)(PanelBase*, Color*, const char*, IScheme*);
    typedef void (*SetColFn)(PanelBase*, Color);
    void** vt = self->vtable;
    (*(SetColFn*)((u8*)vt + 0x218))(self, *(*(GetColFn*)((u8*)vt + 0x2E8))(self, &tmp, "ProgressBar.FgColor", pScheme));
    vt = self->vtable;
    (*(SetColFn*)((u8*)vt + 0x210))(self, *(*(GetColFn*)((u8*)vt + 0x2E8))(self, &tmp, "ProgressBar.BgColor", pScheme));
    typedef void (*SetBorderFn)(PanelBase*, void*);
    vt = self->vtable;
    (*(SetBorderFn*)((u8*)vt + 0x250))(self, pScheme->GetBorder("ButtonDepressedBorder"));
    if (self->m_pszImageName && strlen(self->m_pszImageName) != 0)
    {
        if (self->m_iTextureID == -1)
            self->m_iTextureID = g_pVGuiSurface->CreateNewTextureID(false);
        g_pVGuiSurface->DrawSetTextureFile(self->m_iTextureID, self->m_pszImageName, 1, false);
    }
}

// @decomp va=0x1404d9620 symbol=RadioButton_ApplySettings status=cleaned name=vgui::RadioButton::ApplySettings subsys=vgui_and_input
extern "C" void RadioButton_ApplySettings(RadioButton* self, KVNode* inResourceData)
{
    Button_ApplySettings_Base(self, inResourceData);
    self->ClearSelected(0);
    self->m_nSubTabPos = KV_GetInt(KeyValues_FindKey(inResourceData, "SubTabPosition", false));
    self->m_nTabPosition = KV_GetInt(KeyValues_FindKey(inResourceData, "TabPosition", false));
    self->SetTabPosition(0, self->m_pSubPanel, 0);
}

// @decomp va=0x1404bbd90 symbol=FrameSystemButton_OnKeyCodePressed status=cleaned name=vgui::FrameSystemButton::OnKeyCodePressed subsys=vgui_and_input
extern "C" void FrameSystemButton_OnKeyCodePressed(FrameSystemButton* self, s32 code)
{
    bool bShift = g_pVGuiInput->IsKeyDown(0x4F) || g_pVGuiInput->IsKeyDown(0x50);
    bool bCtrl = g_pVGuiInput->IsKeyDown(0x53) || g_pVGuiInput->IsKeyDown(0x54);
    bool bAlt = g_pVGuiInput->IsKeyDown(0x51) || g_pVGuiInput->IsKeyDown(0x52);
    if (!bShift && !bCtrl && !bAlt && code == 0x40 && !(self->m_bFlags & 1))
        MenuBar_ActivateMenu(self);
    MenuButton_OnKeyCodePressed_Base(self, code);
}

#pragma float_control(precise, on, push)
// @decomp va=0x1404ebc50 symbol=SectionedListPanel_OnThink status=cleaned name=vgui::SectionedListPanel::OnThink subsys=vgui_and_input
extern "C" void SectionedListPanel_OnThink(SectionedListPanel* self)
{
    Panel_OnThink_Base(self);
    s32 x, y;
    g_pVGuiInput->GetCursorPos(x, y);
    if (!Panel_IsWithinTraverse(self, x, y))
    {
        self->m_flScrollDir = 0.0f;
        self->m_flScrollAccum = 0.0f;
        return;
    }

    typedef double (*GetFrameTimeFn)(ISystem*);
    double curTime = (*(GetFrameTimeFn*)((u8*)g_pVGuiSystem->vtable + 0x28))(g_pVGuiSystem);
    float vel = self->m_flMaxScrollVel * self->m_flScrollDir;
    float dt = (float)((double)(float)curTime - self->m_flLastTime);
    self->m_flScrollAccum += dt * vel;
    if ((float)fabs((double)self->m_flScrollAccum) > 1.0f)
    {
        s32 cur = self->m_pScrollBar->GetScrollValue();
        self->m_pScrollBar->SetScrollValue((s32)((float)cur + self->m_flScrollAccum));
        self->m_flScrollAccum = 0.0f;
    }
    self->m_flLastTime = curTime;
}
#pragma float_control(pop)

} // namespace AgS4VguiBatch3

// ---------------------------------------------------------------------------
// CaptionGripPanel dragging
// ---------------------------------------------------------------------------

namespace AgS4VguiBatch4
{

struct IInput
{
    void** vtable;
    void GetCursorPos(s32& x, s32& y)
    {
        typedef void (*Fn)(IInput*, s32&, s32&);
        (*(Fn*)((u8*)vtable + 0x40))(this, x, y);
    }
    bool IsMouseDown(s32 code)
    {
        typedef bool (*Fn)(IInput*, s32);
        return (*(Fn*)((u8*)vtable + 0x68))(this, code);
    }
};

struct ISurface
{
    void** vtable;
    void GetWorkspaceBounds(s32& x, s32& y, s32& w, s32& h)
    {
        typedef void (*Fn)(ISurface*, s32&, s32&, s32&, s32&);
        (*(Fn*)((u8*)vtable + 0x3A8))(this, x, y, w, h);
    }
};

struct PanelBase
{
    void** vtable;
    void OnThink()
    {
        typedef void (*Fn)(PanelBase*);
        (*(Fn*)((u8*)vtable + 0x28))(this);
    }
    void OnMouseReleased(s32 code)
    {
        typedef void (*Fn)(PanelBase*, s32);
        (*(Fn*)((u8*)vtable + 0x380))(this, code);
    }
    void SetPos(s32 x, s32 y)
    {
        typedef void (*Fn)(PanelBase*, s32, s32);
        (*(Fn*)((u8*)vtable + 0x778))(this, x, y);
    }
};

struct CaptionGripPanel : PanelBase
{
    u8         pad_008[0x270];
    PanelBase* m_pFrame;       // +0x278
    u8         pad_280[0x08];
    u8         m_bDragging;    // +0x288
    u8         pad_289[0x13];
    s32        m_nDragOffsetX; // +0x29C
    s32        m_nDragOffsetY; // +0x2A0
};

extern "C"
{
    extern IInput*   g_pVGuiInput;
    extern ISurface* g_pVGuiSurface;
}

// @decomp va=0x1404a2570 symbol=CaptionGripPanel_OnCursorMoved status=cleaned name=CaptionGripPanel::OnCursorMoved subsys=vgui_and_input
extern "C" void CaptionGripPanel_OnCursorMoved(CaptionGripPanel* self, s32 x, s32 y)
{
    if (!self->m_bDragging)
        return;

    if (!g_pVGuiInput->IsMouseDown(0x6C))
    {
        self->OnMouseReleased(0x6C);
        return;
    }

    g_pVGuiInput->GetCursorPos(x, y);
    s32 wx, wy, ww, wh;
    g_pVGuiSurface->GetWorkspaceBounds(wx, wy, ww, wh);
    s32 maxX = wx + ww - 1;
    if (x < wx)
        x = wx;
    else if (x > maxX)
        x = maxX;

    s32 maxY = wy + wh - 1;
    if (y < wy)
        y = wy;
    else if (y > maxY)
        y = maxY;

    self->SetPos(x - self->m_nDragOffsetX, y - self->m_nDragOffsetY);
    self->m_pFrame->OnThink();
}

} // namespace AgS4VguiBatch4

// ---------------------------------------------------------------------------
// Slider tick painting and tick captions
// ---------------------------------------------------------------------------

namespace AgS4VguiBatch5
{

struct ISurface
{
    void** vtable;
    void DrawSetColor(u32 color)
    {
        typedef void (*Fn)(ISurface*, u32);
        (*(Fn*)((u8*)vtable + 0x68))(this, color);
    }
    void DrawFilledRect(s32 x0, s32 y0, s32 x1, s32 y1)
    {
        typedef void (*Fn)(ISurface*, s32, s32, s32, s32);
        (*(Fn*)((u8*)vtable + 0x80))(this, x0, y0, x1, y1);
    }
};

struct IMemAlloc
{
    virtual void v0();
    virtual void* Alloc(size_t sz); // +0x08
};

struct PanelBase
{
    void** vtable;
    bool IsEnabled()
    {
        typedef bool (*Fn)(PanelBase*);
        return (*(Fn*)((u8*)vtable + 0x1F8))(this);
    }
    void InvalidateLayout(bool bNow, bool bReloadScheme)
    {
        typedef void (*Fn)(PanelBase*, bool, bool);
        (*(Fn*)((u8*)vtable + 0x240))(this, bNow, bReloadScheme);
    }
    void GetNobBounds(s32* x, s32* y, s32* w, s32* h)
    {
        typedef void (*Fn)(PanelBase*, s32*, s32*, s32*, s32*);
        (*(Fn*)((u8*)vtable + 0x828))(this, x, y, w, h);
    }
    void GetTrackPos(s32 tickVal, s32* outX)
    {
        typedef void (*Fn)(PanelBase*, s32, s32*);
        (*(Fn*)((u8*)vtable + 0x830))(this, tickVal, outX);
    }
};

struct Slider : PanelBase
{
    u8         pad_008[0x2B8];
    float      m_flNobSize;       // +0x2C0
    u8         pad_2C4[0x04];
    PanelBase* m_pLeftCaption;    // +0x2C8
    PanelBase* m_pRightCaption;   // +0x2D0
    u32        m_TickColor;       // +0x2D8
    u8         pad_2DC[0x04];
    u32        m_TickDisabledCol; // +0x2E0
    u8         pad_2E4[0x08];
    s32        m_nTickValue;      // +0x2EC
    u8         m_bFlags;          // +0x2F0
};

extern "C"
{
    extern ISurface*  g_pVGuiSurface;
    extern IMemAlloc* g_pMemAlloc;

    IMemAlloc* CreateGlobalMemAlloc();
    void       TextImage_SetTextA(PanelBase* pImg, const char* text, s32 a, s32 b);
    PanelBase* TextImage_CtorA(PanelBase* pImg, const char* text);
    void       TextImage_SetTextB(PanelBase* pImg, const wchar_t* text, s32 a, s32 b, void* c);
    PanelBase* TextImage_CtorB(PanelBase* pImg, const wchar_t* text);
}

// @decomp va=0x1404ed260 symbol=Slider_PaintTicks status=cleaned name=vgui::Slider::PaintTicks subsys=vgui_and_input
extern "C" void Slider_PaintTicks(Slider* self)
{
    if (!(self->m_bFlags & 8))
        return;

    s32 a, b, d, c;
    self->GetNobBounds(&a, &c, &b, &d);
    s32 tx;
    self->GetTrackPos(self->m_nTickValue, &tx);
    float nob = self->m_flNobSize;
    s32 x = (s32)(nob * 0.5f + *(float*)&tx);
    s32 y = (s32)((float)c + nob);
    if (self->IsEnabled())
        g_pVGuiSurface->DrawSetColor(self->m_TickColor);
    else
        g_pVGuiSurface->DrawSetColor(self->m_TickDisabledCol);
    g_pVGuiSurface->DrawFilledRect(x, y, x + 1, y + 7);
}

// @decomp va=0x1404ed720 symbol=Slider_SetTickCaptionsA status=cleaned name=vgui::Slider::SetTickCaptionsA subsys=vgui_and_input
extern "C" void Slider_SetTickCaptionsA(Slider* self, const char* left, const char* right)
{
    if (left)
    {
        if (self->m_pLeftCaption)
        {
            TextImage_SetTextA(self->m_pLeftCaption, left, 0, 0);
        }
        else
        {
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            PanelBase* p = (PanelBase*)g_pMemAlloc->Alloc(0x3C0);
            self->m_pLeftCaption = p ? TextImage_CtorA(p, left) : nullptr;
        }
    }
    if (right)
    {
        if (self->m_pRightCaption)
        {
            TextImage_SetTextA(self->m_pRightCaption, right, 0, 0);
        }
        else
        {
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            PanelBase* p = (PanelBase*)g_pMemAlloc->Alloc(0x3C0);
            self->m_pRightCaption = p ? TextImage_CtorA(p, right) : nullptr;
        }
    }
    self->InvalidateLayout(false, false);
}

// @decomp va=0x1404ed830 symbol=Slider_SetTickCaptionsB status=cleaned name=vgui::Slider::SetTickCaptionsB subsys=vgui_and_input
extern "C" void Slider_SetTickCaptionsB(Slider* self, const wchar_t* left, const wchar_t* right)
{
    if (left)
    {
        if (self->m_pLeftCaption)
        {
            TextImage_SetTextB(self->m_pLeftCaption, left, 0, 0, nullptr);
        }
        else
        {
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            PanelBase* p = (PanelBase*)g_pMemAlloc->Alloc(0x3C0);
            self->m_pLeftCaption = p ? TextImage_CtorB(p, left) : nullptr;
        }
    }
    if (right)
    {
        if (self->m_pRightCaption)
        {
            TextImage_SetTextB(self->m_pRightCaption, right, 0, 0, nullptr);
        }
        else
        {
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            PanelBase* p = (PanelBase*)g_pMemAlloc->Alloc(0x3C0);
            self->m_pRightCaption = p ? TextImage_CtorB(p, right) : nullptr;
        }
    }
    self->InvalidateLayout(false, false);
}

} // namespace AgS4VguiBatch5

// ---------------------------------------------------------------------------
// Frame settings, ListViewPanel font update, and ScrollBar button repeat
// ---------------------------------------------------------------------------

namespace AgS4VguiBatch6
{

struct KeyValues
{
    u8  pad_00[0x18];
    s32 m_iValue;    // +0x18
    u8  pad_1C[0x0C];
    u8  m_iDataType; // +0x28
    u8  pad_29[0x27];
}; // size 0x50

struct ISurface
{
    void** vtable;
    s32 GetFontTall(u32 font)
    {
        typedef s32 (*Fn)(ISurface*, u32);
        return (*(Fn*)((u8*)vtable + 0x2C0))(this, font);
    }
};

struct ISystem
{
    void** vtable;
    s32 GetTimeMillis()
    {
        typedef s32 (*Fn)(ISystem*);
        return (*(Fn*)((u8*)vtable + 0x30))(this);
    }
};

struct TextImage
{
    void** vtable;
    void GetContentSize(s32& w, s32& h)
    {
        typedef void (*Fn)(TextImage*, s32&, s32&);
        (*(Fn*)((u8*)vtable + 0x10))(this, w, h);
    }
    void SetSize(s32 w, s32 h)
    {
        typedef void (*Fn)(TextImage*, s32, s32);
        (*(Fn*)((u8*)vtable + 0x20))(this, w, h);
    }
};

struct PanelBase
{
    void** vtable;
    void GetText(char* buf, s32 bufLen)
    {
        typedef void (*Fn)(PanelBase*, char*, s32);
        (*(Fn*)((u8*)vtable + 0x120))(this, buf, bufLen);
    }
    void SetFont(u32 font)
    {
        typedef void (*Fn)(PanelBase*, u32);
        (*(Fn*)((u8*)vtable + 0x7F0))(this, font);
    }
    void ScrollBy(s32 delta)
    {
        typedef void (*Fn)(PanelBase*, s32);
        (*(Fn*)((u8*)vtable + 0x818))(this, delta);
    }
    TextImage* GetTextImage()
    {
        typedef TextImage* (*Fn)(PanelBase*);
        return (*(Fn*)((u8*)vtable + 0x868))(this);
    }
    void UpdateItemLayout()
    {
        typedef void (*Fn)(PanelBase*);
        (*(Fn*)((u8*)vtable + 0x878))(this);
    }
    bool IsDepressed()
    {
        typedef bool (*Fn)(PanelBase*);
        return (*(Fn*)((u8*)vtable + 0x8F8))(this);
    }
};

struct Frame : PanelBase
{
    u8         pad_008[0x2F0];
    PanelBase* m_pCaption;      // +0x2F8
    u8         pad_300[0x80];
    s32        m_nClientInsetX; // +0x380
    u8         pad_384[0x18];
    u8         m_nFlags;        // +0x39C (bit 5 = titlebar visible)
    u8         m_nFlags2;       // +0x39D (bit 6 = clientinsetx override)
};

struct ListViewSlot
{
    PanelBase* m_pItem; // +0x00
    u32        m_nPrev; // +0x08
    s32        m_nNext; // +0x0C
}; // size 0x10

struct ListViewPanel : PanelBase
{
    u8            pad_008[0x280];
    ListViewSlot* m_pItems;     // +0x288
    u8            pad_290[0x10];
    s32           m_nFirstItem; // +0x2A0
    u8            pad_2A4[0x44];
    s32           m_nRowHeight; // +0x2E8
    u32           m_hFont;      // +0x2EC
};

struct ScrollBar : PanelBase
{
    u8         pad_008[0x278];
    PanelBase* m_pUpButton;   // +0x280
    PanelBase* m_pDownButton; // +0x288
    u8         pad_290[0x0C];
    s32        m_nNextRepeat; // +0x29C
    u8         m_bRepeating;  // +0x2A0
};

extern "C"
{
    extern ISurface* g_pVGuiSurface;
    extern ISystem*  g_pVGuiSystem;

    void       EditablePanel_GetSettings_Base(PanelBase* self, KeyValues* outData);
    KeyValues* KeyValues_FindKey(KeyValues* kv, const char* name, bool bCreate);
    void       KeyValues_SetStringValue(KeyValues* kv, const char* value);
}

static __forceinline void KV_SetInt(KeyValues* kv, const char* key, s32 value)
{
    KeyValues* dat = KeyValues_FindKey(kv, key, true);
    if (dat)
    {
        dat->m_iValue = value;
        dat->m_iDataType = 2;
    }
}

static __forceinline void KV_SetString(KeyValues* kv, const char* key, const char* value)
{
    KeyValues* dat = KeyValues_FindKey(kv, key, true);
    if (dat)
        KeyValues_SetStringValue(dat, value);
}

// @decomp va=0x1404a6e60 symbol=Frame_GetSettings status=cleaned name=vgui::Frame::GetSettings subsys=vgui_and_input
extern "C" void Frame_GetSettings(Frame* self, KeyValues* outResourceData)
{
    EditablePanel_GetSettings_Base(self, outResourceData);
    KV_SetInt(outResourceData, "settitlebarvisible", (self->m_nFlags >> 5) & 1);
    if (self->m_pCaption)
    {
        char title[255];
        self->m_pCaption->GetText(title, sizeof(title));
        if (title[0])
            KV_SetString(outResourceData, "title", title);
    }
    if (self->m_nFlags2 & 0x40)
        KV_SetInt(outResourceData, "clientinsetx_override", self->m_nClientInsetX);
}

// @decomp va=0x1404b8f70 symbol=ListViewPanel_SetFont status=cleaned name=vgui::ListViewPanel::SetFont subsys=vgui_and_input
extern "C" void ListViewPanel_SetFont(ListViewPanel* self, u32 font)
{
    if (!font)
        return;

    self->m_hFont = font;
    self->m_nRowHeight = g_pVGuiSurface->GetFontTall(font) + 1;
    for (s32 i = self->m_nFirstItem; i != -1; i = self->m_pItems[i].m_nNext)
    {
        self->m_pItems[i].m_pItem->SetFont(self->m_hFont);
        TextImage* img = self->m_pItems[i].m_pItem->GetTextImage();
        s32 w, h;
        img->GetContentSize(w, h);
        img->SetSize(w, h);
        self->m_pItems[i].m_pItem->UpdateItemLayout();
    }
}

// @decomp va=0x1404e49c0 symbol=ScrollBar_CheckButtonRepeat status=cleaned name=vgui::ScrollBar::CheckButtonRepeat subsys=vgui_and_input
extern "C" void ScrollBar_CheckButtonRepeat(ScrollBar* self)
{
    s32 dir = 0;
    if (self->m_pUpButton->IsDepressed())
        dir = -1;
    else if (self->m_pDownButton->IsDepressed())
        dir = 1;

    if (dir != 0)
    {
        self->ScrollBy(dir);
        if (self->m_nNextRepeat < g_pVGuiSystem->GetTimeMillis())
        {
            self->m_nNextRepeat = g_pVGuiSystem->GetTimeMillis() + 50;
            self->m_bRepeating = 1;
        }
        else
        {
            self->m_bRepeating = 0;
        }
    }
    else
    {
        self->m_nNextRepeat = g_pVGuiSystem->GetTimeMillis() + 400;
        self->m_bRepeating = 1;
    }
}

} // namespace AgS4VguiBatch6
} // namespace ag_u0

// --- Merged from vgui_ops_10.cpp ---
namespace ag_u1 {
// VGui RBTree purge destructors (0x14049ccf0, 0x140534730).

namespace VguiTreePurgeW5J
{
using namespace UtlTree;

struct Allocator { void (**vtable)(Allocator*, void*); };
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

struct Storage
{
    void* data; size_t capacity; s64 growSize;
    FORCEINLINE void Purge()
    {
        if (growSize < 0) return;
        if (data)
        {
            auto* allocator = g_Allocator_14D40B538;
            void* ptr = data;
            if (!allocator)
            {
                allocator = GetAllocator_140462930();
                ptr = data;
                g_Allocator_14D40B538 = allocator;
            }
            allocator->vtable[5](allocator, ptr);
            data = nullptr;
        }
        capacity = 0;
    }
};

// --- 0x14049ccf0: Tree20 purge + tail call 0x1404c3050 ---
using Tree20 = CUtlRBTree<u16, 20>;
struct TreeOwner20 { u8 pad00[0x280]; Tree20 tree; };
extern "C" RBNode<u16, 20>* TreeLinks20_14049D570(Tree20*, u16);
extern "C" void BaseDtor_1404C3050(TreeOwner20*);

// @decomp va=0x14049ccf0 size=350 symbol=VguiPanel280_Dtor_14049CCF0 status=cleaned name=sub_14049ccf0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VguiPanel280_Dtor_14049CCF0(TreeOwner20* self)
{
    Tree20* tree = &self->tree;
    RemoveAll<u16, u16, 20, TreeLinks20_14049D570>(tree);
    tree->m_FirstFree = 0xffff;
    auto* storage = reinterpret_cast<Storage*>(&tree->m_pElements);
    storage->Purge();
    tree->m_LastAlloc = 0xffff;
    storage->Purge();
    BaseDtor_1404C3050(self);
}

// --- 0x140534730: Tree24 dtor ---
using Tree24 = CUtlRBTree<u16, 24>;
struct TreeOwner24 { void* vtbl; void* ptr8; u8 pad10[0x10]; Tree24 tree; };
extern "C" u8 g_Vtbl_141399B00;
extern "C" void ReleasePtr_140001B90(void*);
extern "C" RBNode<u16, 24>* TreeLinks24_140535740(Tree24*, u16);

static FORCEINLINE void RemoveAll24(Tree24* tree)
{
    constexpr u16 invalid = 0xffff;
    if (tree->m_LastAlloc == invalid)
        return;

    u16 index = 0;
    index = index >= static_cast<u16>(tree->m_nNumAllocated) ? invalid : index;
    while (index != invalid)
    {
        if (index < static_cast<u16>(tree->m_nNumAllocated)
            && index <= tree->m_LastAlloc && TreeLinks24_140535740(tree, index)->m_Left != index)
        {
            reinterpret_cast<u16*>(&tree->m_pElements[index])[1] = tree->m_FirstFree;
            reinterpret_cast<u16*>(&tree->m_pElements[index])[0] = index;
            tree->m_FirstFree = index;
        }
        if (index == tree->m_LastAlloc)
            break;
        u16 candidate = index + 1;
        u16 next = invalid;
        if (candidate < static_cast<u16>(tree->m_nNumAllocated))
            next = candidate;
        index = next;
    }
    tree->m_Root = invalid;
    tree->m_NumElements = 0;
}

// @decomp va=0x140534730 size=341 symbol=VguiTree24_Dtor_140534730 status=cleaned name=sub_140534730 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VguiTree24_Dtor_140534730(TreeOwner24* self)
{
    self->vtbl = &g_Vtbl_141399B00;
    if (self->ptr8)
    {
        ReleasePtr_140001B90(self->ptr8);
        self->ptr8 = nullptr;
    }
    Tree24* tree = &self->tree;
    RemoveAll24(tree);
    tree->m_FirstFree = 0xffff;
    auto* storage = reinterpret_cast<Storage*>(&tree->m_pElements);
    storage->Purge();
    tree->m_LastAlloc = 0xffff;
    storage->Purge();
}
} // namespace VguiTreePurgeW5J
} // namespace ag_u1

// --- Merged from vgui_ops_11.cpp ---
namespace ag_u2 {
// VGui cross-subsystem twins: Panel_DispatchChild70 and Panel_FindMsgEntry.

namespace VguiTwinsW5J
{
// --- Panel find child + dispatch vfunc_70 (0x1404cd990) ---
struct VisPanel
{
    struct Methods
    {
        void* (*Handle)(VisPanel*);
        void* slots[13];
        bool (*Call70)(VisPanel*, void*);
        void* slots2[9];
        const char* (*Name)(VisPanel*);
    }* methods;
};

struct VisManager
{
    struct Methods
    {
        void* slots[33];
        int (*Count)(VisManager*, void*);
        void* (*Child)(VisManager*, void*, int);
        void* slots2[43];
        VisPanel* (*Resolve)(VisManager*, void*, const char*);
    }* methods;
};

extern "C" VisManager* g_Manager_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" int Compare_140466D30(const char*, const char*);

static FORCEINLINE VisPanel* FindChild(VisPanel* panel, const char* name)
{
    for (int i = 0; ; ++i)
    {
        auto manager = g_Manager_14D40B358;
        int count = manager ? manager->methods->Count(manager, panel->methods->Handle(panel)) : 0;
        if (i >= count)
            return nullptr;
        manager = g_Manager_14D40B358;
        auto methods = manager->methods;
        auto child = methods->Child(manager, panel->methods->Handle(panel), i);
        auto item = methods->Resolve(manager, child, g_Module_167F4FAF0);
        if (item && !Compare_140466D30(item->methods->Name(item), name))
            return item;
    }
}

// @decomp va=0x1404cd990 size=213 symbol=Panel_DispatchChild70_1404CD990 status=cleaned name=shared_vfunc_4cd990 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool Panel_DispatchChild70_1404CD990(VisPanel* panel, const char* name, void* arg)
{
    VisPanel* item = FindChild(panel, name);
    if (item)
        return item->methods->Call70(item, arg);
    return false;
}

// --- Panel message map lookup (0x1404c5f10) ---
static FORCEINLINE int StrCmpIUnrolled(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

struct MsgEntry { const char* name; u8 pad[0x38]; };
struct MsgMap { MsgEntry* entries; u8 pad_08[0x10]; int count; u8 pad_1c[0x0c]; MsgMap* base; };
struct MsgPanel { struct Methods { void* slots[0x120 / 8]; MsgMap* (*GetMsgMap)(MsgPanel*); }* methods; };

// @decomp va=0x1404c5f10 size=298 symbol=Panel_FindMsgEntry_1404C5F10 status=cleaned name=sub_1404c5f10 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE MsgEntry* Panel_FindMsgEntry_1404C5F10(MsgPanel* panel, const char* name)
{
    for (MsgMap* map = panel->methods->GetMsgMap(panel); map; map = map->base)
    {
        for (int i = 0; i < map->count; ++i)
        {
            MsgEntry* entry = &map->entries[i];
            if (!StrCmpIUnrolled(entry->name, name))
                return entry;
        }
    }
    return nullptr;
}
} // namespace VguiTwinsW5J
} // namespace ag_u2

// --- Merged from vgui_ops_12.cpp ---
namespace ag_u3 {
// VGUI tree selection and panel handle flag helpers (vgui_and_input).

namespace AgW5kVguiExact
{
struct VPanelHandleEntry
{
    u32   serial;
    u32   pad04;
    void* panel;
};

template <typename T>
struct UtlLLSlot
{
    T*  m_Element;
    s32 m_Previous;
    s32 m_Next;
};

template <typename T>
struct UtlLL
{
    UtlLLSlot<T>* m_pMemory;
    s32           m_nAllocationCount;
    u8            pad0C[0x20];
    s32           m_MaxElement;

    bool IsInMemory(s32 elem) const
    {
        return (m_pMemory[elem].m_Previous != elem) || (m_pMemory[elem].m_Next == elem);
    }
    bool IsValidIndex(s32 elem) const
    {
        return (static_cast<u32>(elem) < static_cast<u32>(m_nAllocationCount)) && (elem <= m_MaxElement) && IsInMemory(elem);
    }
    T* Element(s32 elem) const { return m_pMemory[elem].m_Element; }
};

struct TreeItem
{
    u8  pad00[0x2c0];
    u8* m_pSub;
};

struct CVGuiTree
{
    u8              pad00[0x280];
    UtlLL<TreeItem> m_Items;
};

extern "C"
{
    extern VPanelHandleEntry* g_VPanelEntries;
    extern u32                g_VPanelCount;

    void TreeSelect_140504240(void* self);
}

static FORCEINLINE void* HandleToObj(u32 h)
{
    if (h != 0xffffffffu)
    {
        u32 idx = h & 0xfffffu;
        if (idx < g_VPanelCount)
        {
            VPanelHandleEntry* e = &g_VPanelEntries[idx];
            u32 ser = h >> 20;
            u32 raw = e->serial;
            if ((raw & 0x7fffffffu) == ser && static_cast<s32>(raw) >= 0)
                return e->panel;
        }
    }
    return nullptr;
}
} // namespace AgW5kVguiExact

using namespace AgW5kVguiExact;

// @decomp va=0x14050a050 size=77 symbol=CVGuiTree_CheckSelect_14050A050 status=cleaned name=CVGuiTree__vfunc_285 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CVGuiTree_CheckSelect_14050A050(CVGuiTree* self, s32 idx)
{
    if (self->m_Items.IsValidIndex(idx))
    {
        u8* p = self->m_Items.Element(idx)->m_pSub;
        if (p[0x790] && !p[0x76c])
            TreeSelect_140504240(p);
    }
}

// @decomp va=0x1404c8360 size=84 symbol=Panel_CheckHandleFlag_1404C8360 status=cleaned name=sub_1404c8360 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool Panel_CheckHandleFlag_1404C8360(u8* self)
{
    u32 h = *reinterpret_cast<u32*>(self + 0xe8);
    if (h != 0xffffffffu)
    {
        void* obj = HandleToObj(h);
        auto vtbl = *reinterpret_cast<void***>(obj);
        return reinterpret_cast<bool(*)(void*)>(vtbl[0x10 / 8])(obj);
    }
    return false;
}
} // namespace ag_u3

// --- Merged from vgui_ops_13.cpp ---
namespace ag_u4 {
// VGUI tree node visible count and divider mouse capture (vgui_and_input).

namespace AgW5lVguiExtra
{

struct VObj { void** vtbl; };

struct TreeNodeF
{
    u8          pad00[0x290];
    TreeNodeF** m_pKids;     // +0x290
    u8          pad298[0x10];
    s32         m_nKidCount; // +0x2A8
    u8          pad2AC[0x04];
    u8          m_bExpanded; // +0x2B0
};

struct DividerPanel
{
    void** vtbl;
    u8     pad08[0x274];
    u8     m_bFlag27C; // +0x27C
    u8     pad27D[3];
    s32    m_nPos280;  // +0x280
    u8     m_bFlag284; // +0x284
};

extern "C" VObj* g_pVGuiInput_w5l_ex;

} // namespace AgW5lVguiExtra

using namespace AgW5lVguiExtra;

// @decomp va=0x140505bf0 size=150 symbol=TreeNode_CountVisible_140505BF0 status=cleaned name=sub_140505bf0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE s32 TreeNode_CountVisible_140505BF0(TreeNodeF* self)
{
    s32 count = 1;
    if (self->m_bExpanded)
    {
        for (s32 i = 0; i < self->m_nKidCount; ++i)
        {
            TreeNodeF* k = self->m_pKids[i];
            count += TreeNode_CountVisible_140505BF0(k);
        }
    }
    return count;
}

// @decomp va=0x1404ae710 size=108 symbol=Divider_CaptureMouse_1404AE710 status=cleaned name=sub_1404ae710 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Divider_CaptureMouse_1404AE710(DividerPanel* self, s32 code)
{
    (void)code;
    if (!self->m_bFlag284)
        return;
    VObj* inp = g_pVGuiInput_w5l_ex;
    void** iv = inp->vtbl;
    reinterpret_cast<void (*)(VObj*, void*)>(iv[0x10 / 8])(inp, reinterpret_cast<void* (*)(DividerPanel*)>(self->vtbl[0])(self));
    s32 x, y;
    reinterpret_cast<void (*)(VObj*, s32*, s32*)>(g_pVGuiInput_w5l_ex->vtbl[0x40 / 8])(g_pVGuiInput_w5l_ex, &x, &y);
    self->m_nPos280 = x;
    self->m_bFlag27C = 1;
}
} // namespace ag_u4

// --- Merged from vgui_ops_14.cpp ---
namespace ag_u5 {
// VGUI surface context helpers, ColorProperty setter, and panel scheme accessors (vgui_and_input).

namespace AgW5lVguiCore
{

struct VObj { void** vtbl; };

struct Color32
{
    u8 r, g, b, a;
    Color32() {}
    Color32(u8 r_, u8 g_, u8 b_, u8 a_) : r(r_), g(g_), b(b_), a(a_) {}
};

struct PropDesc
{
    const char* name;
    u8          pad08[0x20];
    void*     (*GetTarget)(void* obj);
};

struct IScheme
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void v3() = 0; virtual void v4() = 0;
    virtual Color32 GetColor(const char* name, Color32 defaultCol) = 0; // +0x28
};

struct ISchemeManager
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0;
    virtual IScheme* GetIScheme(u32 scheme) = 0; // +0x48
};

struct PanelBase
{
    virtual void* GetVPanel() = 0;
    virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0; virtual void v4() = 0;
    virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0;
    virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0;
    virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0;
    virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0; virtual void v20() = 0;
    virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0; virtual void v24() = 0;
    virtual void v25() = 0;
    virtual u32 GetScheme() = 0; // +0xD0
};

struct MatSurf
{
    u8    pad00[0x50];
    void* m_pDefaultMat; // +0x50
    u8    pad58[0xCC];
    s32   m_nTexId;      // +0x124
};

struct SchemePanel
{
    void** vtbl;
    u8     pad08[0xFC];
    s32    m_nScheme; // +0x104
};

extern "C"
{
    extern VObj*           g_pMatSys_w5l;
    extern VObj*           g_pVGuiPanel_w5l;
    extern VObj*           g_pSchemeMgr_w5l;
    extern ISchemeManager* g_pSchemeMgrObj_w5l;
    extern VObj            g_TexMgr_w5l;
    extern u8              g_bSurfFlagA_w5l;
    extern u8              g_bSurfFlagB_w5l;

    const char* KV_GetString_140474AE0(void* kv, const char* name, const char* def);
    Color32*    KV_GetColor_140474EB0(void* kv, Color32* out, const char* name, const Color32& def);
    void        MatSurf_Draw_14053F670(MatSurf* self, void* a, void* b);
    void        MatSurf_Flush_140544790(MatSurf* self);
}

} // namespace AgW5lVguiCore

using namespace AgW5lVguiCore;

// @decomp va=0x14053f1b0 size=102 symbol=MatSysSurface_ResetClip_14053F1B0 status=cleaned name=sub_14053f1b0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MatSysSurface_ResetClip_14053F1B0()
{
    g_bSurfFlagA_w5l = 0;
    struct CtxRef
    {
        VObj* p;
        CtxRef(VObj* x) : p(x) {}
        ~CtxRef()
        {
            void** v = p->vtbl;
            g_bSurfFlagB_w5l = 0;
            reinterpret_cast<void (*)(VObj*)>(v[0x08 / 8])(p);
        }
    };
    CtxRef ctx(reinterpret_cast<VObj* (*)(VObj*)>(g_pMatSys_w5l->vtbl[0x3F0 / 8])(g_pMatSys_w5l));
    reinterpret_cast<void (*)(VObj*, s32)>(ctx.p->vtbl[0x1C8 / 8])(ctx.p, 2);
    reinterpret_cast<void (*)(VObj*, s32)>(ctx.p->vtbl[0x1C8 / 8])(ctx.p, 0);
    reinterpret_cast<void (*)(VObj*, s32)>(ctx.p->vtbl[0x1C8 / 8])(ctx.p, 1);
}

// @decomp va=0x14053f8f0 size=156 symbol=CMatSystemSurface_vfunc125_14053F8F0 status=cleaned name=CMatSystemSurface::vfunc_125 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CMatSystemSurface_vfunc125_14053F8F0(MatSurf* self, void* a, void* b)
{
    void* mat = reinterpret_cast<void* (*)(VObj*, s32)>(g_TexMgr_w5l.vtbl[0x38 / 8])(&g_TexMgr_w5l, self->m_nTexId);
    if (!mat)
        mat = self->m_pDefaultMat;
    {
        struct CtxRef
        {
            VObj* p;
            CtxRef(VObj* x) : p(x) {}
            ~CtxRef() { reinterpret_cast<void (*)(VObj*)>(p->vtbl[0x08 / 8])(p); }
        };
        CtxRef ctx(reinterpret_cast<VObj* (*)(VObj*)>(g_pMatSys_w5l->vtbl[0x3F0 / 8])(g_pMatSys_w5l));
        reinterpret_cast<void (*)(VObj*, void*, s32)>(ctx.p->vtbl[0x98 / 8])(ctx.p, mat, 0);
    }
    MatSurf_Draw_14053F670(self, a, b);
}

// @decomp va=0x1404ceb70 size=187 symbol=ColorProperty_SetData_1404CEB70 status=cleaned name=sub_1404ceb70 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ColorProperty_SetData_1404CEB70(void* self, PanelBase* obj, void* kv, PropDesc* prop)
{
    (void)self;
    ISchemeManager* sm = g_pSchemeMgrObj_w5l;
    IScheme* pScheme = sm->GetIScheme(obj->GetScheme());
    if (!pScheme)
        return;
    Color32* pCol = reinterpret_cast<Color32*>(prop->GetTarget(obj));
    const char* str = KV_GetString_140474AE0(kv, prop->name, "");
    if (str && *str)
    {
        Color32 def(0, 0, 0, 0);
        *pCol = pScheme->GetColor(str, def);
    }
    else
    {
        Color32 def(0, 0, 0, 0);
        Color32 tmp;
        *pCol = *KV_GetColor_140474EB0(kv, &tmp, prop->name, def);
    }
}

// @decomp va=0x140542090 size=97 symbol=MatSurf_SetTexture_140542090 status=cleaned name=sub_140542090 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MatSurf_SetTexture_140542090(MatSurf* self, s32 texId)
{
    if (texId == self->m_nTexId)
        return;
    MatSurf_Flush_140544790(self);
    self->m_nTexId = texId;
    if (texId == -1)
    {
        struct CtxRef
        {
            VObj* p;
            CtxRef(VObj* x) : p(x) {}
            ~CtxRef() { reinterpret_cast<void (*)(VObj*)>(p->vtbl[0x08 / 8])(p); }
        };
        CtxRef ctx(reinterpret_cast<VObj* (*)(VObj*)>(g_pMatSys_w5l->vtbl[0x3F0 / 8])(g_pMatSys_w5l));
        reinterpret_cast<void (*)(VObj*, void*, s32)>(ctx.p->vtbl[0x98 / 8])(ctx.p, self->m_pDefaultMat, 0);
    }
}

// @decomp va=0x1404c50b0 size=121 symbol=Panel_GetScheme_1404C50B0 status=cleaned name=sub_1404c50b0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE s32 Panel_GetScheme_1404C50B0(SchemePanel* self)
{
    if (self->m_nScheme)
        return self->m_nScheme;
    void* parent = reinterpret_cast<void* (*)(SchemePanel*)>(self->vtbl[0x178 / 8])(self);
    if (parent)
    {
        VObj* mgr = g_pVGuiPanel_w5l;
        void** mvtbl = mgr->vtbl;
        void* p = reinterpret_cast<void* (*)(SchemePanel*)>(self->vtbl[0x178 / 8])(self);
        return reinterpret_cast<s32 (*)(VObj*, void*)>(mvtbl[0x180 / 8])(mgr, p);
    }
    VObj* sm = g_pSchemeMgr_w5l;
    return reinterpret_cast<s32 (*)(VObj*)>(sm->vtbl[0x20 / 8])(sm);
}

// @decomp va=0x1404c5130 size=105 symbol=Panel_SetSchemeName_1404C5130 status=cleaned name=sub_1404c5130 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_SetSchemeName_1404C5130(VObj* self, const char* tag)
{
    if (strlen(tag) && reinterpret_cast<s32 (*)(VObj*, const char*)>(g_pSchemeMgr_w5l->vtbl[0x28 / 8])(g_pSchemeMgr_w5l, tag))
    {
        void** svtbl = self->vtbl;
        s32 h = reinterpret_cast<s32 (*)(VObj*, const char*)>(g_pSchemeMgr_w5l->vtbl[0x28 / 8])(g_pSchemeMgr_w5l, tag);
        reinterpret_cast<void (*)(VObj*, s32)>(svtbl[0x2D0 / 8])(self, h);
    }
}
} // namespace ag_u5

// --- Merged from vgui_ops_2.cpp ---
namespace ag_u6 {
// Win32 GDI DIB bitmap allocation helper for CWin32Surface textures.


namespace AgS4bWin32Dib
{

struct BITMAPINFOHEADER_40
{
    u32 biSize;
    s32 biWidth;
    s32 biHeight;
    u16 biPlanes;
    u16 biBitCount;
    u32 biCompression;
    u32 biSizeImage;
    s32 biXPelsPerMeter;
    s32 biYPelsPerMeter;
    u32 biClrUsed;
    u32 biClrImportant;
};

extern "C"
{
    extern void* (*__imp_CreateDIBSection)(void* hDC, const void* pbmi, u32 usage, void** ppvBits, void* hSection, u32 offset);
    void Warning_Msg(const char* fmt, ...);
}

// @decomp va=0x140516380 symbol=Win32Surface_CreateDIB status=cleaned name=staticCreateBitmapHandle subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* Win32Surface_CreateDIB(s32 wide, s32 tall, void* hDC, void* unusedR9, void** outBits)
{
    BITMAPINFOHEADER_40 bmi = {};
    bmi.biSize = sizeof(BITMAPINFOHEADER_40);
    bmi.biWidth = wide;
    bmi.biHeight = -tall;
    bmi.biPlanes = 1;
    bmi.biBitCount = 32;
    bmi.biCompression = 0;

    void* hBmp = __imp_CreateDIBSection(hDC, &bmi, 0, outBits, nullptr, 0);
    if (!hBmp)
        Warning_Msg("staticCreateBitmapHandle: can't create DIB");
    return hBmp;
}

} // namespace AgS4bWin32Dib
} // namespace ag_u6

// --- Merged from vgui_ops_3.cpp ---
namespace ag_u7 {
// Core VGUI linked-list, panel, tree, menu, surface, and dialog routines.


typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int32_t s32;
typedef int64_t s64;

namespace AgW5dVguiCore {

struct GlobalNode_vc {
    s32 m_nPrev;                 // +0x00
    s32 m_nNext;                 // +0x04
    u8 pad08[0x18];
}; // size 0x20

struct GlobalList_vc
{
    u8 pad00[8];
    GlobalNode_vc* m_pMem;
    u32 m_nAlloc;
    u8 pad14[0x0C];
    s32 m_nHead;
    s32 m_nCount;
    s32 m_nFirstFree;
    s32 m_nMaxAlloc;
};

struct TreeNode_vc {
    void** vtbl;
    u8 pad08[0x288];
    TreeNode_vc** m_pKids290;    // +0x290
    u8 pad298[0x10];
    s32 m_nKidCount2A8;          // +0x2A8
    u8 pad2AC[0x04];
    u8 m_bExpanded2B0;           // +0x2B0
};

struct MenuNode_vc {
    void*** m_pItem;             // +0x00
    s32 m_nPrev;                 // +0x08
    s32 m_nNext;                 // +0x0C
}; // size 0x10

struct Menu_vc {
    void** vtbl;
    u8 pad08[0x290];
    MenuNode_vc* m_pNodes;       // +0x298
    u8 pad2A0[0x10];
    s32 m_nHead2B0;              // +0x2B0
};

struct SecHeader_vc {
    u64 pad00;
    void*** m_pPanel;            // +0x08
    u8 pad10[0x28];
}; // size 0x38

struct SecList_vc {
    void** vtbl;
    u8 pad08[0x290];
    SecHeader_vc* m_pSecs298;    // +0x298
    u8 pad2A0[0x10];
    s32 m_nSecCount2B0;          // +0x2B0
    u32 pad2B4;
    MenuNode_vc* m_pItems2B8;    // +0x2B8
    u8 pad2C0[0x10];
    s32 m_nItemHead2D0;          // +0x2D0
};

struct Panel39c_vc {
    void** vtbl;
    u8 pad08[0x394];
    u8 m_flags39C;               // +0x39C
};

struct PropDesc_vc {
    const char* m_pszName;       // +0x00
    u8 pad08[0x20];
    const char* (__fastcall* GetStr)(void* obj); // +0x28
};

struct TreeNodeText_vc {
    void** vtbl;
    u8 pad08[0xD8];
    u32 m_fgColorE0;             // +0xE0
    u8 padE4[0x688];
    u8 m_bFlag76C;               // +0x76C
    u8 pad76D[0x23];
    u8 m_bFlag790;               // +0x790
};

struct RichText_vc {
    void** vtbl;
    u8 pad08[0x288];
    u16* m_pText290;             // +0x290
    u8 pad298[0x10];
    s32 m_nLen2A8;               // +0x2A8
};

struct ScrollSlider_vc {
    void** vtbl;
    u8 pad08[0x273];
    u8 m_bVertical27B;           // +0x27B
    u32 pad27C;
    s32 m_nLow280;               // +0x280
    s32 m_nHigh284;              // +0x284
};

struct Win32Surface_vc {
    void** vtbl;
};

struct MatEntry_vc {
    u8** m_pObj00;               // +0x00
    u8 pad08[0x10];
    s32 m_nFlag18;               // +0x18
    u8 pad1C[0x08];
    s32 m_nFallback24;           // +0x24
    s32 m_nHeight28;             // +0x28
    u32 pad2C;
}; // size 0x30

struct FontMode_vc {
    u8 pad00[0x6C];
    s32 m_nMode6C;               // +0x6C
};

struct IKVSys_vc {
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void Free(void* p) = 0;
};

struct BuildModeDlg_vc {
    void** vtbl;
    u8 pad08[0x3C0];
    void*** m_pTarget3C8;        // +0x3C8
    u8 pad3D0[0x28];
    void*** m_pSaveBtn3F8;       // +0x3F8
    u8 pad400[0x38];
    void* m_pKV438;              // +0x438
};

struct TreeList_vc {
    u8 pad00[0x298];
    MenuNode_vc* m_pNodes;       // +0x298
    u8 pad2A0[0x50];
    s32* m_pOrder2F0;            // +0x2F0
    u8 pad2F8[0x10];
    s32 m_nCount308;             // +0x308
};

struct WinPt_vc {
    s32 x, y;
};

extern "C" {
    GlobalList_vc g_ListA_vc;
    GlobalList_vc g_ListB_vc;
    GlobalList_vc g_ListC_vc;
    GlobalNode_vc* FindNodeA_vc(GlobalList_vc* list, s32 idx);
    GlobalNode_vc* FindNodeB_vc(GlobalList_vc* list, s32 idx);
    GlobalNode_vc* FindNodeC_vc(s32 unused_maxAlloc, s32 idx);

    extern void* g_PanelAccessPanel_14D40B358;
    extern void* g_PanelAccessSurface_14D40B3B0;
    extern void* g_PanelInput_14D40B3B8;
    extern void* g_PanelSurface_14D40B3B0;
    void* g_pScheme_vc;
    void* g_pSurface_vc;
    void* g_KVSystem_vc;

    void SecList_Base141_vc(void* self, bool flag);
    void* KV_FindKey_vc(void* kv, const char* name, bool create);
    void KV_SetString_vc(void* kv, const char* val);
    void KV_Dtor_vc(void* kv);
    void TreeNodeText_Base134_vc(void* self);
    void TreeNode_SetExpanded_505a20_vc(void* self, bool exp);

    void* (__fastcall* g_pWindowFromPoint_vc)(WinPt_vc pt);
    u8 g_bCmdLineReady_vc;
    u8 g_CmdLine_vc;
    extern MatEntry_vc* g_FontEntries_1641E62C0;
    s32 g_nFontCount_vc;
    FontMode_vc* g_pFontMode_vc;
}

static __forceinline void DeleteKV_vc(void* kv) {
    if (kv) {
        KV_Dtor_vc(kv);
        reinterpret_cast<IKVSys_vc*>(&g_KVSystem_vc)->Free(kv);
    }
}

static __forceinline void* CommandLine_vc() {
    return !g_bCmdLineReady_vc ? nullptr : &g_CmdLine_vc;
}

} // namespace AgW5dVguiCore

using namespace AgW5dVguiCore;

// @decomp va=0x1404d4d20 size=178 status=cleaned symbol=GlobalListA_RemoveAll_vc
extern "C" DECOMP_NOINLINE void GlobalListA_RemoveAll_vc() {
    if (g_ListA_vc.m_nMaxAlloc == -1) {
        return;
    }
    s32 i = (g_ListA_vc.m_nAlloc > 0) ? 0 : -1;
    while (i != -1) {
        if (static_cast<u32>(i) < g_ListA_vc.m_nAlloc && i <= g_ListA_vc.m_nMaxAlloc) {
            GlobalNode_vc* n = FindNodeA_vc(&g_ListA_vc, i);
            if (n->m_nPrev != i) {
                g_ListA_vc.m_pMem[i].m_nNext = g_ListA_vc.m_nFirstFree;
                g_ListA_vc.m_pMem[i].m_nPrev = i;
                g_ListA_vc.m_nFirstFree = i;
            }
        }
        if (i == g_ListA_vc.m_nMaxAlloc) {
            break;
        }
        s32 next = i + 1;
        i = (static_cast<u32>(next) < g_ListA_vc.m_nAlloc) ? next : -1;
    }
    g_ListA_vc.m_nHead = -1;
    g_ListA_vc.m_nCount = 0;
}

// @decomp va=0x1404d5220 size=178 status=cleaned symbol=GlobalListB_RemoveAll_vc
extern "C" DECOMP_NOINLINE void GlobalListB_RemoveAll_vc() {
    if (g_ListB_vc.m_nMaxAlloc == -1) {
        return;
    }
    s32 i = (g_ListB_vc.m_nAlloc > 0) ? 0 : -1;
    while (i != -1) {
        if (static_cast<u32>(i) < g_ListB_vc.m_nAlloc && i <= g_ListB_vc.m_nMaxAlloc) {
            GlobalNode_vc* n = FindNodeB_vc(&g_ListB_vc, i);
            if (n->m_nPrev != i) {
                g_ListB_vc.m_pMem[i].m_nNext = g_ListB_vc.m_nFirstFree;
                g_ListB_vc.m_pMem[i].m_nPrev = i;
                g_ListB_vc.m_nFirstFree = i;
            }
        }
        if (i == g_ListB_vc.m_nMaxAlloc) {
            break;
        }
        s32 next = i + 1;
        i = (static_cast<u32>(next) < g_ListB_vc.m_nAlloc) ? next : -1;
    }
    g_ListB_vc.m_nHead = -1;
    g_ListB_vc.m_nCount = 0;
}

// @decomp va=0x14053bf20 size=171 status=cleaned symbol=GlobalListC_RemoveAll_vc
extern "C" DECOMP_NOINLINE void GlobalListC_RemoveAll_vc() {
    if (g_ListC_vc.m_nMaxAlloc == -1) {
        return;
    }
    s32 i = (g_ListC_vc.m_nAlloc > 0) ? 0 : -1;
    while (i != -1) {
        if (static_cast<u32>(i) < g_ListC_vc.m_nAlloc && i <= g_ListC_vc.m_nMaxAlloc) {
            GlobalNode_vc* n = FindNodeC_vc(g_ListC_vc.m_nMaxAlloc, i);
            if (n->m_nPrev != i) {
                g_ListC_vc.m_pMem[i].m_nNext = g_ListC_vc.m_nFirstFree;
                g_ListC_vc.m_pMem[i].m_nPrev = i;
                g_ListC_vc.m_nFirstFree = i;
            }
        }
        if (i == g_ListC_vc.m_nMaxAlloc) {
            break;
        }
        s32 next = i + 1;
        i = (static_cast<u32>(next) < g_ListC_vc.m_nAlloc) ? next : -1;
    }
    g_ListC_vc.m_nHead = -1;
    g_ListC_vc.m_nCount = 0;
}

// @decomp va=0x140505f00 size=153 status=cleaned symbol=TreeNode__SetVisible_vc
extern "C" DECOMP_NOINLINE void TreeNode__SetVisible_vc(TreeNode_vc* self, bool vis) {
    using GetVpFn = void* (__fastcall*)(TreeNode_vc*);
    using SetVisFn = void (__fastcall*)(void*, void*, bool);
    void* mgr = g_PanelAccessPanel_14D40B358;
    void** mvtbl = *reinterpret_cast<void***>(mgr);
    void* vp = reinterpret_cast<GetVpFn>(self->vtbl[0])(self);
    reinterpret_cast<SetVisFn>(mvtbl[0xF0 / 8])(mgr, vp, vis);
    bool childVis = vis && self->m_bExpanded2B0;
    for (s32 i = 0; i < self->m_nKidCount2A8; ++i) {
        TreeNode__SetVisible_vc(self->m_pKids290[i], childVis);
    }
}

// @decomp va=0x1405102d0 size=156 status=cleaned symbol=Menu__vfunc_142_vc
extern "C" DECOMP_NOINLINE void Menu__vfunc_142_vc(Menu_vc* self, bool state) {
    using GetVpFn = void* (__fastcall*)(Menu_vc*);
    using SetTopFn = void (__fastcall*)(void*, void*, bool);
    using ClearFn = void (__fastcall*)(void*);
    using SetItemFn = void (__fastcall*)(void*, bool);
    void* mgr = g_PanelAccessPanel_14D40B358;
    void** mvtbl = *reinterpret_cast<void***>(mgr);
    void* vp = reinterpret_cast<GetVpFn>(self->vtbl[0])(self);
    reinterpret_cast<SetTopFn>(mvtbl[0x1A8 / 8])(mgr, vp, state);
    reinterpret_cast<ClearFn>((*reinterpret_cast<void***>(g_PanelSurface_14D40B3B0))[0x3B8 / 8])(g_PanelSurface_14D40B3B0);
    for (s32 i = self->m_nHead2B0; i != -1; i = self->m_pNodes[i].m_nNext) {
        void*** item = self->m_pNodes[i].m_pItem;
        reinterpret_cast<SetItemFn>(item[0][0x470 / 8])(item, state);
    }
}

// @decomp va=0x1404e9490 size=167 status=cleaned symbol=SectionedListPanel__vfunc_141_vc
extern "C" DECOMP_NOINLINE void SectionedListPanel__vfunc_141_vc(SecList_vc* self, bool flag) {
    SecList_Base141_vc(self, flag);
    using Fn = void (__fastcall*)(void*, bool);
    for (s32 i = 0; i < self->m_nSecCount2B0; ++i) {
        SecHeader_vc* h = &self->m_pSecs298[i];
        reinterpret_cast<Fn>(h->m_pPanel[0][0x468 / 8])(h->m_pPanel, flag);
    }
    for (s32 i = self->m_nItemHead2D0; i != -1; i = self->m_pItems2B8[i].m_nNext) {
        void*** p = self->m_pItems2B8[i].m_pItem;
        reinterpret_cast<Fn>(p[0][0x468 / 8])(p, flag);
    }
}

// @decomp va=0x1404a4f10 size=153 status=cleaned symbol=Panel_4a4f10_vc
extern "C" DECOMP_NOINLINE void Panel_4a4f10_vc(Panel39c_vc* self) {
    using VoidFn = void (__fastcall*)(Panel39c_vc*);
    using BoolFn = bool (__fastcall*)(Panel39c_vc*);
    using IntFn = void (__fastcall*)(Panel39c_vc*, s32);
    using SetBoolFn = void (__fastcall*)(Panel39c_vc*, bool);
    using GetVpFn = void* (__fastcall*)(Panel39c_vc*);
    using RelFn = void (__fastcall*)(void*, void*, s32);
    reinterpret_cast<VoidFn>(self->vtbl[0x208 / 8])(self);
    if (reinterpret_cast<BoolFn>(self->vtbl[0x488 / 8])(self)) {
        reinterpret_cast<IntFn>(self->vtbl[0x78 / 8])(self, 0);
    }
    reinterpret_cast<SetBoolFn>(self->vtbl[0x130 / 8])(self, true);
    reinterpret_cast<SetBoolFn>(self->vtbl[0x1F0 / 8])(self, true);
    if (static_cast<int8_t>(self->m_flags39C) < 0) {
        self->m_flags39C &= 0x3F;
    }
    void* mgr = g_PanelAccessSurface_14D40B3B0;
    void** mvtbl = *reinterpret_cast<void***>(mgr);
    void* vp = reinterpret_cast<GetVpFn>(self->vtbl[0])(self);
    reinterpret_cast<RelFn>(mvtbl[0x1D8 / 8])(mgr, vp, 0);
}

// @decomp va=0x1404ceeb0 size=153 status=cleaned symbol=CHFontProperty__GetData_vc
extern "C" DECOMP_NOINLINE void CHFontProperty__GetData_vc(void* self, void* panel, void* kv, PropDesc_vc* desc) {
    (void)self;
    using GetResFn = s32 (__fastcall*)(void*);
    using GetSchemeFn = void* (__fastcall*)(void*, s32);
    using GetFontNameFn = const char* (__fastcall*)(void*, const char*);
    void* mgr = g_pScheme_vc;
    void** mvtbl = *reinterpret_cast<void***>(mgr);
    s32 res = reinterpret_cast<GetResFn>((*reinterpret_cast<void***>(panel))[0xD0 / 8])(panel);
    void* scheme = reinterpret_cast<GetSchemeFn>(mvtbl[0x48 / 8])(mgr, res);
    if (!scheme) {
        return;
    }
    const char* fontKey = desc->GetStr(panel);
    const char* fontName = reinterpret_cast<GetFontNameFn>((*reinterpret_cast<void***>(scheme))[0x20 / 8])(scheme, fontKey);
    void* sub = KV_FindKey_vc(kv, desc->m_pszName, true);
    if (sub) {
        KV_SetString_vc(sub, fontName);
    }
}

// @decomp va=0x140503cf0 size=149 status=cleaned symbol=TreeNodeText__vfunc_134_vc
extern "C" DECOMP_NOINLINE void TreeNodeText__vfunc_134_vc(TreeNodeText_vc* self) {
    TreeNodeText_Base134_vc(self);
    if (!self->m_bFlag790 || !self->m_bFlag76C) {
        return;
    }
    using GetVpFn = void* (__fastcall*)(TreeNodeText_vc*);
    using GetSizeFn = void (__fastcall*)(void*, void*, s32*, s32*);
    using SetColFn = void (__fastcall*)(void*, u32);
    using DrawRectFn = void (__fastcall*)(void*, s32, s32, s32, s32);
    void* mgr = g_PanelAccessPanel_14D40B358;
    void** mvtbl = *reinterpret_cast<void***>(mgr);
    void* vp = reinterpret_cast<GetVpFn>(self->vtbl[0])(self);
    s32 w, h;
    reinterpret_cast<GetSizeFn>(mvtbl[0x60 / 8])(mgr, vp, &w, &h);
    reinterpret_cast<SetColFn>((*reinterpret_cast<void***>(g_pSurface_vc))[0x68 / 8])(g_pSurface_vc, self->m_fgColorE0);
    reinterpret_cast<DrawRectFn>((*reinterpret_cast<void***>(g_pSurface_vc))[0x98 / 8])(g_pSurface_vc, 0, 0, w, h);
}

// @decomp va=0x140506dc0 size=140 status=cleaned symbol=TreeNode__vfunc_111_vc
extern "C" DECOMP_NOINLINE void TreeNode__vfunc_111_vc(TreeNode_vc* self, s32 code) {
    using GetCurFn = void (__fastcall*)(void*, s32*, s32*);
    using GetVpFn = void* (__fastcall*)(TreeNode_vc*);
    using AbsToLocFn = void (__fastcall*)(void*, void*, s32*, s32*);
    s32 cx, cy;
    reinterpret_cast<GetCurFn>((*reinterpret_cast<void***>(g_PanelInput_14D40B3B8))[0x40 / 8])(g_PanelInput_14D40B3B8, &cx, &cy);
    if (code != 0x6C) {
        return;
    }
    void* mgr = g_PanelAccessPanel_14D40B358;
    void** mvtbl = *reinterpret_cast<void***>(mgr);
    void* vp = reinterpret_cast<GetVpFn>(self->vtbl[0])(self);
    s32 lx, ly;
    reinterpret_cast<AbsToLocFn>(mvtbl[0x98 / 8])(mgr, vp, &lx, &ly);
    cx -= lx;
    cy -= ly;
    if (cx > 20) {
        TreeNode_SetExpanded_505a20_vc(self, !self->m_bExpanded2B0);
    }
}

// @decomp va=0x1404decc0 size=138 status=cleaned symbol=RichTextCommon__vfunc_242_vc
extern "C" DECOMP_NOINLINE void RichTextCommon__vfunc_242_vc(RichText_vc* self, s32 start, u16* out, s32 byteSize) {
    if (!out) {
        return;
    }
    s32 maxChars = static_cast<s32>(static_cast<u64>(byteSize) >> 1);
    s32 end = start + maxChars - 1;
    s32 i = start;
    for (; i < end && i < self->m_nLen2A8; ++i) {
        out[i - start] = self->m_pText290[i];
    }
    out[i - start] = 0;
    out[maxChars - 1] = 0;
}

// @decomp va=0x1404e5fd0 size=136 status=cleaned symbol=ScrollBarSlider__vfunc_251_vc
extern "C" DECOMP_NOINLINE bool ScrollBarSlider__vfunc_251_vc(ScrollSlider_vc* self) {
    using GetCurFn = void (__fastcall*)(void*, s32*, s32*);
    using GetVpFn = void* (__fastcall*)(ScrollSlider_vc*);
    using AbsToLocFn = void (__fastcall*)(void*, void*, s32*, s32*);
    s32 cx, cy;
    reinterpret_cast<GetCurFn>((*reinterpret_cast<void***>(g_PanelInput_14D40B3B8))[0x40 / 8])(g_PanelInput_14D40B3B8, &cx, &cy);
    void* mgr = g_PanelAccessPanel_14D40B358;
    void** mvtbl = *reinterpret_cast<void***>(mgr);
    void* vp = reinterpret_cast<GetVpFn>(self->vtbl[0])(self);
    s32 lx, ly;
    reinterpret_cast<AbsToLocFn>(mvtbl[0x98 / 8])(mgr, vp, &lx, &ly);
    s32 pos = self->m_bVertical27B ? (cy - ly) : (cx - lx);
    return pos >= self->m_nLow280 && pos < self->m_nHigh284;
}

// @decomp va=0x1405183d0 size=147 status=cleaned symbol=CWin32Surface__vfunc_71_vc
extern "C" DECOMP_NOINLINE bool CWin32Surface__vfunc_71_vc(Win32Surface_vc* self, s32 x, s32 y) {
    WinPt_vc pt = { x, y };
    void* hwnd = g_pWindowFromPoint_vc(pt);
    using GetCountFn = s32 (__fastcall*)(Win32Surface_vc*);
    using GetObjFn = void*** (__fastcall*)(Win32Surface_vc*, s32);
    using GetHwndFn = void** (__fastcall*)(void*);
    s32 n = reinterpret_cast<GetCountFn>(self->vtbl[0x340 / 8])(self);
    for (s32 i = 0; i < n; ++i) {
        void*** obj = reinterpret_cast<GetObjFn>(self->vtbl[0x348 / 8])(self, i);
        void** phwnd = reinterpret_cast<GetHwndFn>(obj[0][0x10 / 8])(obj);
        if (*phwnd == hwnd) {
            return true;
        }
        n = reinterpret_cast<GetCountFn>(self->vtbl[0x340 / 8])(self);
    }
    return false;
}

// @decomp va=0x140543310 size=147 status=cleaned symbol=CMatSystemSurface__vfunc_89_vc
extern "C" DECOMP_NOINLINE s32 CMatSystemSurface__vfunc_89_vc(void* self, s32 font) {
    (void)self;
    using CheckFn = s32 (__fastcall*)(void*, const char*);
    using GetFn = s32 (__fastcall*)(void*);
    void* cl = CommandLine_vc();
    if (reinterpret_cast<CheckFn>((*reinterpret_cast<void***>(cl))[0x58 / 8])(cl, "-tools")) {
        MatEntry_vc* e = &g_FontEntries_1641E62C0[font];
        if (e->m_nFlag18 == 0) {
            return e->m_nFallback24;
        }
        void* obj = e->m_pObj00[1];
        return reinterpret_cast<GetFn>((*reinterpret_cast<void***>(obj))[0x40 / 8])(obj);
    }
    return (font < g_nFontCount_vc) ? g_FontEntries_1641E62C0[font].m_nHeight28 : 0;
}

// @decomp va=0x140543280 size=140 status=cleaned symbol=CMatSystemSurface__vfunc_88_vc
extern "C" DECOMP_NOINLINE s32 CMatSystemSurface__vfunc_88_vc(void* self, s32 font) {
    (void)self;
    using CheckFn = s32 (__fastcall*)(void*, const char*);
    using GetFn = s32 (__fastcall*)(void*);
    void* cl = CommandLine_vc();
    if (reinterpret_cast<CheckFn>((*reinterpret_cast<void***>(cl))[0x58 / 8])(cl, "-tools")) {
        MatEntry_vc* e = &g_FontEntries_1641E62C0[font];
        if (e->m_nFlag18 == 0) {
            return e->m_nFallback24;
        }
        void* obj = e->m_pObj00[1];
        return reinterpret_cast<GetFn>((*reinterpret_cast<void***>(obj))[0x38 / 8])(obj);
    }
    if (font < g_nFontCount_vc) {
        s32 h = g_FontEntries_1641E62C0[font].m_nHeight28;
        if (h != 0) {
            return h;
        }
    }
    return g_pFontMode_vc->m_nMode6C;
}

// @decomp va=0x1404950d0 size=141 status=cleaned symbol=BuildModeDialog__vfunc_315_vc
extern "C" DECOMP_NOINLINE void BuildModeDialog__vfunc_315_vc(BuildModeDlg_vc* self) {
    if (self->m_pKV438) {
        using Fn2F8 = void (__fastcall*)(void*, void*);
        using Fn9A0 = void (__fastcall*)(BuildModeDlg_vc*, void*);
        reinterpret_cast<Fn2F8>(self->m_pTarget3C8[0][0x2F8 / 8])(self->m_pTarget3C8, self->m_pKV438);
        reinterpret_cast<Fn9A0>(self->vtbl[0x9A0 / 8])(self, self->m_pTarget3C8);
        DeleteKV_vc(self->m_pKV438);
        self->m_pKV438 = nullptr;
    }
    using SetEnFn = void (__fastcall*)(void*, bool);
    reinterpret_cast<SetEnFn>(self->m_pSaveBtn3F8[0][0x1F0 / 8])(self->m_pSaveBtn3F8, true);
}

// @decomp va=0x14050db40 size=119 status=cleaned symbol=Tree_CountVisibleItems_vc
extern "C" DECOMP_NOINLINE s32 Tree_CountVisibleItems_vc(TreeList_vc* self) {
    s32 vis = 0;
    s32 n = self->m_nCount308;
    for (s32 i = 0; i < n; ++i) {
        void*** p = self->m_pNodes[self->m_pOrder2F0[i]].m_pItem;
        using IsVisFn = bool (__fastcall*)(void*);
        if (reinterpret_cast<IsVisFn>(p[0][0x138 / 8])(p)) {
            ++vis;
        }
    }
    return vis;
}
} // namespace ag_u7

// --- Merged from vgui_ops_4.cpp ---
namespace ag_u8 {
// VGUI panel and list control methods.


typedef uint8_t u8;
typedef uint32_t u32;
typedef int32_t s32;

namespace AgW5eVguiCore {

struct SecItem_vc {
    struct Vtbl {
        void* pad0[67];
        void (*SetColor)(SecItem_vc*, u32);
        void* pad1[4];
        void (*InvalidateLayout)(SecItem_vc*, bool, bool);
        void* pad2[208];
        void (*SetCustomColor)(SecItem_vc*, bool);
    }* vtbl;
};

struct SecSlot_vc {
    SecItem_vc* item;
    s32 prev;
    s32 next;
};

struct SectionedList_vc {
    u8 pad00[0x2B8];
    SecSlot_vc* m_pItems;
    u32 m_nCap;
    u8 pad2C4[0x20];
    s32 m_nLastAlloc;
};

struct DrawingContext_vc {
    void* reserved;
    void* device;
};

struct ContextSource_vc {
    struct Vtbl {
        void* reserved[2];
        DrawingContext_vc* (*GetContext)(ContextSource_vc*);
    }* vtbl;
};

struct Win32Surface_vc {
    u8 panel[0x58];
    ContextSource_vc* contextSource;
};

struct TreeIdItem_vc {
    u8 pad00[0x27C];
    s32 id;
};

struct UtlVecInt_vc {
    s32* m_pMemory;
    s64 m_nAlloc;
    s64 m_nGrow;
    s32 m_nSize;
    u32 pad1C;

    FORCEINLINE void AddToTail(const s32& val);
};

struct TreeSel_vc {
    u8 pad00[0x2F0];
    TreeIdItem_vc** kids;
    u8 pad2F8[0x10];
    s32 count;
};

struct Panel_4c5aa0_vc {
    void** vtbl;
    u8 pad08[0x50];
    s32 m_nVal58;
};

struct ListCol_vc {
    void*** m_pHdr00;
    u8 pad08[0x10];
    void*** m_pPanel18;
    u8 pad20[9];
    u8 m_bHidden29;
    u8 m_bLocked2A;
    u8 pad2B[0x4D];
}; // size 0x78

struct ListPanelVis_vc {
    void** vtbl;
    u8 pad08[0x280];
    ListCol_vc* m_pCols;
    u8 pad290[0x40];
    u8* m_pMap;
};

struct IPanel_vc {
    struct Vtbl {
        void* pad0[19];
        void (*GetPos)(IPanel_vc*, void*, s32*, s32*);                  // +0x98
        void* pad1[3];
        void (*SendMsg)(IPanel_vc*, void*, void*, void*, float);        // +0xB8
        void* pad2[16];
        void (*RequestFocus)(IPanel_vc*, void*);                        // +0x140
        void* pad3[1];
        bool (*HasParent)(IPanel_vc*, void*, void*);                    // +0x150
        void* pad4[35];
        void* (*FindChild)(IPanel_vc*, const char*, const char*);       // +0x270
        bool (*IsMouseInputEnabled)(IPanel_vc*, void*);                 // +0x278
        void (*SetMouseInputEnabled)(IPanel_vc*, void*, bool);          // +0x280
    }* vtbl;
};

struct IInput_vc {
    struct Vtbl {
        void* pad0[4];
        void* (*GetFocus)(IInput_vc*);                                  // +0x20
        void* pad1[3];
        void (*GetCursorPos)(IInput_vc*, s32*, s32*);                   // +0x40
        void* pad2[47];
        void (*SetModalSubTree)(IInput_vc*, void*);                     // +0x1C0
    }* vtbl;
};

struct TreeNode_152_vc {
    void** vtbl;
    u8 pad08[0x28];
    u8* m_pExpanded30;
};

struct Panel280_vc {
    void** vtbl;
    u8 pad08[0x278];
    void* m_pVal280;
};

struct PanelVec464_vc {
    void** vtbl;
    u8 pad08[0x45C];
    s32 m_nIdx464;
};

struct Dragger_vc {
    void** vtbl;
    u8 pad08[0x270];
    s32 m_nCol278;
    u8 pad27C[8];
    bool m_bEnabled284;
};

struct Panel4a78c0_vc {
    void** vtbl;
    u8 pad08[0x278];
    void*** m_pSub280;
};

struct NavMenu_vc {
    u8 pad00[0x350];
    u8 m_bBit0 : 1;
    u8 m_bBit1 : 1;
    u8 m_bRest : 6;
    u8 pad351[0x27];
    s32 m_nVal378;
};

struct NavCombo_vc {
    u8 pad00[0x770];
    NavMenu_vc* m_pMenu770;
};

struct SecList284_vc {
    void** vtbl;
    u8 pad08[0x350];
    s32 m_nTotalH358;
    u8 pad35C[0x15];
    u8 m_bDirty371;
};

struct IPanel284_vc {
    struct Vtbl {
        void* pad0[12];
        void (*GetSize)(IPanel284_vc*, void*, s32*, s32*);
    }* vtbl;
};

struct BuildDialog314_vc {
    void** vtbl;
    u8 pad08[0x3C8];
    void*** m_pCombo3D0;
    u8 pad3D8[0x20];
    void*** m_pSave3F8;
    u8 pad400[0x38];
    void* m_pKV438;
};

struct IKVSysFree_vc {
    struct Vtbl {
        void* pad0[2];
        void (*Free)(IKVSysFree_vc*, void*);
    }* vtbl;
};

struct PropDesc_vc {
    const char* name;
    void* pad08[4];
    u8* (*GetPtr)(void*);
};

struct FontPage_vc {
    u8 pad00[0x16];
    u8 m_idx[1];
};

struct FontGlyph_vc {
    u8 pad00[0x08];
    short a;
    short b;
    short c;
}; // size 0x0E

struct FontData_vc {
    u8 pad00[0x08];
    FontPage_vc* m_pPages;
    FontGlyph_vc* m_pGlyphs;
    u64 pad18;
}; // size 0x20

struct BitmapFont_vc {
    u8 pad00[0xC50];
    s32 m_nFontIdxC50;
    float m_flScaleC54;
};

struct FrameSysBtn139_vc {
    void** vtbl;
    u8 pad08[0x478];
    u32 m_flags480;
    u8 pad484[4];
    void*** m_pImg488;
    s32 m_nIdx490;
};

struct IPanel139_vc {
    struct Vtbl {
        void* pad0[12];
        void (*GetSize)(IPanel139_vc*, void*, s32*, s32*);
    }* vtbl;
};

struct Color_vc {
    u8 r, g, b, a;
};

struct FrameSysBtn62_vc {
    void** vtbl;
    u8 pad08[0x498];
    void* m_pEnImg4A0;
    void* m_pDisImg4A8;
    Color_vc m_enCol4B0;
    Color_vc m_disCol4B4;
};

struct IKVSys_vc {
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
};

extern "C" {
    __declspec(dllimport) unsigned long SetBkColor(void*, unsigned long);
    void UtlVecInt_Ensure_317430_vc(UtlVecInt_vc* vec, s64 count);
    void UtlVecInt_Grow_1e9c50_vc(UtlVecInt_vc* vec, s64 count);
    bool Check_4c5740_vc(void* vp);
    extern IPanel_vc* g_PanelViewMessages_14D40B3C0;
    extern IPanel_vc* g_PanelViewPanel_14D40B358;
    extern IInput_vc* g_WidgetInput_14D40B3B8;
    extern IInput_vc* g_WidgetSurface_14D40B3B0;
    void* g_kvSys_vc;
    void* KV_InitInt_472fb0_vc(void* mem, const char* name, const char* key, s32 val);
    void PushVecPtr_1e97e0_vc(void* vec, void** elem);
    void Call_4a06a0_vc(void* self);
    void sub_1404fdde0_vc(NavCombo_vc* self, bool a, s32 b);
    IPanel284_vc* g_pPanel284_vc;
    void SecList_4e8720_vc(SecList284_vc* self);
    void SecList_4e8b50_vc(SecList284_vc* self, s32* out);
    void KV_Free_473210_vc(void* kv);
    IKVSysFree_vc g_kvSysFree_vc;
    s32 KV_GetInt_4748f0_vc(void* kv, const char* key, s32 def);
    extern FontData_vc* g_BitmapFonts_141F0AF88;
    IPanel139_vc* g_pPanel139_vc;
    void shared_vfunc_4981a0_vc(FrameSysBtn139_vc* self);
    void shared_vfunc_4c3f70_btn62_vc(FrameSysBtn62_vc* self, bool enabled);
}

inline void UtlVecInt_vc::AddToTail(const s32& val) {
    s32 idx = m_nSize;
    s64 need = static_cast<s64>(idx + 1) - m_nAlloc;
    if (need > 0) {
        UtlVecInt_Grow_1e9c50_vc(this, need);
    }
    ++m_nSize;
    m_pMemory[idx] = val;
}

} // namespace AgW5eVguiCore

using namespace AgW5eVguiCore;

// @decomp va=0x1404ea1c0 size=129 status=cleaned symbol=SectionedListPanel__vfunc_253_vc
extern "C" DECOMP_NOINLINE void SectionedListPanel__vfunc_253_vc(SectionedList_vc* self, s32 index, u32 color) {
    if (static_cast<u32>(index) < self->m_nCap && index <= self->m_nLastAlloc) {
        SecSlot_vc* items = self->m_pItems;
        if (items[index].prev == index && items[index].next != index) {
            return;
        }
        SecItem_vc* item = self->m_pItems[index].item;
        item->vtbl->SetColor(item, color);
        self->m_pItems[index].item->vtbl->SetCustomColor(self->m_pItems[index].item, true);
        self->m_pItems[index].item->vtbl->InvalidateLayout(self->m_pItems[index].item, false, false);
    }
}

// @decomp va=0x140515520 size=55 status=cleaned symbol=CWin32Surface__vfunc_14_vc
extern "C" DECOMP_NOINLINE unsigned long CWin32Surface__vfunc_14_vc(Win32Surface_vc* surface, u8 r, u8 g, u8 b) {
    unsigned long color = static_cast<unsigned long>(
        (static_cast<u8>(r) | (static_cast<unsigned short>(static_cast<u8>(g)) << 8)) |
        (static_cast<unsigned long>(static_cast<u8>(b)) << 16)
    );
    ContextSource_vc* src = surface->contextSource;
    return SetBkColor(src->vtbl->GetContext(src)->device, color);
}

// @decomp va=0x1405087e0 size=157 status=cleaned symbol=CVGuiTree__vfunc_261_vc
extern "C" DECOMP_NOINLINE void CVGuiTree__vfunc_261_vc(TreeSel_vc* self, UtlVecInt_vc* out) {
    out->m_nSize = 0;
    s64 count = self->count;
    UtlVecInt_Ensure_317430_vc(out, count);
    for (s64 i = 0; i < count; ++i) {
        out->AddToTail(self->kids[i]->id);
    }
}

// @decomp va=0x1404c5aa0 size=141 status=cleaned symbol=shared_vfunc_4c5aa0_vc
extern "C" DECOMP_NOINLINE void shared_vfunc_4c5aa0_vc(Panel_4c5aa0_vc* self, s32 arg) {
    using VP = void* (__fastcall*)(void*);
    using BoolFn = bool (__fastcall*)(void*);
    using VoidFn = void (__fastcall*)(void*);
    using IntFn = void (__fastcall*)(void*, s32);
    self->m_nVal58 = 0;
    if (!Check_4c5740_vc(reinterpret_cast<VP>(self->vtbl[0])(self))) {
        return;
    }
    if (reinterpret_cast<BoolFn>(self->vtbl[0x2A0 / 8])(self)) {
        return;
    }
    if (!reinterpret_cast<BoolFn>(self->vtbl[0x480 / 8])(self)) {
        reinterpret_cast<VoidFn>(self->vtbl[0x688 / 8])(self);
        return;
    }
    if (!reinterpret_cast<BoolFn>(self->vtbl[0x298 / 8])(self)) {
        reinterpret_cast<IntFn>(self->vtbl[0x3B0 / 8])(self, arg);
        reinterpret_cast<VoidFn>(self->vtbl[0x688 / 8])(self);
    }
}

// @decomp va=0x1404b07c0 size=133 status=cleaned symbol=ListPanel__vfunc_255_vc
extern "C" DECOMP_NOINLINE void ListPanel__vfunc_255_vc(ListPanelVis_vc* self, s32 col, bool visible) {
    bool hidden = !visible;
    ListCol_vc* c = &self->m_pCols[self->m_pMap[col]];
    if (c->m_bHidden29 == hidden || c->m_bLocked2A) {
        return;
    }
    c->m_bHidden29 = hidden;
    using SetVisFn = void (__fastcall*)(void*, bool);
    using InvFn = void (__fastcall*)(void*, bool, bool);
    if (hidden) {
        reinterpret_cast<SetVisFn>(c->m_pHdr00[0][0x130 / 8])(c->m_pHdr00, false);
        reinterpret_cast<SetVisFn>(c->m_pPanel18[0][0x130 / 8])(c->m_pPanel18, false);
    } else {
        reinterpret_cast<SetVisFn>(c->m_pHdr00[0][0x130 / 8])(c->m_pHdr00, true);
        reinterpret_cast<SetVisFn>(c->m_pPanel18[0][0x130 / 8])(c->m_pPanel18, true);
    }
    reinterpret_cast<InvFn>(self->vtbl[0x240 / 8])(self, false, false);
}

// @decomp va=0x1404c3f70 size=139 status=cleaned symbol=shared_vfunc_4c3f70_vc
extern "C" DECOMP_NOINLINE void shared_vfunc_4c3f70_vc(void*** self, bool enabled) {
    using GetVP = void* (__fastcall*)(void*);
    using InvFn = void (__fastcall*)(void*, bool, bool);
    using RepFn = void (__fastcall*)(void*);
    IPanel_vc* p1 = g_PanelViewPanel_14D40B358;
    IPanel_vc::Vtbl* v1 = p1->vtbl;
    if (enabled != v1->IsMouseInputEnabled(p1, reinterpret_cast<GetVP>(self[0][0])(self))) {
        IPanel_vc* p2 = g_PanelViewPanel_14D40B358;
        IPanel_vc::Vtbl* v2 = p2->vtbl;
        v2->SetMouseInputEnabled(p2, reinterpret_cast<GetVP>(self[0][0])(self), enabled);
        reinterpret_cast<InvFn>(self[0][0x240 / 8])(self, false, false);
        reinterpret_cast<RepFn>(self[0][0x28 / 8])(self);
    }
}

// @decomp va=0x1404ae780 size=137 status=cleaned symbol=Dragger__vfunc_111_vc
extern "C" DECOMP_NOINLINE void Dragger__vfunc_111_vc(Dragger_vc* self) {
    if (self->m_bEnabled284) {
        void* mem = reinterpret_cast<IKVSys_vc*>(&g_kvSys_vc)->Alloc(0x50);
        void* msg = mem ? KV_InitInt_472fb0_vc(mem, "ResizeColumnToContents", "column", self->m_nCol278) : nullptr;
        using GetParentFn = void* (__fastcall*)(void*);
        using PostFn = void (__fastcall*)(void*, void*, void*, float);
        void** v = self->vtbl;
        void* parent = reinterpret_cast<GetParentFn>(v[0x170 / 8])(self);
        reinterpret_cast<PostFn>(v[0x158 / 8])(self, parent, msg, 0.0f);
    }
}

// @decomp va=0x140506e50 size=124 status=cleaned symbol=TreeNode__vfunc_152_vc
extern "C" DECOMP_NOINLINE bool TreeNode__vfunc_152_vc(TreeNode_152_vc* self) {
    s32 cx, cy;
    g_WidgetInput_14D40B3B8->vtbl->GetCursorPos(g_WidgetInput_14D40B3B8, &cx, &cy);
    s32 px, py;
    IPanel_vc* p = g_PanelViewPanel_14D40B358;
    IPanel_vc::Vtbl* pv = p->vtbl;
    using GetVP = void* (__fastcall*)(void*);
    pv->GetPos(p, reinterpret_cast<GetVP>(self->vtbl[0])(self), &px, &py);
    cx -= px;
    cy -= py;
    if (cx < 20) {
        return false;
    }
    return *reinterpret_cast<bool*>(self->m_pExpanded30);
}

// @decomp va=0x14049e9e0 size=127 status=cleaned symbol=shared_vfunc_49e9e0_vc
extern "C" DECOMP_NOINLINE void shared_vfunc_49e9e0_vc(Panel280_vc* self, const char* name) {
    using StrFn = const char* (__fastcall*)(void*);
    IPanel_vc* p = g_PanelViewPanel_14D40B358;
    IPanel_vc::Vtbl* pv = p->vtbl;
    void*** child = static_cast<void***>(pv->FindChild(p, name, reinterpret_cast<StrFn>(self->vtbl[0x100 / 8])(self)));
    if (child) {
        using SetPtrFn = void (__fastcall*)(void*, void*);
        reinterpret_cast<SetPtrFn>(child[0][0x290 / 8])(child, self->m_pVal280);
        reinterpret_cast<SetPtrFn>(child[0][0x1B0 / 8])(child, self);
    }
}

// @decomp va=0x1404a7610 size=127 status=cleaned symbol=shared_vfunc_4a7610_vc
extern "C" DECOMP_NOINLINE void shared_vfunc_4a7610_vc(void*** self) {
    using BoolFn = bool (__fastcall*)(void*);
    using GetVP = void* (__fastcall*)(void*);
    using SetBoolFn = void (__fastcall*)(void*, bool);
    if (reinterpret_cast<BoolFn>(self[0][0x298 / 8])(self)) {
        return;
    }
    void* focus = g_WidgetInput_14D40B3B8->vtbl->GetFocus(g_WidgetInput_14D40B3B8);
    if (focus) {
        IPanel_vc* p = g_PanelViewPanel_14D40B358;
        IPanel_vc::Vtbl* pv = p->vtbl;
        if (pv->HasParent(p, focus, reinterpret_cast<GetVP>(self[0][0])(self))) {
            return;
        }
    }
    reinterpret_cast<SetBoolFn>(self[0][0x78 / 8])(self, false);
}

// @decomp va=0x140499a10 size=123 status=cleaned symbol=shared_vfunc_499a10_vc
extern "C" DECOMP_NOINLINE void shared_vfunc_499a10_vc(PanelVec464_vc* self, const char* name) {
    s32 idx = self->m_nIdx464;
    if (idx < 0) {
        return;
    }
    using StrFn = const char* (__fastcall*)(void*);
    IPanel_vc* p = g_PanelViewPanel_14D40B358;
    IPanel_vc::Vtbl* pv = p->vtbl;
    void* child = pv->FindChild(p, name, reinterpret_cast<StrFn>(self->vtbl[0x100 / 8])(self));
    PushVecPtr_1e97e0_vc(reinterpret_cast<u8*>(self) + (static_cast<s64>(self->m_nIdx464) + 0x1C) * 0x20, &child);
}

// @decomp va=0x1404c4c50 size=123 status=cleaned symbol=shared_vfunc_4c4c50_vc
extern "C" DECOMP_NOINLINE void shared_vfunc_4c4c50_vc(void*** self) {
    using BoolFn = bool (__fastcall*)(void*);
    using GetVP = void* (__fastcall*)(void*);
    if (reinterpret_cast<BoolFn>(self[0][0x200 / 8])(self)) {
        IInput_vc* inp = g_WidgetSurface_14D40B3B0;
        IInput_vc::Vtbl* iv = inp->vtbl;
        iv->SetModalSubTree(inp, reinterpret_cast<GetVP>(self[0][0])(self));
    } else {
        IPanel_vc* p = g_PanelViewPanel_14D40B358;
        IPanel_vc::Vtbl* pv = p->vtbl;
        pv->RequestFocus(p, reinterpret_cast<GetVP>(self[0][0])(self));
    }
}

// @decomp va=0x1404cda70 size=123 status=cleaned symbol=shared_vfunc_4cda70_vc
extern "C" DECOMP_NOINLINE void shared_vfunc_4cda70_vc(void*** self, void*** target, void* msg, float delay) {
    using GetVP = void* (__fastcall*)(void*);
    IPanel_vc* p = g_PanelViewMessages_14D40B3C0;
    IPanel_vc::Vtbl* pv = p->vtbl;
    void* srcVP = reinterpret_cast<GetVP>(self[0][0])(self);
    void* dstVP = reinterpret_cast<GetVP>(target[0][0])(target);
    pv->SendMsg(p, dstVP, msg, srcVP, delay);
}

// @decomp va=0x1404a78c0 size=107 status=cleaned symbol=shared_vfunc_4a78c0_vc
extern "C" DECOMP_NOINLINE void shared_vfunc_4a78c0_vc(
    Panel4a78c0_vc* self, void* a1, void* a2, void* a3, void* a4
) {
    using Fn = void (__fastcall*)(void*, void*, void*, void*, void*);
    reinterpret_cast<Fn>(self->m_pSub280[0][0x20 / 8])(self->m_pSub280, a1, a2, a3, a4);
    Call_4a06a0_vc(self);
    using InvFn = void (__fastcall*)(void*, bool, bool);
    reinterpret_cast<InvFn>(self->vtbl[0x240 / 8])(self, false, false);
    using GetPtr = void*** (__fastcall*)(void*);
    void*** obj = reinterpret_cast<GetPtr>(self->vtbl[0x818 / 8])(self);
    using GetChild = void*** (__fastcall*)(void*);
    void*** child = reinterpret_cast<GetChild>(obj[0][1])(obj);
    if (child) {
        using SetBool = void (__fastcall*)(void*, bool);
        reinterpret_cast<SetBool>(child[0][0x78 / 8])(child, false);
    }
}

// @decomp va=0x14049f8b0 size=101 status=cleaned symbol=shared_vfunc_49f8b0_vc
extern "C" DECOMP_NOINLINE void* shared_vfunc_49f8b0_vc(void*** self, s32 dir) {
    if (dir == 1) {
        using Fn = void* (__fastcall*)(void*, s32);
        return reinterpret_cast<Fn>(self[0][0x88 / 8])(self, 0);
    }
    if (dir == -1) {
        using Fn = void* (__fastcall*)(void*, s32);
        return reinterpret_cast<Fn>(self[0][0x80 / 8])(self, 0);
    }
    using GetVP = void* (__fastcall*)(void*);
    using Fn = void* (__fastcall*)(void*, void*, s32);
    return reinterpret_cast<Fn>(self[0][0x6A0 / 8])(self, reinterpret_cast<GetVP>(self[0][0])(self), 0);
}

// @decomp va=0x14049c9d0 size=75 status=cleaned symbol=CBuildModeNavCombo__vfunc_352_vc
extern "C" DECOMP_NOINLINE void CBuildModeNavCombo__vfunc_352_vc(NavCombo_vc* self, bool b, s32 val) {
    sub_1404fdde0_vc(self, b, val);
    NavMenu_vc* menu = self->m_pMenu770;
    menu->m_nVal378 = val;
    menu->m_bBit1 = b;
}

// @decomp va=0x1404ebd50 size=153 status=cleaned symbol=SectionedListPanel__vfunc_284_vc
extern "C" DECOMP_NOINLINE void SectionedListPanel__vfunc_284_vc(SecList284_vc* self, s32* outW, s32* outH) {
    using BoolFn = bool (__fastcall*)(void*);
    using GetVP = void* (__fastcall*)(void*);
    if (reinterpret_cast<BoolFn>(self->vtbl[0x2B8 / 8])(self)) {
        if (self->m_bDirty371) {
            SecList_4e8720_vc(self);
            self->m_bDirty371 = 0;
        }
        SecList_4e8b50_vc(self, &self->m_nTotalH358);
    }
    s32 w, h;
    IPanel284_vc* p = g_pPanel284_vc;
    IPanel284_vc::Vtbl* pv = p->vtbl;
    pv->GetSize(p, reinterpret_cast<GetVP>(self->vtbl[0])(self), &w, &h);
    *outW = w;
    *outH = self->m_nTotalH358;
}

// @decomp va=0x140494c80 size=134 status=cleaned symbol=BuildModeDialog__vfunc_314_vc
extern "C" DECOMP_NOINLINE void BuildModeDialog__vfunc_314_vc(BuildDialog314_vc* self) {
    using VoidFn = void (__fastcall*)(void*);
    using StrFn = const char* (__fastcall*)(void*);
    using SetStr = void (__fastcall*)(void*, const char*);
    using SetBool = void (__fastcall*)(void*, bool);
    void*** combo = self->m_pCombo3D0;
    reinterpret_cast<VoidFn>(combo[0][0x40 / 8])(combo);
    void*** combo2 = self->m_pCombo3D0;
    void** v = self->vtbl;
    const char* name = reinterpret_cast<StrFn>(combo2[0][0x18 / 8])(combo2);
    reinterpret_cast<SetStr>(v[0x998 / 8])(self, name);
    void* kv = self->m_pKV438;
    if (kv) {
        KV_Free_473210_vc(kv);
        g_kvSysFree_vc.vtbl->Free(&g_kvSysFree_vc, kv);
    }
    self->m_pKV438 = nullptr;
    reinterpret_cast<SetBool>(self->m_pSave3F8[0][0x1F0 / 8])(self->m_pSave3F8, true);
}

// @decomp va=0x1404ced10 size=68 status=cleaned symbol=CBoolProperty__SetData_vc
extern "C" DECOMP_NOINLINE void CBoolProperty__SetData_vc(
    void*, void* obj, void* kv, const PropDesc_vc* desc
) {
    const char* name;
    u8* ptr = desc->GetPtr(obj);
    name = desc->name;
    *ptr = (KV_GetInt_4748f0_vc(kv, name, 0) != 0);
}

// @decomp va=0x140531490 size=148 status=cleaned symbol=CBitmapFont__vfunc_5_vc
extern "C" DECOMP_NOINLINE void CBitmapFont__vfunc_5_vc(
    BitmapFont_vc* self, s32 ch, s32* outA, s32* outB, s32* outC
) {
    FontData_vc* fd = g_BitmapFonts_141F0AF88 + self->m_nFontIdxC50;
    s32 idx = fd->m_pPages->m_idx[ch];
    *outA = static_cast<s32>(static_cast<float>(fd->m_pGlyphs[idx].a) * self->m_flScaleC54);
    *outB = static_cast<s32>(static_cast<float>(fd->m_pGlyphs[idx].b) * self->m_flScaleC54);
    *outC = static_cast<s32>(static_cast<float>(fd->m_pGlyphs[idx].c) * self->m_flScaleC54);
}

// @decomp va=0x1404bbfe0 size=219 status=cleaned symbol=FrameSystemButton__vfunc_139_vc
extern "C" DECOMP_NOINLINE void FrameSystemButton__vfunc_139_vc(FrameSysBtn139_vc* self) {
    shared_vfunc_4981a0_vc(self);
    if ((self->m_flags480 & 1) && self->m_nIdx490 >= 0 && self->m_pImg488) {
        using GetVP = void* (__fastcall*)(void*);
        using GetSz = void (__fastcall*)(void*, s32*, s32*);
        using SetSz = void (__fastcall*)(void*, s32, s32);
        using SetPos = void (__fastcall*)(void*, s32, s32, s32);
        s32 w, h;
        IPanel139_vc* p = g_pPanel139_vc;
        IPanel139_vc::Vtbl* pv = p->vtbl;
        pv->GetSize(p, reinterpret_cast<GetVP>(self->vtbl[0])(self), &w, &h);
        s32 iw, ih;
        void*** img = self->m_pImg488;
        reinterpret_cast<GetSz>(img[0][0x10 / 8])(img, &iw, &ih);
        reinterpret_cast<SetSz>(img[0][0x20 / 8])(img, iw, ih);
        s32 iw2, ih2;
        reinterpret_cast<GetSz>(self->m_pImg488[0][0x10 / 8])(self->m_pImg488, &iw2, &ih2);
        reinterpret_cast<SetPos>(self->vtbl[0x858 / 8])(self, self->m_nIdx490, w - iw2 - 2, iw2);
    }
}

// @decomp va=0x1404a37a0 size=249 status=cleaned symbol=FrameSystemButton__vfunc_62_vc
extern "C" DECOMP_NOINLINE void FrameSystemButton__vfunc_62_vc(FrameSysBtn62_vc* self, bool enabled) {
    shared_vfunc_4c3f70_btn62_vc(self, enabled);
    using BoolFn = bool (__fastcall*)(void*);
    using SetImg = void (__fastcall*)(void*, s32, void*, s32);
    using SetCol = void (__fastcall*)(void*, Color_vc);
    using SetCol2 = void (__fastcall*)(void*, Color_vc, Color_vc);
    if (reinterpret_cast<BoolFn>(self->vtbl[0x1F8 / 8])(self)) {
        if (self->m_pEnImg4A0) {
            reinterpret_cast<SetImg>(self->vtbl[0x828 / 8])(self, 0, self->m_pEnImg4A0, 0);
        }
        reinterpret_cast<SetCol>(self->vtbl[0x210 / 8])(self, self->m_enCol4B0);
        reinterpret_cast<SetCol2>(self->vtbl[0x988 / 8])(self, self->m_enCol4B0, self->m_enCol4B0);
        reinterpret_cast<SetCol2>(self->vtbl[0x990 / 8])(self, self->m_enCol4B0, self->m_enCol4B0);
        reinterpret_cast<SetCol2>(self->vtbl[0x998 / 8])(self, self->m_enCol4B0, self->m_enCol4B0);
    } else {
        if (self->m_pDisImg4A8) {
            reinterpret_cast<SetImg>(self->vtbl[0x828 / 8])(self, 0, self->m_pDisImg4A8, 0);
        }
        reinterpret_cast<SetCol>(self->vtbl[0x210 / 8])(self, self->m_disCol4B4);
        reinterpret_cast<SetCol2>(self->vtbl[0x988 / 8])(self, self->m_disCol4B4, self->m_disCol4B4);
        reinterpret_cast<SetCol2>(self->vtbl[0x990 / 8])(self, self->m_disCol4B4, self->m_disCol4B4);
        reinterpret_cast<SetCol2>(self->vtbl[0x998 / 8])(self, self->m_disCol4B4, self->m_disCol4B4);
    }
}
} // namespace ag_u8

// --- Merged from vgui_ops_5.cpp ---
namespace ag_u9 {
// CWin32Surface font character metrics lookup (non-LTCG).


typedef uint8_t u8;
typedef int16_t s16;
typedef uint32_t u32;
typedef int32_t s32;
typedef uint64_t u64;

namespace AgW5fVguiWin32Surf {

struct VirtualObj {
    void** vtbl;
};

struct FontRange {
    s32 low;
    s32 high;
    VirtualObj* pFont;
}; // 0x10

struct FontInfo {
    FontRange* m_pRanges;
    uint8_t pad08[0x10];
    s32 m_nRanges;       // +0x18
    uint32_t pad1C;
    s32 m_nDefault;      // +0x20
    uint8_t pad24[0x0C];
}; // 0x30

extern "C" FontInfo* g_pFonts_w5f;

struct IKeyValuesSystemWS {
    void** vtbl;
    void* AllocKeyValuesMemory(s32 sz) {
        return reinterpret_cast<void* (*)(void*, s32)>(vtbl[0x08 / 8])(this, sz);
    }
    s32 GetSymbolForString(s32* p, const char* s, bool b) {
        return reinterpret_cast<s32 (*)(void*, s32*, const char*, bool)>(vtbl[0x50 / 8])(this, p, s, b);
    }
};

extern "C" {
    IKeyValuesSystemWS g_KeyValuesSystem_ws;
    void* g_pFileSystem_ws;
    void V_strncpy_11bd6d0_ws(char* dst, const char* src, size_t maxLen);
    bool KV_LoadFromFile_473670_ws(void* kv, void* fs, const char* fileName, const char* pathName, void* extra);
}

struct KeyValuesWS {
    u32 m_iKeyName;
    u32 pad04;
    void* m_sValue;
    void* m_wsValue;
    void* m_pPeer;
    u64 pad20;
    u8 m_iDataType;
    u8 m_bHasEscapeSequences;
    s16 m_iKeyNameCaseSensitive2;
    u32 pad2C;
    void* m_pSub;
    void* m_pNext;
    void* m_pChain;
    u64 pad48;

    FORCEINLINE KeyValuesWS(const char* name) {
        m_iKeyName &= 0xFF000000u;
        reinterpret_cast<u8*>(&m_iKeyName)[3] = 0;
        *reinterpret_cast<u32*>(&m_iDataType) = 0;
        m_pNext = nullptr;
        m_pSub = nullptr;
        m_pChain = nullptr;
        m_sValue = nullptr;
        m_wsValue = nullptr;
        m_pPeer = nullptr;
        s32 h = -1;
        s32 sym = g_KeyValuesSystem_ws.GetSymbolForString(&h, name, true);
        m_iKeyName = (m_iKeyName & 0xFF000000u) | static_cast<u32>(h & 0x00FFFFFF);
        reinterpret_cast<u8*>(&m_iKeyName)[3] = static_cast<u8>(sym);
        m_iKeyNameCaseSensitive2 = static_cast<s16>(sym >> 8);
    }

    FORCEINLINE static void* operator new(size_t sz) {
        return g_KeyValuesSystem_ws.AllocKeyValuesMemory(static_cast<s32>(sz));
    }
};

} // namespace AgW5fVguiWin32Surf

using namespace AgW5fVguiWin32Surf;

// @decomp va=0x1405186f0 size=156 status=cleaned symbol=CWin32Surface__vfunc_91_w5f
extern "C" DECOMP_NOINLINE void CWin32Surface__vfunc_91_w5f(void*, s32 font, s32 ch, s32* a, s32* b, s32* c) {
    FontInfo* info = &g_pFonts_w5f[font];
    for (s32 i = 0; i < info->m_nRanges; ++i) {
        if (ch >= info->m_pRanges[i].low && ch <= info->m_pRanges[i].high) {
            VirtualObj* sub = info->m_pRanges[i].pFont;
            if (sub) {
                reinterpret_cast<void (*)(VirtualObj*, s32, s32*, s32*, s32*)>(sub->vtbl[0x28 / 8])(sub, ch, a, b, c);
                return;
            }
            break;
        }
    }
    *c = 0;
    *a = 0;
    *b = g_pFonts_w5f[font].m_nDefault;
}

// @decomp va=0x1405127a0 size=296 status=cleaned symbol=CSystem__SetUserConfigFile_w5f
extern "C" DECOMP_NOINLINE void CSystem__SetUserConfigFile_w5f(u8* self, const char* fileName, const char* pathName) {
    if (!*reinterpret_cast<void**>(self + 0x38)) {
        *reinterpret_cast<void**>(self + 0x38) = new KeyValuesWS("UserConfigData");
    }
    V_strncpy_11bd6d0_ws(reinterpret_cast<char*>(self + 0x40), fileName, 259);
    V_strncpy_11bd6d0_ws(reinterpret_cast<char*>(self + 0x144), pathName, 259);
    (*reinterpret_cast<KeyValuesWS**>(self + 0x38))->m_bHasEscapeSequences = 1;
    KV_LoadFromFile_473670_ws(
        *reinterpret_cast<void**>(self + 0x38),
        g_pFileSystem_ws ? reinterpret_cast<u8*>(g_pFileSystem_ws) + 8 : nullptr,
        reinterpret_cast<const char*>(self + 0x40),
        reinterpret_cast<const char*>(self + 0x144),
        nullptr);
}
} // namespace ag_u9

// --- Merged from vgui_ops_6.cpp ---
namespace ag_u10 {
// VGUI container EnsureCapacity and element removal routines.

namespace
{
struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;
};

struct UtlMem2
{
    u8* data;
    s64 capacity;
    s64 growSize;
};

struct AssetRec28
{
    u8  pad_00[0x08];
    u8* data;
    s64 cap;
    s64 grow;
    s32 len;
    u32 pad24;
};
static_assert(sizeof(AssetRec28) == 0x28, "AssetRec28 size");

struct AssetList28
{
    AssetRec28* assets;
    s64         cap;
    s64         grow;
    s32         count;
};

extern "C"
{
    extern IMemAlloc* g_MemAlloc_14D40B538;
    IMemAlloc* CreateGlobalMemAlloc();
    void Error_140464C60(const char* fmt, ...);
}

static FORCEINLINE IMemAlloc* GetAlloc()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_MemAlloc_14D40B538;
}

static FORCEINLINE void PurgeMem(u8*& data, s64& cap, s64 grow)
{
    if (grow >= 0)
    {
        u8* p = data;
        if (p)
        {
            IMemAlloc* a = g_MemAlloc_14D40B538;
            if (!a)
            {
                a = CreateGlobalMemAlloc();
                p = data;
                _ReadWriteBarrier();
                g_MemAlloc_14D40B538 = a;
            }
            a->Free(p);
            data = nullptr;
        }
        cap = 0;
    }
}
} // namespace

// @decomp va=0x1404e19e0 size=169 symbol=CUtlMemory2_EnsureCapacity_1404E19E0 status=cleaned name=sub_1404e19e0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CUtlMemory2_EnsureCapacity_1404E19E0(UtlMem2* __restrict storage, s32 count)
{
    s64 n = static_cast<s64>(count);
    if (storage->capacity >= n)
        return;
    if (storage->growSize < 0)
        Error_140464C60("EnsureCapacity( %zd ) called for external buffer of size %zd.\n", n, storage->capacity);

    storage->capacity = n;
    if (storage->data)
    {
        storage->data = static_cast<u8*>(GetAlloc()->Realloc(storage->data, static_cast<size_t>(storage->capacity * 2)));
    }
    else
    {
        size_t bytes = static_cast<size_t>(storage->capacity * 2);
        storage->data = static_cast<u8*>(GetAlloc()->Alloc(bytes));
    }
}

// @decomp va=0x140489ee0 size=265 symbol=RemoveAsset28_140489EE0 status=cleaned name=sub_140489ee0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RemoveAsset28_140489EE0(AssetList28* self, s32 index)
{
    AssetRec28& asset = self->assets[index];
    asset.len = 0;
    PurgeMem(asset.data, asset.cap, asset.grow);
    PurgeMem(asset.data, asset.cap, asset.grow);

    s64 remaining = self->count - index - 1;
    if (remaining > 0)
        memmove(&self->assets[index], &self->assets[index + 1], remaining * sizeof(AssetRec28));
    --self->count;
}
} // namespace ag_u10

// --- Merged from vgui_ops_7.cpp ---
namespace ag_u11 {
// VGUI panel child layout propagation and SectionedListPanel scheme application.

namespace
{
struct Panel;
struct PanelManager
{
    struct Methods
    {
        void*  slots0[0x108 / 8];
        s32    (*GetChildCount)(PanelManager*, void*);
        void*  (*GetChild)(PanelManager*, void*, s32);
        void*  slots1[(0x270 - 0x118) / 8];
        Panel* (*Resolve)(PanelManager*, void*, void*);
    }* methods;
};

struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots0[(0x240 - 0x08) / 8];
        void  (*InvalidateLayout)(Panel*, bool, bool);
    }* methods;
    u8  pad_08[0xf8];
    u8  flags100; // +0x100
};

struct Color926 { u32 rgba; };
struct Scheme926
{
    struct Methods
    {
        void*       slot0;
        const char* (*GetResourceString)(Scheme926*, const char*);
        void*       (*GetBorder)(Scheme926*, const char*);
    }* methods;
};

struct SecEntry
{
    u8* panel; // +0x00
    u8  pad_08[0x04];
    s32 next;  // +0x0c
};
static_assert(sizeof(SecEntry) == 0x10, "SecEntry size");

struct SectionedListFixed
{
    struct Methods
    {
        void*     slots0[0x210 / 8];
        void      (*SetBgColor)(SectionedListFixed*, Color926);
        void*     slots1[(0x250 - 0x218) / 8];
        void      (*SetBorder)(SectionedListFixed*, void*);
        void*     slots2[(0x2E0 - 0x258) / 8];
        Color926* (*GetSchemeColor)(SectionedListFixed*, Color926*, const char*, Color926, Scheme926*);
    }* methods;
    u8        pad_08[0xdc];
    Color926  bgE4;     // +0xe4
    u8        pad_e8[0x1d0];
    SecEntry* sections; // +0x2b8
    u8        pad_2c0[0x10];
    s32       head2D0;  // +0x2d0
    u8        pad_2d4[0xbc];
    float     maxVel390;// +0x390
    u8        pad_394[0x0c];
    float     dead3A0;  // +0x3a0
    u8        pad_3a4;
    u8        flag3A5;  // +0x3a5
};

extern "C"
{
    extern PanelManager* g_PanelManager_14D40B358;
    extern u8            g_Module_167F4FAF0;

    void Panel_ApplyScheme_1404C98C0(SectionedListFixed* self, Scheme926* scheme);
}
} // namespace

// @decomp va=0x14049ee30 size=204 symbol=Panel_RepaintChildren_14049EE30 status=cleaned name=shared_vfunc_49ee30 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_RepaintChildren_14049EE30(Panel* panel)
{
    panel->methods->InvalidateLayout(panel, false, false);
    for (s32 i = 0; ; ++i)
    {
        PanelManager* mgr = g_PanelManager_14D40B358;
        s32 count = mgr ? mgr->methods->GetChildCount(mgr, panel->methods->Handle(panel)) : 0;
        if (i >= count)
            break;
        mgr = g_PanelManager_14D40B358;
        auto* methods = mgr->methods;
        void* handle = methods->GetChild(mgr, panel->methods->Handle(panel), i);
        Panel* child = methods->Resolve(mgr, handle, &g_Module_167F4FAF0);
        if (child && (child->flags100 & 0x0fu))
            child->methods->InvalidateLayout(child, false, false);
    }
}

// @decomp va=0x1404e9200 size=261 symbol=SectionedListPanel_ApplyScheme_1404E9200 status=cleaned name=vgui::SectionedListPanel::vfunc_94 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SectionedListPanel_ApplyScheme_1404E9200(SectionedListFixed* self, Scheme926* scheme)
{
    Panel_ApplyScheme_1404C98C0(self, scheme);
    Color926 c;
    self->methods->SetBgColor(self, *self->methods->GetSchemeColor(self, &c, "SectionedListPanel.BgColor", self->bgE4, scheme));
    self->methods->SetBorder(self, scheme->methods->GetBorder(scheme, "ButtonDepressedBorder"));
    for (s32 i = self->head2D0; i != -1; i = self->sections[i].next)
        self->sections[i].panel[0x38a] = self->flag3A5;
    self->dead3A0 = static_cast<float>(atof(scheme->methods->GetResourceString(scheme, "SectionedListPanel.JoystickDeadZone")));
    self->maxVel390 = static_cast<float>(atof(scheme->methods->GetResourceString(scheme, "SectionedListPanel.MaxScrollVel")));
}
} // namespace ag_u11

// --- Merged from vgui_ops_8.cpp ---
namespace ag_u12 {
// VGUI interface queries, formatting, panel/list helpers, and window visibility.

namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void* slots[8];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};

struct KeyValues
{
    u32        keyName;
    u32        reserved;
    void*      narrowValue;
    void*      wideValue;
    void*      data;
    u64        reserved2;
    u32        type;
    u32        reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64        reserved4;
};

struct Panel;
struct PanelManager
{
    struct Methods
    {
        void*  slots0[0x108 / 8];
        s32    (*GetChildCount)(PanelManager*, void*);
        void*  (*GetChild)(PanelManager*, void*, s32);
        void*  slots1[(0x270 - 0x118) / 8];
        Panel* (*Resolve)(PanelManager*, void*, void*);
    }* methods;
};

struct Panel
{
    struct Methods
    {
        void*       (*Handle)(Panel*);
        void*       slots0[(0xC0 - 0x08) / 8];
        const char* (*GetName)(Panel*);
        void*       slots1[(0x168 - 0xC8) / 8];
        void        (*DeletePanel)(Panel*);
        void*       slot_170;
        void*       (*GetParent)(Panel*);
    }* methods;
};

struct VGuiPost
{
    struct Methods
    {
        void* slots[0xB8 / 8];
        void  (*PostMessage)(VGuiPost*, void*, KeyValues*, void*, float);
    }* methods;
};

struct ColumnEntry
{
    Panel* panel;
    u8     pad_08[0x70];
};
static_assert(sizeof(ColumnEntry) == 0x78, "ColumnEntry size");

struct ListPanelCol
{
    u8           pad_00[0x288];
    ColumnEntry* cols;      // +0x288
    u8           pad_290[0x40];
    u8*          order;     // +0x2d0
    u8           pad_2d8[0x10];
    s32          colCount;  // +0x2e8
};

struct Tree16Node
{
    u8  pad_00[0x08];
    s32 item;
    u32 pad_0c;
};
static_assert(sizeof(Tree16Node) == 0x10, "Tree16Node size");

struct Tree16Links { u16 left; u16 right; };

struct Tree16
{
    bool        (*less)(const s32&, const s32&);
    Tree16Node* nodes;
    u8          pad_10[0x10];
    u16         root;
};

struct Win32Panel
{
    void** vtbl;
    void** GetWnd() { return reinterpret_cast<void** (*)(Win32Panel*)>(vtbl[0x10 / 8])(this); }
};

struct FlagObj
{
    void** vtbl;
    u8     pad[0x90];
    u32    d98;
    u8     pad2[0x4b];
    u8     bE7;
    bool   Check() { return reinterpret_cast<bool (*)(FlagObj*)>(vtbl[0x138 / 8])(this); }
};

extern "C"
{
    extern KeySystem     g_KeySystem_141F105C0;
    extern VGuiPost*     g_VGui_14D40B3C0;
    extern PanelManager* g_PanelManager_14D40B358;
    extern u8            g_Module_167F4FAF0;
    extern int (__stdcall* ShowWindow_141296C38)(void* hwnd, int cmd);

    u64*         COM_GetPrintMessageBuffer();
    s32          stdio_vsprintf_B(u64 opts, char* buf, size_t size, const char* fmt, void* locale, va_list ap);
    void         shared_vfunc_498650(Panel* self);
    void         SetUint64_140475240(KeyValues* kv, const char* key, void* val);
    Tree16Links* RBTree_Links_140481d30(Tree16*, u16);
}

static FORCEINLINE bool StrEqN(const char* a, const char* b, s64 n)
{
    do
    {
        u8 ca = static_cast<u8>(*a);
        --n;
        if (ca != static_cast<u8>(*b))
            return false;
        if (ca == 0)
            break;
        ++b;
        ++a;
    } while (n > 0);
    return true;
}

static FORCEINLINE bool IsFlagBit3(const FlagObj* o)
{
    return (o->d98 & 8u) != 0;
}
} // namespace

// @decomp va=0x140514cf0 size=121 symbol=CWin32Surface_QueryInterface_140514CF0 status=cleaned name=CWin32Surface::vfunc_3 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CWin32Surface_QueryInterface_140514CF0(u8* self, const char* name)
{
    if (StrEqN(name, "VGUI_Surface031", 16))
        return self;
    if (StrEqN(name, "SchemeSurface001", 17))
        return self ? (self + 8) : nullptr;
    return nullptr;
}

// @decomp va=0x140511ac0 size=91 symbol=Vgui_Snprintf_140511AC0 status=cleaned name=sub_140511ac0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE s32 Vgui_Snprintf_140511AC0(char* buf, size_t size, const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    const char* f = fmt;
    u64 opts = *COM_GetPrintMessageBuffer();
    s32 ret = stdio_vsprintf_B(opts | 1ULL, buf, size, f, nullptr, ap);
    va_end(ap);
    return ret < 0 ? -1 : ret;
}

// @decomp va=0x1404bbe90 size=268 symbol=FrameSystemButton_OnCursorEntered_1404BBE90 status=cleaned name=vgui::FrameSystemButton::vfunc_108 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void FrameSystemButton_OnCursorEntered_1404BBE90(Panel* item)
{
    shared_vfunc_498650(item);
    KeyValues* kv = static_cast<KeyValues*>(g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, sizeof(KeyValues)));
    if (kv)
    {
        kv->keyName &= 0xff000000u;
        reinterpret_cast<u8*>(&kv->keyName)[3] = 0;
        kv->type = 0;
        kv->sibling = nullptr;
        kv->child = nullptr;
        kv->chain = nullptr;
        kv->narrowValue = nullptr;
        kv->wideValue = nullptr;
        kv->data = nullptr;
        s32 folded = -1;
        s32 sym = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &folded, "CursorEnteredMenuButton", true);
        kv->keyName = (kv->keyName & 0xff000000u) | (folded & 0xffffff);
        reinterpret_cast<u8*>(&kv->keyName)[3] = static_cast<u8>(sym);
        reinterpret_cast<u16*>(&kv->type)[1] = static_cast<u16>(sym >> 8);
    }
    else
    {
        kv = nullptr;
    }
    SetUint64_140475240(kv, "VPanel", item->methods->Handle(item));
    VGuiPost* vgui = g_VGui_14D40B3C0;
    auto* methods = vgui->methods;
    methods->PostMessage(vgui, item->methods->GetParent(item), kv, nullptr, 0.0f);
}

// @decomp va=0x1404cc590 size=166 symbol=Panel_ClearChildren_1404CC590 status=cleaned name=shared_vfunc_4cc590 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_ClearChildren_1404CC590(Panel* panel)
{
    panel->methods->DeletePanel(panel);
    for (s32 i = 0; ; ++i)
    {
        PanelManager* mgr = g_PanelManager_14D40B358;
        s32 count = mgr ? mgr->methods->GetChildCount(mgr, panel->methods->Handle(panel)) : 0;
        if (i >= count)
            break;
        mgr = g_PanelManager_14D40B358;
        auto* methods = mgr->methods;
        void* handle = methods->GetChild(mgr, panel->methods->Handle(panel), i);
        Panel* child = methods->Resolve(mgr, handle, &g_Module_167F4FAF0);
        child->methods->DeletePanel(child);
    }
}

// @decomp va=0x1404b0a30 size=283 symbol=ListPanel_FindColumnByName_1404B0A30 status=cleaned name=vgui::ListPanel::vfunc_242 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE s32 ListPanel_FindColumnByName_1404B0A30(const ListPanelCol* self, const char* name)
{
    for (s32 i = 0; i < self->colCount; ++i)
    {
        Panel* col = self->cols[self->order[i]].panel;
        if (!V_stricmp_Unrolled(name, col->methods->GetName(col)))
            return i;
    }
    return -1;
}

// @decomp va=0x140480ff0 size=167 symbol=RBTree_FindItem_140480FF0 status=cleaned name=sub_140480ff0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u16 RBTree_FindItem_140480FF0(Tree16* self, const s32& key)
{
    u16 i = self->root;
    while (i != 0xffffu)
    {
        if (self->less(key, self->nodes[i].item))
            i = RBTree_Links_140481d30(self, i)->left;
        else if (self->less(self->nodes[i].item, key))
            i = RBTree_Links_140481d30(self, i)->right;
        else
            break;
    }
    return i;
}

// @decomp va=0x1405171c0 size=78 symbol=CWin32Surface_ShowPanel_1405171C0 status=cleaned name=CWin32Surface::vfunc_59 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CWin32Surface_ShowPanel_1405171C0(void* /*self*/, Win32Panel* panel, bool minimized)
{
    if (panel->GetWnd())
    {
        if (minimized)
            ShowWindow_141296C38(*panel->GetWnd(), 6);
        else
            ShowWindow_141296C38(*panel->GetWnd(), 1);
    }
}

// @decomp va=0x1404c4920 size=60 symbol=Vgui_CheckBit3AndFF_1404C4920 status=cleaned name=shared_vfunc_4c4920 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool Vgui_CheckBit3AndFF_1404C4920(FlagObj* self)
{
    return self->Check() && IsFlagBit3(self) && self->bE7 == 0xffu;
}

// @decomp va=0x14053d7d0 symbol=MatSystemSurface_QueryInterface status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* MatSystemSurface_QueryInterface(byte* self, const char* name)
{
    if (StrEqN(name, "MatSystemSurface006", 20))
        return self;
    if (StrEqN(name, "VGUI_Surface031", 16))
        return self;
    if (StrEqN(name, "SchemeSurface001", 17))
        return self ? self + 8 : nullptr;
    return nullptr;
}

namespace
{
struct Scheme
{
    struct Methods
    {
        void* pad00[7];
        const char* (*GetPath)(Scheme*);
    }* methods;
};
struct SchemeManager
{
    byte pad00[0x8];
    Scheme** schemes;
    byte pad10[0x10];
    int count;
};
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);
}

// @decomp va=0x140523100 symbol=SchemeManager_FindByPath status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int SchemeManager_FindByPath(SchemeManager* self, const char* name)
{
    char path[260];
    Copy_1411BD6D0(path, name, sizeof(path));
    path[sizeof(path) - 1] = 0;
    for (char* p = path; *p; ++p)
    {
        if (*p == '/' || *p == '\\')
            *p = '\\';
    }
    for (int i = 1; i < self->count; ++i)
    {
        Scheme* scheme = self->schemes[i];
        if (!V_stricmp_Unrolled(scheme->methods->GetPath(scheme), path))
            return i;
    }
    return 0;
}


namespace SiblingLookup
{
using namespace PanelLookup;
struct Control
{
    struct Methods
    {
        void* pad00[47];
        void* (*GetParent)(Control*);
    }* methods;
};

// @decomp va=0x1404c4e20 symbol=Control_FindSiblingByName status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE PanelLookup::Panel* Control_FindSiblingByName(Control* self, const char* name)
{
    if (!self->methods->GetParent(self))
        return nullptr;
    PanelSystem* system = g_PanelSystem_14D40B358;
    auto* methods = system->methods;
    int count = methods->GetChildCount(system, self->methods->GetParent(self));
    for (int index = 0; index < count; ++index)
    {
        system = g_PanelSystem_14D40B358;
        methods = system->methods;
        auto child = methods->GetChild(system, self->methods->GetParent(self), index);
        system = g_PanelSystem_14D40B358;
        PanelLookup::Panel* panel = system->methods->GetPanel(system, child, g_ModuleName_167F4FAF0);
        if (!V_stricmp_Unrolled(panel->methods->GetName(panel), name))
            return panel;
    }
    return nullptr;
}
}

} // namespace ag_u12

// --- Merged from vgui_ops_9.cpp ---
namespace ag_u13 {
// VGui UtlLinkedList<Elem78, u8>::Unlink.

namespace VguiLLW5J
{
struct LLNode78 { u8 data[0x70]; u8 prev; u8 next; u8 pad[6]; };
static_assert(sizeof(LLNode78) == 0x78, "LLNode78");

struct UtlLL78
{
    LLNode78* m_pMemory;
    u8        m_nAlloc;
    u8        pad09[0x0f];
    u8        m_Head;
    u8        m_Tail;
    u8        m_FirstFree;
    u8        m_NumElems;
    u8        pad1c;
    u8        m_LastAlloc;

    FORCEINLINE bool IsInMemory(u8 elem) const { return m_pMemory[elem].prev != elem; }
    FORCEINLINE bool IsValidIndex(u8 elem) const { return elem < m_nAlloc && elem <= m_LastAlloc && IsInMemory(elem); }
};

// @decomp va=0x1404b6d30 size=123 symbol=UtlLL78_Unlink_1404B6D30 status=cleaned name=sub_1404b6d30 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void UtlLL78_Unlink_1404B6D30(UtlLL78* self, u8 elem)
{
    if (self->IsValidIndex(elem))
    {
        LLNode78* n = &self->m_pMemory[elem];
        if (n->prev != 0xFF)
            self->m_pMemory[n->prev].next = n->next;
        else
            self->m_Head = n->next;
        if (n->next != 0xFF)
            self->m_pMemory[n->next].prev = n->prev;
        else
            self->m_Tail = n->prev;
        n->next = elem;
        n->prev = elem;
        --self->m_NumElems;
    }
}
} // namespace VguiLLW5J
} // namespace ag_u13
