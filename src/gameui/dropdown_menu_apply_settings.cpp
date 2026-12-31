// @decomp-flags /d2SSAOptimizer-
#include <intrin.h>
#include "tier0/pointer_bits.h"
#include "tier0/platform.h"

namespace BaseModUI_DropDown
{

struct KeyValues
{
    u8 pad0[0x8];
    const char* strValue;    // 0x08
    const wchar_t* wstrVal;  // 0x10
    s32 iValue;              // 0x18
    u8 pad1c[0xc];
    s8 dataType;             // 0x28
};

struct IVGuiPanel;

struct IVGuiPanelVtbl
{
    u8 pad00[0x18];
    void (*GetPos)(IVGuiPanel*, u64, s32*, s32*);                  // 0x018
    u8 pad20[0x40];
    void (*GetSize)(IVGuiPanel*, u64, s32*, s32*);                 // 0x060
    u8 pad68[0xa0];
    s32 (*GetChildCount)(IVGuiPanel*, u64);                        // 0x108
    u64 (*GetChild)(IVGuiPanel*, u64, s32);                        // 0x110
    u8 pad118[0x158];
    struct Panel* (*Cast)(IVGuiPanel*, u64, const char*);          // 0x270
};

struct IVGuiPanel
{
    IVGuiPanelVtbl* vtbl;
};

struct BuildGroup
{
    void** vtbl;
    FORCEINLINE void ApplySettings(KeyValues* kv)
    {
        reinterpret_cast<void (*)(BuildGroup*, KeyValues*)>(vtbl[6])(this, kv);
    }
};

struct Panel
{
    void** vtbl;

    FORCEINLINE u64 GetVPanel()
    {
        return reinterpret_cast<u64 (*)(Panel*)>(vtbl[0])(this);
    }
    FORCEINLINE const char* GetName()
    {
        return reinterpret_cast<const char* (*)(Panel*)>(vtbl[0xc0 / 8])(this);
    }
    FORCEINLINE bool HasFocus()
    {
        return reinterpret_cast<bool (*)(Panel*)>(vtbl[0x230 / 8])(this);
    }
    FORCEINLINE void RequestFocus()
    {
        reinterpret_cast<void (*)(Panel*)>(vtbl[0x5e0 / 8])(this);
    }
    FORCEINLINE void SetCommand(const char* cmd)
    {
        reinterpret_cast<void (*)(Panel*, const char*)>(vtbl[0x9e0 / 8])(this, cmd);
    }
};

struct DropDownMenu : Panel
{
    u8 pad008[0x280 - 8];
    BuildGroup* m_pOverlay;          // 0x280
    u8 pad288[0x2d8 - 0x288];
    Panel* m_pDropButton;            // 0x2d8
    Panel* m_pBackground;            // 0x2e0
    Panel* m_pFlyout;                // 0x2e8
    u8 pad2f0[0x3f5 - 0x2f0];
    bool m_bNoBlindNavigation;       // 0x3f5
};

extern "C" IVGuiPanel* g_PanelSurface_14D40B358;
extern "C" const char g_ClientModule_167F4FAF0[];
extern "C" const u8 g_PanelType_1428825B0[];
extern "C" const u8 g_ButtonType_14288DC98[];
extern "C" const u8 g_FlyoutType_14288DDB8[];
extern "C" Panel* DynamicCast_14119FA5C(Panel*, int, const void*, const void*, int);
extern "C" void Panel_ApplySettings_1404CA510(Panel*, KeyValues*);
extern "C" int CompareNames_140466D30(const char*, const char*);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" int ParseInt_1411ADD80(const char*);
extern "C" int ParseWideInt_1411ADD54(const wchar_t*);
extern "C" Panel* FindCommandTarget_1404C4E20(Panel*, const char*);
extern "C" void Panel_SetBounds_1404C3930(Panel*, int, int, int, int);

static FORCEINLINE Panel* FindChildByName_L1(Panel* self, const char* name)
{
    for (int i = 0; ; ++i)
    {
        IVGuiPanel* m = g_PanelSurface_14D40B358;
        int n;
        if (m)
        {
            IVGuiPanelVtbl* t = m->vtbl;
            n = t->GetChildCount(m, self->GetVPanel());
            m = g_PanelSurface_14D40B358;
        }
        else
        {
            n = 0;
        }
        if (i >= n)
            return nullptr;
        IVGuiPanelVtbl* t = m->vtbl;
        u64 child = t->GetChild(m, self->GetVPanel(), i);
        Panel* p = t->Cast(m, child, g_ClientModule_167F4FAF0);
        if (p && CompareNames_140466D30(p->GetName(), name) == 0)
            return p;
    }
}

static FORCEINLINE Panel* FindChildByName_LN(Panel* self, const char* name, IVGuiPanel*& m)
{
    for (int i = 0; ; ++i)
    {
        m = g_PanelSurface_14D40B358;
        int n;
        if (m)
        {
            IVGuiPanelVtbl* t = m->vtbl;
            n = t->GetChildCount(m, self->GetVPanel());
            m = g_PanelSurface_14D40B358;
        }
        else
        {
            n = 0;
        }
        if (i >= n)
            return nullptr;
        IVGuiPanelVtbl* t = m->vtbl;
        u64 child = t->GetChild(m, self->GetVPanel(), i);
        Panel* p = t->Cast(m, child, g_ClientModule_167F4FAF0);
        if (p && CompareNames_140466D30(p->GetName(), name) == 0)
        {
            m = g_PanelSurface_14D40B358;
            return p;
        }
    }
}

static FORCEINLINE void GetPanelPos(Panel* p, int& x, int& y)
{
    IVGuiPanel* m = g_PanelSurface_14D40B358;
    IVGuiPanelVtbl* t = m->vtbl;
    t->GetPos(m, p->GetVPanel(), &x, &y);
}

static FORCEINLINE void GetPanelSize(Panel* p, int& w, int& h, IVGuiPanel* m = nullptr)
{
    if (!m)
        m = g_PanelSurface_14D40B358;
    IVGuiPanelVtbl* t = m->vtbl;
    t->GetSize(m, p->GetVPanel(), &w, &h);
}

static FORCEINLINE s32 KVGetInt(KeyValues* kv, const char* name, s32 defVal = 0)
{
    KeyValues* k = FindKey_1404744E0(kv, name, false);
    if (k)
    {
        switch (k->dataType)
        {
        case 1:
            return ParseInt_1411ADD80(k->strValue);
        case 3:
            return static_cast<s32>(*reinterpret_cast<float*>(&k->iValue));
        case 5:
            return ParseWideInt_1411ADD54(k->wstrVal);
        case 7:
            return 0;
        default:
            return k->iValue;
        }
    }
    return defVal;
}

} // namespace BaseModUI_DropDown

