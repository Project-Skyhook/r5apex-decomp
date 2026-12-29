// Source Engine game/shared: FormatWeaponField implementation.
#include "tier0/platform.h"

extern "C" ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);

// @decomp va=0x140fb40f0 symbol=FormatWeaponField_140FB40F0 status=cleaned name=FormatWeaponField subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void FormatWeaponField_140FB40F0(const byte* data, void*, void*, void*, u16 type, unsigned offset)
{
    if (!data)
        return;
    char text[256];
    switch (type)
    {
    case 0:
        Format_14047CBE0(text, sizeof(text), "%s", data[offset] ? "true" : "false");
        break;
    case 1:
        Format_14047CBE0(text, sizeof(text), "%i", *reinterpret_cast<const int*>(data + offset));
        break;
    case 2:
        Format_14047CBE0(text, sizeof(text), "%g", *reinterpret_cast<const float*>(data + offset));
        break;
    case 3:
    {
        const float* p = reinterpret_cast<const float*>(data + offset);
        Format_14047CBE0(text, sizeof(text), "%g %g", p[0], p[1]);
        break;
    }
    case 4:
    {
        const float* p = reinterpret_cast<const float*>(data + offset);
        Format_14047CBE0(text, sizeof(text), "%g %g %g", p[0], p[1], p[2]);
        break;
    }
    case 5:
    case 6:
    case 7:
        Format_14047CBE0(text, sizeof(text), "\"%s\"", *reinterpret_cast<const char* const*>(data + offset));
        break;
    case 8:
    case 9:
        return;
    }
}
