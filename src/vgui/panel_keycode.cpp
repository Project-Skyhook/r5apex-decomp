#include "tier0/platform.h"

namespace
{
struct IPanel
{
    struct Methods
    {
        void* reserved[42];
        bool (*HasParent)(void*, u64, u64);
    }* vtbl;
};
struct IInput
{
    struct Methods
    {
        void* reserved[21];
        u64 (*GetAppModalSurface)(void*);
    }* vtbl;
};
struct PanelBaseVtbl
{
    u64 (*GetVPanel)(void*);
    void* reserved[45];
    void* (*GetParent)(void*);
    void* pad[75];
    bool (*OnKeyCodeTypedParent)(void*, int, int);
    bool (*IsKeyOverridden)(void*, int, int);
    void* extra[21];
    bool (*HasKeyMap)(void*);
};
struct PanelBase { PanelBaseVtbl* vtbl; };
struct PanelKeyTarget
{
    PanelBaseVtbl* vtbl;
    u8 pad08[0x90];
    u32 flags;               // +0x98
};
struct KeyMapEntry
{
    u8 pad0[0x10];
    void (*func)(void* self); // +0x10
    s32 offset;               // +0x18
    u8 pad1c[0x1c];
    u8 bFallthrough;          // +0x38
};
extern "C" IPanel* g_pIPanel_14D40B358;
extern "C" IInput* g_pIInput_14D40B3B8;
extern "C" KeyMapEntry* Panel_FindHandler_1404C6040(void*, s32, s32);
}

// @decomp va=0x1404c6230 symbol=Panel_OnKeyCodeTyped_1404C6230 status=cleaned name=Panel::OnKeyCodeTyped subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool Panel_OnKeyCodeTyped_1404C6230(PanelKeyTarget* self, s32 code, s32 mods)
{
    PanelBase* parent;
    bool result;
    if (self->vtbl->HasKeyMap(self))
    {
        KeyMapEntry* entry = Panel_FindHandler_1404C6040(self, code, mods);
        if (entry)
        {
            u64 modal = g_pIInput_14D40B3B8->vtbl->GetAppModalSurface(g_pIInput_14D40B3B8);
            if (modal)
            {
                auto* panel = g_pIPanel_14D40B358;
                auto* methods = panel->vtbl;
                if (!methods->HasParent(panel, self->vtbl->GetVPanel(self), modal))
                    goto forward;
            }
            if (entry->func)
                entry->func((u8*)self + entry->offset);
            if (!entry->bFallthrough)
            {
                result = true;
                goto done;
            }
        }
    }

forward:
    parent = (PanelBase*)self->vtbl->GetParent(self);
    if ((static_cast<u8>(self->flags >> 10) & 1) && parent && !self->vtbl->IsKeyOverridden(self, code, mods))
        result = parent->vtbl->OnKeyCodeTypedParent(parent, code, mods);
    else
        result = false;
done:
    return result;
}
