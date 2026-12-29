// VGUI control methods: BuildModeNavCombo, CaptionGripPanel, Frame,
// FrameSystemButton, ListViewPanel, RadioButton, RotatingProgressBar,
// ScalableImagePanel, ScrollBar, SectionedListPanel, and Slider.

#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "tier0/platform.h"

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
