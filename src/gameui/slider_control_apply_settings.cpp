#include "tier0/pointer_bits.h"
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace BaseModUI_Slider
{
struct KeyValues
{
    u8 pad00[0x08];
    const char* strValue;   // +0x08
    const wchar_t* wstrVal; // +0x10
    s32 iValue;             // +0x18
    u8 pad1c[0x0c];
    s8 dataType;            // +0x28
};

struct Panel
{
    void** vtbl;
    u64 GetVPanel()
    {
        typedef u64 (*Fn)(Panel*);
        return (*(Fn*)((u8*)vtbl + 0x00))(this);
    }
    void Invalidate()
    {
        typedef void (*Fn)(Panel*);
        (*(Fn*)((u8*)vtbl + 0x28))(this);
    }
    const char* GetName()
    {
        typedef const char* (*Fn)(Panel*);
        return (*(Fn*)((u8*)vtbl + 0xc0))(this);
    }
    s32 GetVClass()
    {
        typedef s32 (*Fn)(Panel*);
        return (*(Fn*)((u8*)vtbl + 0xd0))(this);
    }
    void SetVisible(bool v)
    {
        typedef void (*Fn)(Panel*, bool);
        (*(Fn*)((u8*)vtbl + 0x130))(this, v);
    }
    void SetEnabled(bool v)
    {
        typedef void (*Fn)(Panel*, bool);
        (*(Fn*)((u8*)vtbl + 0x1f0))(this, v);
    }
    bool IsEnabled()
    {
        typedef bool (*Fn)(Panel*);
        return (*(Fn*)((u8*)vtbl + 0x1f8))(this);
    }
    void InvalidateLayout(bool now, bool reload)
    {
        typedef void (*Fn)(Panel*, bool, bool);
        (*(Fn*)((u8*)vtbl + 0x240))(this, now, reload);
    }
    void ApplySettings(KeyValues* kv)
    {
        typedef void (*Fn)(Panel*, KeyValues*);
        (*(Fn*)((u8*)vtbl + 0x30))(this, kv);
    }
    bool IsDropButton()
    {
        typedef bool (*Fn)(Panel*);
        return (*(Fn*)((u8*)vtbl + 0x658))(this);
    }
    void LoadControlSettings(const char* path, const char* pathID, KeyValues* kv, void* unk)
    {
        typedef void (*Fn)(Panel*, const char*, const char*, KeyValues*, void*);
        (*(Fn*)((u8*)vtbl + 0x778))(this, path, pathID, kv, unk);
    }
    void SetFont(s32 font)
    {
        typedef void (*Fn)(Panel*, s32);
        (*(Fn*)((u8*)vtbl + 0x7f0))(this, font);
    }
    void SetHotkey(u16 key)
    {
        typedef void (*Fn)(Panel*, u16);
        (*(Fn*)((u8*)vtbl + 0x800))(this, key);
    }
    void SetTextW(const wchar_t* text)
    {
        typedef void (*Fn)(Panel*, const wchar_t*);
        (*(Fn*)((u8*)vtbl + 0x880))(this, text);
    }
    wchar_t GetHotkey()
    {
        typedef wchar_t (*Fn)(Panel*);
        return (*(Fn*)((u8*)vtbl + 0x888))(this);
    }
};

struct LabelPanel : Panel
{
    u8 pad08[0x280];
    void* m_pTextImage;   // +0x288
    u8 pad290[0x69];
    u8 m_bFlag2F9;        // +0x2f9
    u8 m_bFlag2FA;        // +0x2fa
    u8 m_bFlag2FB;        // +0x2fb
    u8 m_bFlag2FC;        // +0x2fc
};

struct SliderControl : Panel
{
    u8 pad08[0x278];
    Panel* m_pOverlay;          // +0x280
    u8 pad288[0x50];
    Panel* m_pDefaultMark;      // +0x2d8
    Panel* m_pDropButton;       // +0x2e0
    Panel* m_pLabel;            // +0x2e8
    Panel* m_pProgressBar;      // +0x2f0
    u8 pad2f8[0x18];
    bool m_bInverseFill;        // +0x310
    u8 pad311[0x03];
    s32 m_bShowLabel;           // +0x314
    float m_flMinValue;         // +0x318
    float m_flMaxValue;         // +0x31c
    float m_flCurValue;         // +0x320
    float m_flStepSize;         // +0x324
    bool m_bClampToStep;        // +0x328
    u8 pad329[0x37];
    u8 m_bGamemodeIdx;          // +0x360
};

struct IVGuiPanelVtbl
{
    void* pad00[3];
    void (*GetPos)(struct IVGuiPanel*, u64, int*, int*);      // +0x18
    void* pad20[7];
    void (*SetSize)(struct IVGuiPanel*, u64, int, int);       // +0x58
    void (*GetSize)(struct IVGuiPanel*, u64, int*, int*);     // +0x60
    void* pad68[20];
    s32 (*GetChildCount)(struct IVGuiPanel*, u64);            // +0x108
    u64 (*GetChild)(struct IVGuiPanel*, u64, s32);            // +0x110
    void* pad118[22];
    void (*SetMouseInput)(struct IVGuiPanel*, u64, s32);      // +0x1c8
    void* pad1d0[20];
    Panel* (*Cast)(struct IVGuiPanel*, u64, void*);           // +0x270
};

struct IVGuiPanel
{
    IVGuiPanelVtbl* vtbl;
};

struct IScheme
{
    void** vtbl;
    s32 GetFont(const char* name, bool proportional)
    {
        typedef s32 (*Fn)(IScheme*, const char*, bool);
        return (*(Fn*)((u8*)vtbl + 0x18))(this, name, proportional);
    }
};

struct ISchemeManager
{
    void** vtbl;
    IScheme* GetIScheme(s32 h)
    {
        typedef IScheme* (*Fn)(ISchemeManager*, s32);
        return (*(Fn*)((u8*)vtbl + 0x48))(this, h);
    }
};

struct ILocalize
{
    void** vtbl;
    const wchar_t* Find(const char* token)
    {
        typedef const wchar_t* (*Fn)(ILocalize*, const char*);
        return (*(Fn*)((u8*)vtbl + 0x58))(this, token);
    }
};

struct ScriptObj
{
    void* ptr;
    u64 pad;
};

struct EntitySlot
{
    void* entity;
    u8 pad08[0x20];
}; // size 0x28

extern "C" {
    s32 Compare_140466D30(const char* a, const char* b);
    KeyValues* KV_FindKey_1404744E0(KeyValues* kv, const char* name, bool create);
    float KV_GetFloat_140474A20(KeyValues* kv, const char* name, float def);
    const char* KV_GetString_140474AE0(KeyValues* kv, const char* name, const char* def);
    void Panel_SetBounds_1404C3930(Panel* p, int x, int y, int w, int h);
    void EditablePanel_ApplySettings_1404CA510(Panel* p, KeyValues* kv);
    void TextImage_SetText_1404FEE10(void* img, const char* text, s32 a, s32 b);
    void ScriptObj_SetText_14071C3C0(void* obj, const char* text);
    bool Handle_IsValid_140937EF0(void* handle, Panel* panel);
    void Slider_SetValue_14094DD90(SliderControl* s, float val, bool force);
    void Slider_SetPlaylistVar_14094DFF0(SliderControl* s, const char* name);
    void Slider_SetConCommand_14094E0B0(SliderControl* s, const char* cmd);
    void Slider_SetConCommandDefault_14094E1A0(SliderControl* s, const char* cmd);
    void Slider_UpdateVisuals_14094E240(SliderControl* s);
    s32 V_wtoi_1411ADD54(const wchar_t* s);
    s32 V_atoi_1411ADD80(const char* s);

    extern IVGuiPanel* g_pVGui_14D40B358;
    extern ISchemeManager* g_pSchemeMgr_14D40B3A8;
    extern ILocalize* g_pLocalize_14D40B388;
    extern u8 g_FrameTag_167F4FAF0;
    extern EntitySlot g_EntList_1646E4688[];
    extern void* (*g_ScriptGetMember_14D4109F0)(ScriptObj*, const char*, s32, bool);
    Panel* DynamicCast_14119FA5C(Panel*, int, u8*, u8*, int);
    extern u8 g_TypePanel_1428825B0;
    extern u8 g_TypeLabel_142883478;
}

static FORCEINLINE int ChildCount(Panel* self)
{
    IVGuiPanel* m = g_pVGui_14D40B358;
    if (m)
    {
        IVGuiPanelVtbl* t = m->vtbl;
        return t->GetChildCount(m, self->GetVPanel());
    }
    return 0;
}

static FORCEINLINE Panel* Child(Panel* self, int i)
{
    IVGuiPanel* m = g_pVGui_14D40B358;
    IVGuiPanelVtbl* t = m->vtbl;
    u64 child = t->GetChild(m, self->GetVPanel(), i);
    return t->Cast(m, child, &g_FrameTag_167F4FAF0);
}

static FORCEINLINE Panel* FindChildByName_L1(Panel* self, const char* name, IVGuiPanel*& m)
{
    for (int i = 0; ; ++i)
    {
        m = g_pVGui_14D40B358;
        int n;
        if (m)
        {
            IVGuiPanelVtbl* t = m->vtbl;
            n = t->GetChildCount(m, self->GetVPanel());
            m = g_pVGui_14D40B358;
        }
        else
        {
            n = 0;
        }
        if (i >= n)
            return nullptr;
        IVGuiPanelVtbl* t = m->vtbl;
        u64 child = t->GetChild(m, self->GetVPanel(), i);
        Panel* p = t->Cast(m, child, &g_FrameTag_167F4FAF0);
        if (p && Compare_140466D30(p->GetName(), name) == 0)
        {
            m = g_pVGui_14D40B358;
            return p;
        }
    }
}
static FORCEINLINE Panel* FindChildByName_LN(Panel* self, const char* name, IVGuiPanel*& m, bool hasNext)
{
    for (int i = 0; ; ++i)
    {
        int n;
        if (m)
        {
            IVGuiPanelVtbl* t = m->vtbl;
            n = t->GetChildCount(m, self->GetVPanel());
            m = g_pVGui_14D40B358;
        }
        else
        {
            n = 0;
        }
        if (i >= n)
            return nullptr;
        IVGuiPanelVtbl* t = m->vtbl;
        u64 child = t->GetChild(m, self->GetVPanel(), i);
        Panel* p = t->Cast(m, child, &g_FrameTag_167F4FAF0);
        if (p && Compare_140466D30(p->GetName(), name) == 0)
        {
            if (hasNext)
                m = g_pVGui_14D40B358;
            return p;
        }
        m = g_pVGui_14D40B358;
    }
}

static FORCEINLINE void GetPanelPos(Panel* p, int& x, int& y)
{
    IVGuiPanel* m = g_pVGui_14D40B358;
    IVGuiPanelVtbl* t = m->vtbl;
    t->GetPos(m, p->GetVPanel(), &x, &y);
}

static FORCEINLINE void GetPanelSize(Panel* p, int& w, int& h)
{
    IVGuiPanel* m = g_pVGui_14D40B358;
    IVGuiPanelVtbl* t = m->vtbl;
    t->GetSize(m, p->GetVPanel(), &w, &h);
}

static FORCEINLINE void SetPanelSize(Panel* p, int w, int h)
{
    IVGuiPanel* m = g_pVGui_14D40B358;
    IVGuiPanelVtbl* t = m->vtbl;
    t->SetSize(m, p->GetVPanel(), w, h);
}

static FORCEINLINE s32 KVGetInt(KeyValues* kv, const char* name, s32 defVal = 0)
{
    KeyValues* k = KV_FindKey_1404744E0(kv, name, false);
    if (k)
    {
        switch (k->dataType)
        {
        case 1:
            return V_atoi_1411ADD80(k->strValue);
        case 3:
            return static_cast<s32>(*reinterpret_cast<float*>(&k->iValue));
        case 5:
            return V_wtoi_1411ADD54(k->wstrVal);
        case 7:
            return 0;
        default:
            return k->iValue;
        }
    }
    return defVal;
}

} // namespace BaseModUI_Slider

