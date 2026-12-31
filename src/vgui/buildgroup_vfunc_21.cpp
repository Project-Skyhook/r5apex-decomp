#include "tier0/platform.h"

namespace VGuiBuildGroup21
{
struct KeyValues
{
    u32 m_iKeyName : 24;
    u32 m_iKeyNameCaseSensitive : 8;
    u8 pad04[0x04];
    void* strValue;   // +0x08
    void* wstrValue;  // +0x10
    void* ptrValue;   // +0x18
    u8 pad20[0x08];
    union
    {
        s32 flags28;  // +0x28
        struct
        {
            u8 iData;  // +0x28
            u8 pad29;  // +0x29
            u16 symHi; // +0x2a
        };
    };
    u8 pad2c[0x04];
    KeyValues* peer;  // +0x30
    KeyValues* sub;   // +0x38
    KeyValues* chain; // +0x40
};

struct IKeyValuesSystem
{
    void** vtbl;
    void* AllocKeyValuesMemory(s32 size)
    {
        typedef void* (*Fn)(IKeyValuesSystem*, s32);
        return (*(Fn*)((u8*)vtbl + 0x08))(this, size);
    }
    s32 GetSymbolForStringCaseSensitive(int& out, const char* name, bool create)
    {
        typedef s32 (*Fn)(IKeyValuesSystem*, int&, const char*, bool);
        return (*(Fn*)((u8*)vtbl + 0x50))(this, out, name, create);
    }
};

struct Panel;
struct BuildGroup;

struct PanelVtbl
{
    u64 (*GetVPanel)(Panel*);                                  // +0x00
    void* pad08[4];
    void (*Repaint)(Panel*);                                   // +0x28
    void* pad30[38];
    void (*PostMessagePtr)(Panel*, Panel*, KeyValues*, float); // +0x160
    void* pad168;
    Panel* (*GetParent)(Panel*);                               // +0x170
    Panel* (*GetParent2)(Panel*);                              // +0x178
};

struct Panel
{
    PanelVtbl* vtbl;
    u64 GetVPanel() { return vtbl->GetVPanel(this); }
    void Repaint() { vtbl->Repaint(this); }
    Panel* GetParent() { return vtbl->GetParent(this); }
    Panel* GetParent2() { return vtbl->GetParent2(this); }
    void PostMessage(Panel* target, KeyValues* kv, float delay = 0.0f)
    {
        vtbl->PostMessagePtr(this, target, kv, delay);
    }
};

struct EditablePanel : Panel
{
    BuildGroup* GetBuildGroup()
    {
        typedef BuildGroup* (*Fn)(EditablePanel*);
        return (*(Fn*)((u8*)*(void**)this + 0x7a0))(this);
    }
};

struct BuildGroupVtbl
{
    void* pad00[3];
    Panel* (*GetCurrentPanel)(BuildGroup*);              // +0x18
    void* pad20[6];
    Panel* (*GetTopPanel)(BuildGroup*);                  // +0x50
    void* pad58[8];
    void (*OnMouseMoved)(BuildGroup*, int, int, Panel*); // +0x98
    void* padA0;
    bool (*OnKeyCodeTyped)(BuildGroup*, int, Panel*);    // +0xa8
};

struct BuildGroup
{
    BuildGroupVtbl* vtbl;
    u8 pad08[0x08];
    s32 snapX;            // +0x10
    s32 snapY;            // +0x14
    u8 pad18[0x14];
    bool dragging;        // +0x2c
    u8 pad2d[0x5b];
    s64 dialogHandle;     // +0x88
};

struct IPanelMgrVtbl
{
    void* pad00[19];
    void* (*GetPanel)(struct IPanelMgr*, s64);                          // +0x98
    void* padA0[3];
    void (*PostMessage)(struct IPanelMgr*, u64, KeyValues*, void*, float); // +0xb8
};

struct IPanelMgr
{
    IPanelMgrVtbl* vtbl;
    void* GetPanel(s64 handle) { return vtbl->GetPanel(this, handle); }
    void PostMessage(u64 vpanel, KeyValues* kv, void* from = nullptr, float delay = 0.0f)
    {
        vtbl->PostMessage(this, vpanel, kv, from, delay);
    }
};

struct IVGuiPanelVtbl
{
    void* pad00[2];
    void (*SetPos)(struct IVGuiPanel*, u64, int, int);      // +0x10
    void (*GetPos)(struct IVGuiPanel*, u64, int*, int*);    // +0x18
    void* pad20[7];
    void (*SetSize)(struct IVGuiPanel*, u64, int, int);     // +0x58
    void (*GetSize)(struct IVGuiPanel*, u64, int*, int*);   // +0x60
    void* pad68[65];
    Panel* (*Cast)(struct IVGuiPanel*, void*, void*);       // +0x270
};

struct IVGuiPanel
{
    IVGuiPanelVtbl* vtbl;
};

struct IInputVtbl
{
    void* pad00[8];
    void (*GetCursorPos)(struct IInput*, int&, int&);                    // +0x40
    void* pad48[9];
    bool (*IsKeyDown)(struct IInput*, int);                              // +0x90
    void* pad98[4];
    void (*PostMessage)(struct IInput*, u64, KeyValues*, void*, float);  // +0xb8
};

struct IInput
{
    IInputVtbl* vtbl;
    void GetCursorPos(int& x, int& y) { vtbl->GetCursorPos(this, x, y); }
    bool IsKeyDown(int code) { return vtbl->IsKeyDown(this, code); }
    void PostMessage(u64 vpanel, KeyValues* kv, void* from = nullptr, float delay = 0.0f)
    {
        vtbl->PostMessage(this, vpanel, kv, from, delay);
    }
};

extern "C" {
    KeyValues* KV_FindKey_1404744E0(KeyValues* kv, const char* name, bool create);
    void BuildGroup_ApplySnap_14048E610(BuildGroup* bg, Panel* panel);
    Panel* DynamicCast_14119FA5C(Panel* p, int a, u8* from, u8* to, int b);

    extern IKeyValuesSystem g_KVAlloc_141F105C0;
    extern IPanelMgr* g_pPanelMgr_14D40B3C0;
    extern IVGuiPanel* g_pVGui_14D40B358;
    extern IInput* g_pInput_14D40B3B8;
    extern u8 g_FrameTag_167F4FAF0;
    extern u8 g_TypePanel_1428825B0;
    extern u8 g_TypeEditable_1428825D8;
}

static FORCEINLINE KeyValues* AllocKV(const char* name)
{
    KeyValues* kv = static_cast<KeyValues*>(g_KVAlloc_141F105C0.AllocKeyValuesMemory(0x50));
    if (kv)
    {
        kv->m_iKeyName = 0;
        kv->m_iKeyNameCaseSensitive = 0;
        kv->flags28 = 0;
        kv->sub = nullptr;
        kv->peer = nullptr;
        kv->chain = nullptr;
        kv->strValue = nullptr;
        kv->wstrValue = nullptr;
        kv->ptrValue = nullptr;
        int caseSym = -1;
        s32 sym = g_KVAlloc_141F105C0.GetSymbolForStringCaseSensitive(caseSym, name, true);
        kv->m_iKeyName = static_cast<u32>(caseSym);
        kv->m_iKeyNameCaseSensitive = static_cast<u8>(sym);
        kv->symHi = static_cast<u16>(sym >> 8);
        return kv;
    }
    return nullptr;
}

static FORCEINLINE Panel* ResolvePanelHandle(s64 handle)
{
    if (handle != -1)
    {
        void* p = g_pPanelMgr_14D40B3C0->GetPanel(handle);
        if (p)
        {
            IVGuiPanel* m = g_pVGui_14D40B358;
            return m->vtbl->Cast(m, p, &g_FrameTag_167F4FAF0);
        }
    }
    return nullptr;
}

static FORCEINLINE void PostToDialog(BuildGroup* self, const char* msg)
{
    KeyValues* kv = AllocKV(msg);
    Panel* dlg = ResolvePanelHandle(self->dialogHandle);
    IPanelMgr* mgr = g_pPanelMgr_14D40B3C0;
    IPanelMgrVtbl* t = mgr->vtbl;
    u64 vp = dlg->GetVPanel();
    t->PostMessage(mgr, vp, kv, nullptr, 0.0f);
}

} // namespace VGuiBuildGroup21

