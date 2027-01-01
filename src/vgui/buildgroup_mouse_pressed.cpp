// @decomp-ltcg
#include "tier0/wide_bits.h"
#include "tier0/pointer_bits.h"
#include "tier0/platform.h"
#include <string.h>
#include <new>

namespace BuildGroupMouse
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
    u8 reserved48[8];
};

static_assert(sizeof(KeyValues) == 0x50, "KeyValues allocation size");
static_assert(offsetof(KeyValues, sub) == 0x38, "KeyValues child list");

struct IKeyValuesSystem
{
    void** vtbl;
    void* AllocKeyValuesMemory(size_t size)
    {
        typedef void* (*Fn)(IKeyValuesSystem*, size_t);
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
    u64 (*GetVPanel)(Panel*);              // +0x00
    void* pad08[14];
    void (*RequestFocus)(Panel*, int);    // +0x78
    void* pad80[8];
    const char* (*GetName)(Panel*);        // +0xc0
    void* padC8[21];
    Panel* (*GetParent)(Panel*);           // +0x170
};

struct Panel
{
    PanelVtbl* vtbl;
    u64 GetVPanel() { return vtbl->GetVPanel(this); }
    void RequestFocus(int v) { vtbl->RequestFocus(this, v); }
    const char* GetName() { return vtbl->GetName(this); }
    Panel* GetParent() { return vtbl->GetParent(this); }
};

struct EditablePanel : Panel
{
    BuildGroup* GetBuildGroup()
    {
        typedef BuildGroup* (*Fn)(EditablePanel*);
        return (*(Fn*)((u8*)*(void**)this + 0x7a0))(this);
    }
};

template<typename T>
struct UtlVector
{
    T* mem;          // +0x00
    s64 allocCount;  // +0x08
    s64 growSize;    // +0x10
    s32 size;        // +0x18
    s32 pad1c;       // +0x1c
};

struct BuildGroupVtbl
{
    void* pad00[3];
    Panel* (*GetCurrentPanel)(BuildGroup*);            // +0x18
    void* pad20[6];
    Panel* (*GetTopPanel)(BuildGroup*);                // +0x50
    void* pad58;
    bool (*OnMousePressed)(BuildGroup*, int, Panel*);  // +0x60
};

struct BuildGroup
{
    BuildGroupVtbl* vtbl;
    u8 pad08[0x24];
    bool dragging;            // +0x2c
    u8 pad2d[0x03];
    s32 dragButton;           // +0x30
    s32 dragStartX;           // +0x34
    s32 dragStartY;           // +0x38
    s32 cursorStartX;         // +0x3c
    s32 cursorStartY;         // +0x40
    s32 startW;               // +0x44
    s32 startH;               // +0x48
    u8 pad4c[0x04];
    Panel* currentPanel;      // +0x50
    u8 pad58[0x30];
    s64 dialogHandle;         // +0x88
    u8 pad90[0x10];
    UtlVector<s64> group;     // +0xa0
    UtlVector<s32> deltaX;    // +0xc0
    UtlVector<s32> deltaY;    // +0xe0
    Panel* rulers[4];         // +0x100
    bool showRulers;          // +0x120
};

static_assert(offsetof(BuildGroup, group) == 0xa0, "Selected panel handles");
static_assert(offsetof(BuildGroup, rulers) == 0x100, "Build rulers");

struct IPanelMgrVtbl
{
    void* pad00[18];
    s64 (*GetHandle)(struct IPanelMgr*, u64);                               // +0x90
    void* (*GetPanel)(struct IPanelMgr*, s64);                              // +0x98
    void* padA0[3];
    void (*PostMessage)(struct IPanelMgr*, u64, KeyValues*, void*, float);  // +0xb8
};

struct IPanelMgr
{
    IPanelMgrVtbl* vtbl;
    s64 GetHandle(u64 vpanel) { return vtbl->GetHandle(this, vpanel); }
    void* GetPanel(s64 handle) { return vtbl->GetPanel(this, handle); }
    void PostMessage(u64 vpanel, KeyValues* kv, void* from = nullptr, float delay = 0.0f)
    {
        vtbl->PostMessage(this, vpanel, kv, from, delay);
    }
};

struct IVGuiPanelVtbl
{
    void* pad00[3];
    void (*GetPos)(struct IVGuiPanel*, u64, int*, int*);    // +0x18
    void* pad20[8];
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
    void* pad00[2];
    void (*SetMouseCapture)(struct IInput*, u64);                        // +0x10
    void* pad18[5];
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
    void UtlVecInt_Grow_1401E9C50(UtlVector<s32>* vec, s64 extra);
    void UtlVecHandle_Grow_1401EE690(UtlVector<s64>* vec, s32 num);
    Panel* DynamicCast_14119FA5C(Panel* p, int a, u8* from, u8* to, int b);

