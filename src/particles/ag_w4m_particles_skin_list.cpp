// Particle entity skin lookup and ordered list removal helpers.
#include "tier0/platform.h"
#include <string.h>

namespace AgW4mPartB
{
struct Models { void** methods; };
extern "C" Models* models_14D4EC360;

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
struct Studio { void* reserved; Header* header; };
struct AnimEnt
{
    byte pad[0xde];
    short model;
    byte pad2[0xfd8 - 0xe0];
    Studio* studio;
};
extern "C" void LockHeader_140B4F170(AnimEnt*);

static FORCEINLINE Studio* GetStudio(AnimEnt* self)
{
    if (!self->studio)
    {
        int idx = self->model;
        if (reinterpret_cast<void* (*)(Models*, int)>(models_14D4EC360->methods[1])(models_14D4EC360, idx))
            LockHeader_140B4F170(self);
    }
    return self->studio;
}

struct EntPtrList
{
    void** entries;
    byte pad[16];
    int count;

    FORCEINLINE int Find(void* item)
    {
        int index = 0;
        if (index >= count)
            return -1;
        void** iter = entries;
        for (; index < count; ++index, ++iter)
            if (*iter == item)
                return index;
        return -1;
    }
};

struct DelItem { void (**vtbl)(DelItem*, int); };
extern "C" EntPtrList g_Items_165DB2540;
extern "C" void* Move_14119E100(void*, const void*, size_t);
} // namespace AgW4mPartB

using namespace AgW4mPartB;

// @decomp va=0x140b51c60 symbol=Particle_LookupSkin_140B51C60 status=cleaned name=sub_140b51c60 subsys=particles
extern "C" DECOMP_NOINLINE int Particle_LookupSkin_140B51C60(AnimEnt* self, const char* name)
{
    Studio* studio = GetStudio(self);
    if (!studio || !studio->header)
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

// @decomp va=0x140f63c90 symbol=Particle_RemoveAndDelete_140F63C90 status=cleaned name=sub_140f63c90 subsys=particles
extern "C" DECOMP_NOINLINE void Particle_RemoveAndDelete_140F63C90(DelItem* self)
{
    int index = g_Items_165DB2540.Find(self);
    if (index != -1)
    {
        s64 remaining = g_Items_165DB2540.count - index - 1;
        if (remaining > 0)
            Move_14119E100(&g_Items_165DB2540.entries[index], &g_Items_165DB2540.entries[index + 1], remaining * sizeof(void*));
        --g_Items_165DB2540.count;
    }
    if (self)
        (*self->vtbl)(self, 1);
}
