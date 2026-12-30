#include "tier0/platform.h"

namespace
{
struct Font
{
    struct Methods
    {
        void* pad00[11];
        u32 (*Flags)(Font*);
    }* methods;
};
struct Record
{
    byte pad00[0x8];
    Font* font;
};
struct FontSet
{
    Record* records;
    byte pad08[0x10];
    int count;
    byte pad1C[0xc];
    u64 reserved;
};
extern "C" FontSet* g_Fonts_1641E62C0;
}

// @decomp va=0x1405186a0 symbol=Surface_IsFontFlagSet status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool Surface_IsFontFlagSet(void*, int font)
{
    const auto& entry = g_Fonts_1641E62C0[font];
    u32 flags;
    if (entry.count)
    {
        Font* item = entry.records->font;
        if (item)
            flags = item->methods->Flags(item);
        else
            flags = 0;
    }
    else
        flags = 0;
    return byte(flags >> 8) & 1;
}
