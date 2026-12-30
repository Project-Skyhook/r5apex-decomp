#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct NameSlot { const char* text; byte pad[16]; s64 length; };
extern "C" int Compare_1411C3A50(const char*, const char*);
extern "C" const char* DefaultName_14092D7B0(int);
extern "C" void* g_Surface_14D40B3B0;
}

// @decomp va=0x1409499f0 symbol=ApplyHudName_1409499F0 status=cleaned name=ApplyHudName subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ApplyHudName_1409499F0(u8* self, int index)
{
    NameSlot& slot = reinterpret_cast<NameSlot*>(self + 0x568)[index];
    using Set = void (*)(void*, const char*);
    const char* name = "";
    if (slot.length)
        name = slot.text;
    if (!Compare_1411C3A50(name, "__invalid__"))
    {
        unsigned indexValue;
        _addcarry_u32(0, static_cast<unsigned>(index), 0, &indexValue);
        index = static_cast<int>(indexValue);
        if (unsigned(index) <= 7)
        {
            const char* fallback = DefaultName_14092D7B0(index);
            if (fallback)
                (*reinterpret_cast<Set**>(g_Surface_14D40B3B0))[0x338 / 8](g_Surface_14D40B3B0, fallback);
        }
        return;
    }
    if (slot.length && slot.text[0])
        (*reinterpret_cast<Set**>(g_Surface_14D40B3B0))[0x338 / 8](g_Surface_14D40B3B0, slot.text);
}
