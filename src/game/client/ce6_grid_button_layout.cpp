#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: GridButton::vfunc_135 (GridButton_Layout).
// ---------------------------------------------------------------------------

namespace
{
struct RuiState
{
    u32 handle;
};

struct RuiInstance;
struct RuiSlot
{
    RuiInstance* instance;
    byte pad[0x20];
};

struct RuiLookup
{
    RuiInstance* instance;
    u64 flags;
};
struct Button
{
    struct Methods
    {
        void* reserved[240];
        void (*GetText)(Button*, char*, int);
    }* methods;
    byte pad[0x47d];
    bool layoutDirty;
    byte reserved[0xe];
    int layoutMode;
    byte data[0x238];
    RuiState rui;
    byte unused[0x8c];
    bool label;
};

extern "C" void RebuildGridLayout_1409495A0(Button*);
extern "C" bool EnsureRui_140937EF0(RuiState*, void*);
extern "C" RuiSlot g_RuiSlots_1646E4688[];
extern "C" void* (*g_RuiFindField_14D4109F0)(RuiLookup*, const char*, void*, byte);
extern "C" byte g_RuiStringPool[];
extern "C" const char* InternRuiString_1407A1BF0(void*, const char*);
extern "C" void ReleaseRuiString_1407A1D70(void*, const char*);
extern "C" void RefreshLabel_1404AE230(Button*);
extern "C" void UpdateRui_140937F80(RuiState*, Button*);

static FORCEINLINE void SetButtonText(Button* button, const char* text)
{
    if (!EnsureRui_140937EF0(&button->rui, button))
        return;
    const u32 handle = button->rui.handle;
    if (handle == 0xffffffff)
        return;
    RuiInstance* instance = g_RuiSlots_1646E4688[handle & 0xfff].instance;
    if (!instance)
        return;
    RuiLookup lookup = {instance};
    auto* output = static_cast<const char**>(g_RuiFindField_14D4109F0(&lookup, "buttonText", nullptr, 1));
    if (!output)
        return;

    static const char noStringMemory[] = "!!! OUT OF STRING MEM !!!";
    const char* value;
    if (!*text)
        value = noStringMemory + sizeof(noStringMemory) - 1;
    else
    {
        value = InternRuiString_1407A1BF0(g_RuiStringPool, text);
        if (!value)
            value = noStringMemory;
    }
    const char* previous = *output;
    if (reinterpret_cast<size_t>(previous) - reinterpret_cast<size_t>(noStringMemory) >= sizeof(noStringMemory))
        ReleaseRuiString_1407A1D70(g_RuiStringPool, previous);
    *output = value;
}
}

// @decomp va=0x140938d80 symbol=GridButton_Layout status=cleaned name=GridButton::vfunc_135 subsys=client_entities
extern "C" DECOMP_NOINLINE void GridButton_Layout(Button* button)
{
    if (button->layoutMode == 3)
        RebuildGridLayout_1409495A0(button);
    button->layoutDirty = false;
    if (button->label)
    {
        char text[512];
        button->methods->GetText(button, text, sizeof(text));
        SetButtonText(button, text);
        RefreshLabel_1404AE230(button);
    }
    UpdateRui_140937F80(&button->rui, button);
}