using namespace BaseModUI_Slider;

// @decomp va=0x14094e570 symbol=SliderControl_ApplySettings_14094E570 status=cleaned name=BaseModUI::SliderControl::vfunc_95 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void SliderControl_ApplySettings_14094E570(SliderControl* self, KeyValues* kv)
{
    self->LoadControlSettings("Resource/UI/BaseModUI/SliderControl.res", nullptr, nullptr, nullptr);
    {
        IVGuiPanel* m = g_pVGui_14D40B358;
        IVGuiPanelVtbl* t = m->vtbl;
        t->SetMouseInput(m, self->GetVPanel(), 5);
    }
    EditablePanel_ApplySettings_1404CA510(self, kv);
    self->m_pOverlay->ApplySettings(kv);

    IVGuiPanel* m_cur = nullptr;
    self->m_pDefaultMark = FindChildByName_L1(self, "BtnDropButton", m_cur);
    self->m_pDropButton = FindChildByName_LN(self, "LblSliderText", m_cur, true);
    self->m_pLabel = FindChildByName_LN(self, "PrgValue", m_cur, true);
    self->m_pProgressBar = FindChildByName_LN(self, "PnlDefaultMark", m_cur, false);

    self->m_bInverseFill = KVGetInt(kv, "inverseFill") == 1;
    self->m_bClampToStep = KVGetInt(kv, "isValueClampedToStepSize") == 1;
    self->m_flStepSize = KV_GetFloat_140474A20(kv, "stepSize", 1.0f);
    self->m_flMinValue = KV_GetFloat_140474A20(kv, "minValue", 0.0f);
    Slider_SetValue_14094DD90(self, self->m_flCurValue, true);
    self->m_flMaxValue = KV_GetFloat_140474A20(kv, "maxValue", 100.0f);
    Slider_SetValue_14094DD90(self, self->m_flCurValue, true);

    Slider_SetPlaylistVar_14094DFF0(self, KV_GetString_140474AE0(kv, "playlistVarName", nullptr));
    self->m_bGamemodeIdx = static_cast<u8>(KVGetInt(kv, "gamemodeIdx"));
    Slider_SetConCommand_14094E0B0(self, KV_GetString_140474AE0(kv, "conCommand", nullptr));
    Slider_SetConCommandDefault_14094E1A0(self, KV_GetString_140474AE0(kv, "conCommandDefault", nullptr));

    int showLabel = KVGetInt(kv, "showLabel");
    self->m_bShowLabel = showLabel;

    Panel* btn = self->m_pDropButton;
    if (btn)
    {
        void** vt = btn->vtbl;
        if (!showLabel)
            (*(void (**)(Panel*, bool))((u8*)vt + 0x130))(btn, false);
        else
            (*(void (**)(Panel*, bool))((u8*)vt + 0x130))(btn, true);
        if (self->m_pDropButton->IsDropButton())
        {
            Panel* drop = self->m_pDropButton;
            u32* pHandle = reinterpret_cast<u32*>(reinterpret_cast<u8*>(drop) + 0x280);
            if (Handle_IsValid_140937EF0(pHandle, drop))
            {
                u32 h = *pHandle;
                if (h != ~0u)
                {
                    void* ent = g_EntList_1646E4688[h & 0xfff].entity;
                    if (ent)
                    {
                        ScriptObj so = { ent, 0 };
                        void* mem = g_ScriptGetMember_14D4109F0(&so, "buttonText", 0, true);
                        if (mem)
                            ScriptObj_SetText_14071C3C0(mem, "");
                    }
                }
            }
        }
        else
        {
            ISchemeManager* sm = g_pSchemeMgr_14D40B3A8;
            void** smvt = sm->vtbl;
            IScheme* scheme = reinterpret_cast<IScheme* (*)(ISchemeManager*, s32)>(smvt[0x48 / 8])(sm, self->GetVClass());
            if (scheme)
            {
                const char* fontName = KV_GetString_140474AE0(kv, "font", nullptr);
                if (fontName)
                {
                    s32 font = scheme->GetFont(fontName, true);
                    if (font)
                    {
                        Panel* lbl = static_cast<Panel*>(
                            DynamicCast_14119FA5C(self->m_pDropButton, 0, &g_TypePanel_1428825B0, &g_TypeLabel_142883478, 0));
                        lbl->SetFont(font);
                    }
                }
            }
            const char* text = KV_GetString_140474AE0(kv, "labelText", "");
            LabelPanel* lbl = static_cast<LabelPanel*>(
                DynamicCast_14119FA5C(self->m_pDropButton, 0, &g_TypePanel_1428825B0, &g_TypeLabel_142883478, 0));
            TextImage_SetText_1404FEE10(lbl->m_pTextImage, text, 0, 0);
            void** lvt = PointerOps::ThroughCarry(lbl->vtbl);
            u16 index;
            if (*text == '#')
            {
                const wchar_t* translated = g_pLocalize_14D40B388->Find(text);
                index = reinterpret_cast<u16 (*)(Panel*, const wchar_t*)>(lvt[0x880 / 8])(lbl, translated);
            }
            else
                index = reinterpret_cast<u16 (*)(Panel*, const char*)>(lvt[0x888 / 8])(lbl, text);
            reinterpret_cast<void (*)(Panel*, u16)>(lvt[0x800 / 8])(lbl, index);
            lbl->m_bFlag2FA = lbl->m_bFlag2F9;
            lbl->m_bFlag2FC = lbl->m_bFlag2FB;
            lbl->InvalidateLayout(false, false);
            lbl->Invalidate();

            int sw, sh;
            GetPanelSize(self, sw, sh);
            int bw, bh;
            Panel* drop = self->m_pDropButton;
            IVGuiPanel* m = g_pVGui_14D40B358;
            IVGuiPanelVtbl* t = m->vtbl;
            int hCopy = sh;
            t->GetSize(m, drop->GetVPanel(), &bw, &bh);
            int wCopy = bw;
            t = m->vtbl;
            t->SetSize(m, drop->GetVPanel(), wCopy, hCopy);
        }
        {
            void** dvt = self->m_pDropButton->vtbl;
            reinterpret_cast<void (*)(Panel*, bool)>(dvt[0x1f0 / 8])(self->m_pDropButton, self->IsEnabled());
        }
    }

    if (self->m_pDefaultMark)
    {
        int x, y;
        int dw, dh;
        int w, h;
        GetPanelPos(self, x, y);
        GetPanelSize(self, w, h);
        GetPanelSize(self->m_pDefaultMark, dw, dh);
        Panel_SetBounds_1404C3930(self, x, y - (dh - h) / 2, w, dh);
    }

    Slider_UpdateVisuals_14094E240(self);
}
