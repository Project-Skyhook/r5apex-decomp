// Model skin index lookup by name helper
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Header
{
    byte pad[0xe0];
    int numSkinRefs, numSkinFamilies, skinOffset;

    const int* SkinNames() const
    {
        const byte* data = reinterpret_cast<const byte*>(this) + skinOffset;
        size_t count = size_t(numSkinRefs) * numSkinFamilies;
        return reinterpret_cast<const int*>((uintptr_t(data) + 2 * count + 3) & ~uintptr_t(3));
    }
};
struct Studio
{
    void* reserved;
    Header* header;
};
struct Renderable
{
    struct Methods
    {
        void* slots[11];
        void* (*GetModel)(Renderable*);
    }* methods;
};
struct Entity
{
    byte pad[0x10];
    Renderable render;
    byte pad2[0x10e0 - 0x18];
    Studio* studio;
};
extern "C" void LockHeader_1407CA870(Entity*);
extern "C" void ScriptError_1408DDB70(const char*, ...);

static FORCEINLINE Studio* GetStudio(Entity* self)
{
    if (!self->studio && self->render.methods->GetModel(&self->render))
        LockHeader_1407CA870(self);
    return self->studio;
}
}

// @decomp va=0x1407ce3f0 symbol=LookupSkin_1407CE3F0 status=cleaned name=LookupSkin subsys=animation
extern "C" DECOMP_NOINLINE int LookupSkin_1407CE3F0(Entity* self, const char* name)
{
    Studio* studio = GetStudio(self);
    if (!studio)
        return -1;
    Header* h = studio->header;
    if (!*name)
        return 0;
    const int* names = h->SkinNames();
    for (int i = 1; i < h->numSkinFamilies; ++i)
    {
        if (!strcmp(reinterpret_cast<const char*>(h) + names[i - 1], name))
            return i;
    }
    return -1;
}
