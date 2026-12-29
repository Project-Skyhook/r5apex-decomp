// Source Engine vgui: vgui::AnalogBar::ApplySettings implementation.
#include <string.h>
#include "tier0/platform.h"

namespace
{
struct AnalogBar
{
    byte reserved[0x284];
    float analogValue;
    byte reserved2[0x10];
    char* variable;
};
struct MemAlloc
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(MemAlloc*, size_t);
    }* methods;
};
extern "C" MemAlloc* g_MemAlloc_14D40B538;
extern "C" MemAlloc* GetMemAlloc_140462930();
extern "C" const char* GetString_140474AE0(void*, const char*, const char*);
extern "C" float GetFloat_140474A20(void*, const char*, float);
extern "C" void ApplyPanelSettings_1404CA510(AnalogBar*, void*);
}

// @decomp va=0x1404837e0 symbol=AnalogBar_ApplySettings_1404837E0 status=cleaned name=vgui::AnalogBar::ApplySettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void AnalogBar_ApplySettings_1404837E0(AnalogBar* bar, void* settings)
{
    bar->analogValue = GetFloat_140474A20(settings, "analogValue", 0.0f);
    const char* variable = GetString_140474AE0(settings, "variable", "");
    if (variable && *variable)
    {
        size_t length = strlen(variable);
        auto allocator = g_MemAlloc_14D40B538;
        if (!allocator)
        {
            allocator = GetMemAlloc_140462930();
            g_MemAlloc_14D40B538 = allocator;
        }
        auto name = static_cast<char*>(allocator->methods->Allocate(allocator, length + 1));
        bar->variable = name;
        char c;
        do
        {
            c = *variable++;
            *name++ = c;
        } while (c);
    }
    ApplyPanelSettings_1404CA510(bar, settings);
}