using namespace BaseModUI_DropDown;

// @decomp va=0x14093b050 symbol=Dropdown_ApplySettings status=cleaned name=BaseModUI::DropDownMenu::vfunc_95 subsys=client_entities
extern "C" DECOMP_NOINLINE void Dropdown_ApplySettings(DropDownMenu* self, KeyValues* kv)
{
    Panel_ApplySettings_1404CA510(self, kv);
    PointerOps::ThroughCarry(self)->m_pOverlay->ApplySettings(kv);

    Panel* child = FindChildByName_L1(self, "BtnDropButton");
    self->m_pDropButton = DynamicCast_14119FA5C(child, 0, g_PanelType_1428825B0, g_ButtonType_14288DC98, 0);

    if (self->m_pDropButton && !self->HasFocus() && !self->m_pDropButton->HasFocus())
        self->m_pDropButton->RequestFocus();

    const char* cmd = GetString_140474AE0(kv, "command", nullptr);
    if (cmd)
    {
        if (self->m_pDropButton)
            self->m_pDropButton->SetCommand(cmd);
        Panel* target = FindCommandTarget_1404C4E20(self, cmd);
        self->m_pFlyout = DynamicCast_14119FA5C(PointerOps::ThroughSimd(target), 0, g_PanelType_1428825B0, g_FlyoutType_14288DDB8, 0);
    }

    self->m_bNoBlindNavigation = KVGetInt(kv, "noblindnavigation") != 0;

    IVGuiPanel* m = nullptr;
    if (self->m_pFlyout)
        self->m_pBackground = FindChildByName_LN(self->m_pFlyout, "PnlBackground", m);
    else
        m = g_PanelSurface_14D40B358;

    if (self->m_pDropButton)
    {
        int bw, bh;
        int x, y;
        int w, h;
        IVGuiPanelVtbl* t = m->vtbl;
        t->GetSize(m, self->m_pDropButton->GetVPanel(), &bw, &bh);
        int bhCopy = bh;
        GetPanelPos(self, x, y);
        GetPanelSize(self, w, h);
        Panel_SetBounds_1404C3930(self, x, y - (bhCopy - h) / 2, w, bhCopy);
    }
}
