#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CBitmapPanel::vfunc_95 (BitmapPanel_ApplySettings).
// ---------------------------------------------------------------------------

namespace
{
struct Bitmap
{
    struct Methods
    {
        void* slots[6];
        void (*Destroy)(Bitmap*, unsigned);
    }* methods;
};
struct Panel
{
    struct Methods
    {
        void* (*GetPanel)(Panel*);
    }* methods;
    byte pad[0x270];
    Bitmap* bitmap;
    int r, g, b, a;
    bool ownsBitmap, initialized;
};
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void ApplySettings_1404CA510(Panel*, void*);
extern "C" const char* GetString_140474AE0(void*, const char*, const char*);
extern "C" int Scan_1401DBD60(const char*, const char*, ...);
extern "C" Bitmap* InitBitmap_140748320(void*, void*, const char*);
}

// @decomp va=0x1407489b0 symbol=BitmapPanel_ApplySettings_1407489B0 status=cleaned name=CBitmapPanel::vfunc_95 subsys=client_entities
extern "C" DECOMP_NOINLINE void BitmapPanel_ApplySettings_1407489B0(Panel* panel, void* keys)
{
    ApplySettings_1404CA510(panel, keys);
    if (panel->bitmap && panel->ownsBitmap)
    {
        panel->bitmap->methods->Destroy(panel->bitmap, 1);
        panel->bitmap = nullptr;
    }

    panel->r = panel->g = panel->b = panel->a = 255;
    const char* color = GetString_140474AE0(keys, "color", "255 255 255 255");
    int r, g, b, a;
    if (color && *color && Scan_1401DBD60(color, "%i %i %i %i", &r, &g, &b, &a) == 4)
    {
        panel->r = r;
        panel->g = g;
        panel->b = b;
        panel->a = a;
    }

    panel->initialized = false;
    const char* material = GetString_140474AE0(keys, "material", "");
    if (material && *material && panel->ownsBitmap)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateAllocator_140462930();
        void* memory = g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, 0x58);
        panel->bitmap = memory ? InitBitmap_140748320(memory, panel->methods->GetPanel(panel), material) : nullptr;
    }
}
