#include "tier0/platform.h"
#include <string.h>

namespace
{
struct TextureStats
{
    struct Methods
    {
        void* slot;
        s64 (*GetBytes)(TextureStats*, int);
    }* methods;
};
struct Localize
{
    struct Methods
    {
        void* slots[13];
        int (*Convert)(Localize*, const char*, wchar_t*, int);
    }* methods;
};
struct Toggle
{
    struct Methods
    {
        void* slots[287];
        bool (*IsSelected)(Toggle*);
    }* methods;
};
struct TexturePanel
{
    byte reserved[0x3f0];
    Toggle* compact;
    byte reserved1[0x20];
    unsigned selected;
    byte reserved2[0xc];
    void* label;
};
extern "C" TextureStats* g_TextureStats_14D40B2E8;
extern "C" Localize* g_Localize_14D40B388;
extern "C" int Print_1401DBD00(char*, const char*, ...);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
extern "C" void SetText_1404AB7F0(void*, const wchar_t*, bool);

static FORCEINLINE void FormatNumber(char* dest, unsigned value)
{
    dest[0] = 0;
    for (unsigned divisor = 1000000000; divisor; divisor /= 1000)
    {
        if (value > divisor)
        {
            unsigned part = value / divisor;
            Print_1401DBD00(dest + strlen(dest), part < 1000 ? "%d," : "%03d,", part % 1000);
        }
    }
    size_t len = strlen(dest);
    if (!len)
        Print_1401DBD00(dest, "0");
    else if (dest[len - 1] == ',')
        dest[len - 1] = 0;
}

static FORCEINLINE unsigned GetKilobytes(int mode)
{
    return unsigned((g_TextureStats_14D40B2E8->methods->GetBytes(g_TextureStats_14D40B2E8, mode) + 511) / 1024);
}
}

// @decomp va=0x1402cc0d0 symbol=UpdateTextureMemory_1402CC0D0 status=cleaned name=UpdateTextureMemory subsys=network
extern "C" DECOMP_NOINLINE void UpdateTextureMemory_1402CC0D0(TexturePanel* panel)
{
    char frame[24], total[24], selected[24];
    char text[1024];
    wchar_t wide[1024];
    FormatNumber(frame, GetKilobytes(1));
    FormatNumber(total, GetKilobytes(2));
    FormatNumber(selected, panel->selected);
    if (panel->compact->methods->IsSelected(panel->compact))
    {
        Format_14047CBE0(text, sizeof(text), "%s[F %s Kb] / [T %s Kb] / [S %s Kb]", "", frame, total, selected);
    }
    else
    {
        char mip1[24], mip2[24];
        FormatNumber(mip1, GetKilobytes(3));
        FormatNumber(mip2, GetKilobytes(4));
        Format_14047CBE0(text, sizeof(text), "%s:  frame %s Kb  /  total %s Kb ( picmip1 = %s Kb, picmip2 = %s Kb )  /  shown %s Kb", "Texture Memory Usage", frame, total, mip1, mip2, selected);
    }
    g_Localize_14D40B388->methods->Convert(g_Localize_14D40B388, text, wide, sizeof(wide));
    SetText_1404AB7F0(panel->label, wide, false);
}

