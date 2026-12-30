#include <intrin.h>
#include "game/client/entity_root_parent.h"
#include "vscript/script_diagnostics.h"

namespace
{
struct ProgressPanel
{
    void** vtable;
    u8 pad[0x30C - 8];
    volatile u32 type;
    u32 entityHandle;

    bool IsProgressBar()
    {
        return reinterpret_cast<bool (*)(ProgressPanel*)>(vtable[0x630 / 8])(this);
    }
    const char* GetName()
    {
        return reinterpret_cast<const char* (*)(ProgressPanel*)>(vtable[0xC0 / 8])(this);
    }
};

struct HudElement
{
    u8 pad[0x28];
    ProgressPanel* panel;
};

union PlayerHandle
{
    u32 value;
    struct { u16 index, serial; } parts;
};
extern "C" volatile PlayerHandle g_LocalPlayerHandle_14172E9CC;
}

// @decomp va=0x140980110 symbol=HudProgressBar_SetType status=cleaned name=HudProgressBar_SetType subsys=hud_and_rui
extern "C" void HudProgressBar_SetType(HudElement* element, u32 type)
{
    ProgressPanel* panel = element->panel;
    if (!panel->IsProgressBar())
    {
        DevWarning_8ddb70("Hud element is not a progress bar. (%s)", element->panel->GetName());
        return;
    }

    panel = element->panel;
    if (type >= 15)
        panel->type = 0;
    panel->type = type;

    const u32 current = static_cast<volatile ProgressPanel*>(panel)->entityHandle;
    unsigned id;
    _addcarry_u32(0, current, 0, &id);
    if (id != ~0u)
    {
        const EntSlot& entry = g_entList_141f33f58[static_cast<u16>(id)];
        if (entry.serial == (id >> 16) && entry.ent)
            return;
    }

    const u32 handle = g_LocalPlayerHandle_14172E9CC.value;
    if (handle == ~0u)
    {
        panel->entityHandle = ~0u;
        return;
    }

    const EntSlot& slot = g_entList_141f33f58[static_cast<u16>(handle)];
    u8* player = nullptr;
    if (slot.serial == g_LocalPlayerHandle_14172E9CC.parts.serial)
        player = slot.ent;
    if (player)
        panel->entityHandle = *reinterpret_cast<u32*>(player + 8);
    else
        panel->entityHandle = ~0u;
}
