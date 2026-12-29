// CColorCorrectionSystem lookup table setup and reset routines
#include "tier0/platform.h"

namespace
{
struct Color
{
    u8 r, g, b;
};
struct RGBX5551
{
    u16 r : 5;
    u16 g : 5;
    u16 b : 5;
    u16 x : 1;
};
struct Lookup
{
    int handle;
    void* texture;
    Color* data;
};

struct Correction
{
    void* vtable;
    Lookup** items;
    u64 storage[2];
    int count;
    int reserved;
    int defaultHandle;

    FORCEINLINE Lookup* Find(int handle)
    {
        int index = 0;
        if (count <= 0)
            return nullptr;
        s64 n = count;
        Lookup** cursor = items;
        s64 i = 0;
        do
        {
            if ((*cursor)->handle == handle)
                return items[index];
            ++index;
            ++i;
            ++cursor;
        } while (i < n);
        return nullptr;
    }
};

static FORCEINLINE u32 Offset(RGBX5551 color)
{
    return (color.b * 32 + color.g) * 32 + color.r;
}
}

// @decomp va=0x1403a8fb0 symbol=SetLookup_1403A8FB0 status=cleaned name=CColorCorrectionSystem::SetLookup subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void SetLookup_1403A8FB0(Correction* self, int handle, RGBX5551 rgb, Color value)
{
    Lookup* lookup = self->Find(handle);
    if (lookup && lookup->data)
        lookup->data[Offset(rgb)] = value;
}

// @decomp va=0x1403a9a10 symbol=ResetLookup_1403A9A10 status=cleaned name=CColorCorrectionSystem::ResetLookup subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ResetLookup_1403A9A10(Correction* self, int handle)
{
    Lookup* lookup = self->Find(handle);
    if (!lookup)
        return;

    RGBX5551 rgb;
    rgb.b = 0;
    for (int b = 0; b < 32; ++b, ++rgb.b)
    {
        rgb.g = 0;
        for (int g = 0; g < 32; ++g, ++rgb.g)
        {
            rgb.r = 0;
            for (int r = 0; r < 32; ++r, ++rgb.r)
            {
                Color value;
                value.r = (rgb.r << 3) | (rgb.r >> 2);
                value.g = (rgb.g << 3) | (rgb.g >> 2);
                value.b = (rgb.b << 3) | (rgb.b >> 2);
                if (lookup->data)
                    lookup->data[Offset(rgb)] = value;
            }
        }
    }
}
