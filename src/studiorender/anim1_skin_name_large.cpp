// Model skin name retrieval helper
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

// @decomp va=0x1407ce310 symbol=GetSkinName_1407CE310 status=cleaned name=GetSkinName subsys=animation
extern "C" DECOMP_NOINLINE const char* GetSkinName_1407CE310(Entity* self, int index)
{
    Studio* studio = GetStudio(self);
    if (!studio)
    {
        ScriptError_1408DDB70("Invalid skin index %i (total 0)\n", index);
        return "";
    }
    if (index < 0 || index > studio->header->numSkinFamilies)
    {
        ScriptError_1408DDB70("Invalid skin index %i (total %i)\n", index, studio->header->numSkinFamilies);
        return "";
    }
    if (!index)
        return "";
    Header* h = studio->header;
    return reinterpret_cast<const char*>(h) + h->SkinNames()[intptr_t(index) - 1];
}
