#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Panel
{
    byte pad00[0x280];
    byte state[112];
    u16* names;
    byte pad2F8[0x10];
    int count;
};
struct Entry { byte data[8]; u16 page, offset; };
extern "C" Entry* g_Names_141F0A408;
extern "C" const char** g_Pages_141F0A440;
extern "C" void ClearPanelBuffers_140489ff0(void*);
extern "C" bool Viewport_UpdateSize_1404875A0(Panel*);
extern "C" void Viewport_Load_140484FB0(Panel*, const char*);
}

// @decomp va=0x140484ee0 symbol=Viewport_ReloadPanels status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Viewport_ReloadPanels(Panel* panel)
{
    ClearPanelBuffers_140489ff0(panel->state);
    Viewport_UpdateSize_1404875A0(panel);
    for (int i = 0; i < panel->count; ++i)
    {
        u16 id = panel->names[i];
        const char* text;
        if (id == 0xffff)
            text = "";
        else
        {
            auto& entry = g_Names_141F0A408[id];
            text = g_Pages_141F0A440[entry.page] + (size_t(entry.offset) + 18);
        }
        if (strlen(text))
            Viewport_Load_140484FB0(panel, text);
    }
}
