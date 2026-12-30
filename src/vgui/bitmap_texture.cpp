// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct Bitmap
{
    byte pad00[0x8];
    int id;
    bool loaded;
    bool valid;
    byte pad0E[0x2];
    char* name;
    byte pad18[0xc];
    bool filter;
    byte pad25[0xb];
    bool procedural;
};
struct Surface
{
    struct Methods
    {
        void* pad00[40];
        void (*SetTextureFile)(Surface*, int, const char*, bool, bool);
        void* pad148[6];
        bool (*IsValid)(Surface*, int);
        void* pad180[4];
        int (*CreateTexture)(Surface*, bool);
    }* methods;
};
extern "C" Surface* g_Surface_14D410958;
}

// @decomp va=0x14052a150 symbol=Bitmap_EnsureTexture status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Bitmap_EnsureTexture(Bitmap* self)
{
    if (!self->valid || self->loaded)
        return;
    Surface* surface;
    if (self->id == -1)
    {
        surface = g_Surface_14D410958;
        self->id = surface->methods->CreateTexture(surface, self->procedural);
    }
    if (!self->procedural)
    {
        surface = g_Surface_14D410958;
        surface->methods->SetTextureFile(surface, self->id, self->name, self->filter, false);
    }
    self->loaded = true;
    surface = g_Surface_14D410958;
    self->valid = surface->methods->IsValid(surface, self->id);
}