    extern IKeyValuesSystem g_KVAlloc_141F105C0;
    extern IPanelMgr* g_pPanelMgr_14D40B3C0;
    extern IVGuiPanel* g_pVGui_14D40B358;
    extern IInput* g_pInput_14D40B3B8;
    extern u8 g_FrameTag_167F4FAF0;
    extern u8 g_TypePanel_1428825B0;
    extern u8 g_TypeEditable_1428825D8;
}

static FORCEINLINE void InitKV(KeyValues* kv)
{
    // Initialize both parts of the name before looking up the symbol.
    kv->m_iKeyName = 0;
    kv->m_iKeyNameCaseSensitive = 0;
    kv->flags28 = 0;
    kv->sub = nullptr;
    kv->peer = nullptr;
    kv->chain = nullptr;
    kv->strValue = nullptr;
    kv->wstrValue = nullptr;
    kv->ptrValue = nullptr;
}

static FORCEINLINE KeyValues* NewKV()
{
    auto* kv = static_cast<KeyValues*>(g_KVAlloc_141F105C0.AllocKeyValuesMemory(sizeof(KeyValues)));
    if (kv)
        InitKV(new (kv) KeyValues);
    return kv;
}

static FORCEINLINE KeyValues* AllocKV(const char* name)
{
    KeyValues* kv = NewKV();
    if (kv)
    {
        int caseSym = -1;
        s32 sym = g_KVAlloc_141F105C0.GetSymbolForStringCaseSensitive(caseSym, name, true);
        kv->m_iKeyName = static_cast<u32>(caseSym);
        kv->m_iKeyNameCaseSensitive = static_cast<u8>(sym);
        kv->symHi = static_cast<u16>(sym >> 8);
        return kv;
    }
    return nullptr;
}

static FORCEINLINE KeyValues* AllocKV(const char* name, int& scratch)
{
    KeyValues* kv = NewKV();
    if (kv)
    {
        scratch = -1;
        s32 sym = g_KVAlloc_141F105C0.GetSymbolForStringCaseSensitive(scratch, name, true);
        kv->m_iKeyName = 0;
        kv->m_iKeyName = static_cast<u32>(scratch);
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

static FORCEINLINE void PostDialogMessage(BuildGroup* self, KeyValues* kv)
{
    Panel* dlg = ResolvePanelHandle(self->dialogHandle);
    IPanelMgr* mgr = g_pPanelMgr_14D40B3C0;
    IPanelMgrVtbl* t = mgr->vtbl;
    u64 vp = dlg->GetVPanel();
    t->PostMessage(mgr, vp, kv, nullptr, 0.0f);
}

static FORCEINLINE void PostToDialog(BuildGroup* self, const char* msg)
{
    KeyValues* kv = AllocKV(msg);
    PostDialogMessage(self, kv);
}

static FORCEINLINE void PostToDialog(BuildGroup* self, const char* msg, int& scratch)
{
    KeyValues* kv = AllocKV(msg, scratch);
    PostDialogMessage(self, kv);
}

static FORCEINLINE void PushDelta(UtlVector<s32>& vec, s32 val)
{
    int idx = vec.size;
    s64 extra = idx + 1 - vec.allocCount;
    int size = idx;
    if (extra > 0)
    {
        UtlVecInt_Grow_1401E9C50(&vec, extra);
        size = vec.size;
    }
    vec.size = size + 1;
    vec.mem[idx] = val;
}

} // namespace BuildGroupMouse

using namespace BuildGroupMouse;

// @decomp va=0x14048cef0 symbol=BuildGroup_OnMousePressed_14048CEF0 status=cleaned name=vgui::BuildGroup::OnMousePressed subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool BuildGroup_OnMousePressed_14048CEF0(BuildGroup* self, int code, Panel* panel)
{
    int cursorX;
    int cursorY;
    if (ResolvePanelHandle(self->dialogHandle))
    {
        if (panel == ResolvePanelHandle(self->dialogHandle))
        {
            PostToDialog(self, "HideNewControlMenu", cursorX);
            return true;
        }

        if (strlen(panel->GetName()) < 1)
            return true;

        if (!g_pInput_14D40B3B8->IsKeyDown(0x4f) && !g_pInput_14D40B3B8->IsKeyDown(0x50))
            self->group.size = 0;

        if (code == 0x6d && panel == self->vtbl->GetTopPanel(self))
        {
            PostToDialog(self, "ShowNewControlMenu", cursorX);
            goto done;
        }

        if (self->showRulers)
        {
            for (s64 i = 0; i < 4; ++i)
            {
                if (panel == self->rulers[i])
                    return true;
            }
        }

        self->dragging = true;
        self->dragButton = code;
        PostToDialog(self, "HideNewControlMenu");

        g_pInput_14D40B3B8->GetCursorPos(cursorX, cursorY);
        IInput* input = g_pInput_14D40B3B8;
        self->cursorStartX = cursorX;
        self->cursorStartY = cursorY;
        {
            IInput* m = input;
            IInputVtbl* t = m->vtbl;
            t->SetMouseCapture(PointerOps::ThroughSimd(m), panel->GetVPanel());
        }

        self->deltaX.size = 0;
        _ReadWriteBarrier();
        self->deltaY.size = 0;

        // The selection holds live panel handles for the duration of the drag.
        bool found = false;
        for (s32 i = 0; i < self->group.size; ++i)
        {
            if (panel == ResolvePanelHandle(self->group.mem[i]))
            {
                found = true;
                break;
            }
        }
        if (!found)
        {
            IPanelMgr* pm = g_pPanelMgr_14D40B3C0;
            IPanelMgrVtbl* pt = pm->vtbl;
            s64 h = pt->GetHandle(pm, panel->GetVPanel());
            s32 idx = self->group.size;
            UtlVecHandle_Grow_1401EE690(&self->group, 1);
            self->group.mem[idx] = WideOps::ThroughSimd(h);
        }

        {
            IVGuiPanel* m = g_pVGui_14D40B358;
            IVGuiPanelVtbl* t = m->vtbl;
            t->GetPos(m, panel->GetVPanel(), &cursorX, &cursorY);
        }
        self->dragStartX = cursorX;
        self->dragStartY = cursorY;
        {
            IVGuiPanel* m = g_pVGui_14D40B358;
            IVGuiPanelVtbl* t = m->vtbl;
            t->GetSize(m, panel->GetVPanel(), &self->startW, &self->startH);
        }

        // Keep each selected panel at its original offset from the drag origin.
        for (s32 i = 0; i < self->group.size; ++i)
        {
            Panel* p = ResolvePanelHandle(self->group.mem[i]);
            int positionX, positionY;
            IVGuiPanel* m = g_pVGui_14D40B358;
            IVGuiPanelVtbl* t = m->vtbl;
            t->GetPos(m, p->GetVPanel(), &positionX, &positionY);
            PushDelta(self->deltaX, positionX - cursorX);
            PushDelta(self->deltaY, positionY - cursorY);
        }

        if (self->currentPanel != panel)
        {
            self->currentPanel = panel;
            _ReadBarrier();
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
                t->PostMessage(mgr, dlg->GetVPanel(), kv, nullptr, 0.0f);
            }
        }
        PostToDialog(self, "StoreUndo");

        panel->RequestFocus(0);
done:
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
                parentGroup->vtbl->OnMousePressed(parentGroup, code, panel);
        }
    }
    return false;
}