using namespace VGuiBuildGroup21;

// @decomp va=0x14048db30 symbol=BuildGroup_vfunc_21_14048DB30 status=cleaned name=vgui::BuildGroup::vfunc_21 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool BuildGroup_vfunc_21_14048DB30(BuildGroup* self, int code, Panel* panel)
{
    if (ResolvePanelHandle(self->dialogHandle))
    {
        int dx = 0;
        int dy = 0;
        bool shift = g_pInput_14D40B3B8->IsKeyDown(0x4f) || g_pInput_14D40B3B8->IsKeyDown(0x50);
        bool ctrl = g_pInput_14D40B3B8->IsKeyDown(0x53) || g_pInput_14D40B3B8->IsKeyDown(0x54);
        g_pInput_14D40B3B8->IsKeyDown(0x51) || g_pInput_14D40B3B8->IsKeyDown(0x52);

        switch (code)
        {
        case 0x49:
            PostToDialog(self, "DeletePanel");
            break;
        case 0x58:
            dy = -self->snapY;
            break;
        case 0x59:
            dx = -self->snapX;
            break;
        case 0x5a:
            dy = self->snapY;
            break;
        case 0x5b:
            dx = self->snapX;
            break;
        }

        if (ctrl)
        {
            switch (code)
            {
            case 0x0d:
                PostToDialog(self, "Copy");
                break;
            case 0x20:
                PostToDialog(self, "Paste");
                break;
            case 0x24:
                PostToDialog(self, "Undo");
                break;
            }
        }

        if (dx || dy)
        {
            int x, y;
            int w, h;
            {
                IVGuiPanel* m = g_pVGui_14D40B358;
                IVGuiPanelVtbl* t = m->vtbl;
                t->GetPos(m, panel->GetVPanel(), &x, &y);
            }
            {
                IVGuiPanel* m = g_pVGui_14D40B358;
                IVGuiPanelVtbl* t = m->vtbl;
                t->GetSize(m, panel->GetVPanel(), &w, &h);
            }
            if (shift)
            {
                int nh = h + dy;
                int nw = w + dx;
                IVGuiPanel* m = g_pVGui_14D40B358;
                IVGuiPanelVtbl* t = m->vtbl;
                t->SetSize(m, panel->GetVPanel(), nw, nh);
            }
            else
            {
                int ny = y + dy;
                int nx = x + dx;
                IVGuiPanel* m = g_pVGui_14D40B358;
                IVGuiPanelVtbl* t = m->vtbl;
                t->SetPos(m, panel->GetVPanel(), nx, ny);
            }

            BuildGroup_ApplySnap_14048E610(self, panel);
            panel->Repaint();
            if (panel->GetParent2())
            {
                KeyValues* kv = AllocKV("Repaint");
                PanelVtbl* pv = panel->vtbl;
                pv->PostMessagePtr(panel, pv->GetParent2(panel), kv, 0.0f);
            }

            if (ResolvePanelHandle(self->dialogHandle))
            {
                KeyValues* kv = AllocKV("SetActiveControl");
                Panel* cur = self->vtbl->GetCurrentPanel(self);
                KeyValues* k = KV_FindKey_1404744E0(kv, "PanelPtr", true);
                if (k)
                {
                    k->ptrValue = cur;
                    k->iData = 4;
                }
                Panel* dlg = ResolvePanelHandle(self->dialogHandle);
                IPanelMgr* mgr = g_pPanelMgr_14D40B3C0;
                IPanelMgrVtbl* t = mgr->vtbl;
                u64 vp = dlg->GetVPanel();
                t->PostMessage(mgr, vp, kv, nullptr, 0.0f);
                PostToDialog(self, "PanelMoved");
            }
        }

        if (self->dragging && panel != self->vtbl->GetTopPanel(self))
        {
            int mx, my;
            g_pInput_14D40B3B8->GetCursorPos(mx, my);
            self->vtbl->OnMouseMoved(self, mx, my, panel);
        }

        return true;
    }

    if (panel->GetParent())
    {
        EditablePanel* parent = static_cast<EditablePanel*>(
            DynamicCast_14119FA5C(panel->GetParent(), 0, &g_TypePanel_1428825B0, &g_TypeEditable_1428825D8, 0));
        if (parent)
        {
            BuildGroup* parentGroup = parent->GetBuildGroup();
            if (parentGroup && parentGroup != self)
                parentGroup->vtbl->OnKeyCodeTyped(parentGroup, code, panel);
        }
    }
    return false;
}
