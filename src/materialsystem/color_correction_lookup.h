#pragma once

#include "tier0/platform.h"

namespace ColorCorrection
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
    u16 unused : 1;
};
struct Texture
{
    struct Methods
    {
        void* reserved[0x88 / sizeof(void*)];
        void (*unlock)(Texture*, s32, s32, s32);
    }* methods;
};
struct Lookup
{
    s32 id;
    u32 reserved;
    Texture* texture;
    Color* colors;
    u8 locked;
};
struct Correction
{
    void* methods;
    Lookup** entries;
    byte reserved[0x10];
    s32 count;
    u32 padding;
    s32 active;
};
}
