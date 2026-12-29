#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CBitmapButton::vfunc_37 (BitmapButton_Destroy).
// ---------------------------------------------------------------------------

namespace
{
struct BitmapImage
{
    void* methods;
    byte reserved0[0x18];
    int texture;
    byte reserved1[0x34];
};

struct BitmapButton
{
    void* methods;
    byte reserved0[0x460];
    BitmapImage images[4];
    byte reserved1[8];
    void* settings;
};

struct KeyValuesPool
{
    struct Methods
    {
        void* slots[2];
        void (*Free)(KeyValuesPool*, void*);
    }* methods;
};

struct Surface
{
    struct Methods
    {
        void* slots[175];
        void (*DeleteTexture)(Surface*, int);
    }* methods;
};

extern "C" void* g_BitmapButtonVTable_141423200;
extern "C" void* g_BitmapImageVTable_141427778;
extern "C" void* g_ImageVTable_141379F00;
extern "C" KeyValuesPool g_KeyValuesPool_141F105C0;
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" void KeyValues_Destroy_140473210(void*);
extern "C" void Button_Destroy_1404979A0(BitmapButton*);
extern "C" void SizedDelete_14117FCF0(void*, size_t);
}

// @decomp va=0x140748020 symbol=BitmapButton_Destroy_140748020 status=cleaned name=CBitmapButton::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE BitmapButton* BitmapButton_Destroy_140748020(BitmapButton* button, unsigned flags)
{
    void* settings = button->settings;
    button->methods = &g_BitmapButtonVTable_141423200;
    if (settings)
    {
        KeyValues_Destroy_140473210(settings);
        g_KeyValuesPool_141F105C0.methods->Free(&g_KeyValuesPool_141F105C0, settings);
    }

    Surface* surface = g_Surface_14D40B3B0;
    BitmapImage* image = button->images + 4;
    size_t remaining = 4;
    do
    {
        --remaining;
        --image;
        image->methods = &g_BitmapImageVTable_141427778;
        if (surface && image->texture != -1)
        {
            surface->methods->DeleteTexture(surface, image->texture);
            surface = g_Surface_14D40B3B0;
            image->texture = -1;
        }
        image->methods = &g_ImageVTable_141379F00;
    } while (remaining);

    Button_Destroy_1404979A0(button);
    if (flags & 1)
        SizedDelete_14117FCF0(button, 0x5d8);
    return button;
}

