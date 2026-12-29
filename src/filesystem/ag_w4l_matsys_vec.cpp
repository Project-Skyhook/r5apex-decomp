// Source Engine materialsystem: pointer vector removal vfuncs.
#include "tier0/platform.h"
#include <cstring>

namespace AgW4lMatsysVec
{
struct PointerVector
{
    void** elements;
    size_t capacity;
    size_t growSize;
    int count;

    FORCEINLINE int Find(void* const& key) const
    {
        for (int i = 0; i < count; ++i)
        {
            if (elements[i] == key)
                return i;
        }
        return -1;
    }

    FORCEINLINE void Remove(int i)
    {
        ptrdiff_t move = count - i - 1;
        if (move > 0)
            memmove(&elements[i], &elements[i + 1], move * sizeof(void*));
        --count;
    }
};

struct CMatSys_Vecs
{
    u8 pad00[0x920];
    PointerVector vec920;
    PointerVector vec940;
};
} // namespace AgW4lMatsysVec

using namespace AgW4lMatsysVec;

// @decomp va=0x1403bdc40 symbol=CMaterialSystem_Remove920_1403BDC40 status=cleaned name=CMaterialSystem::vfunc_78 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSystem_Remove920_1403BDC40(CMatSys_Vecs* self, void* key)
{
    int idx = self->vec920.Find(key);
    if (idx != -1)
        self->vec920.Remove(idx);
}

// @decomp va=0x1403bdcf0 symbol=CMaterialSystem_Remove940_1403BDCF0 status=cleaned name=CMaterialSystem::vfunc_80 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSystem_Remove940_1403BDCF0(CMatSys_Vecs* self, void* key)
{
    int idx = self->vec940.Find(key);
    if (idx != -1)
        self->vec940.Remove(idx);
}
