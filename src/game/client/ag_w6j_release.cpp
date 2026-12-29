// Exact-matched client entity release helper (wave 6J).
#include "tier0/platform.h"

namespace AgW6jRelease
{
struct PtrVecRel
{
    void** entries;
    u8 pad08[0x10];
    s32 count;

    FORCEINLINE int Find(void* elem)
    {
        int i = 0;
        if (i >= count)
            return -1;
        void** cur = entries;
        for (; i < count; ++i, ++cur)
            if (*cur == elem)
                return i;
        return -1;
    }
};

extern "C"
{
    extern void** g_Tbl_16447AE00;
    extern PtrVecRel g_Vec_16447CA10;
    void* MemMove_14119E100(void*, const void*, size_t);
    void ReleaseBase_1406179B0(u8*);
}
} // namespace AgW6jRelease

using namespace AgW6jRelease;

// @decomp va=0x1406daca0 symbol=ReleaseEntity_6DACA0 status=cleaned name=sub_1406daca0 subsys=client_entities
extern "C" DECOMP_NOINLINE void ReleaseEntity_6DACA0(u8* networkable)
{
    s32 idx = *reinterpret_cast<s32*>(networkable + 0xaa8);
    if (idx >= 0)
        g_Tbl_16447AE00[idx] = nullptr;
    void* self = networkable - 0x18;
    PtrVecRel& vec = g_Vec_16447CA10;
    int found = vec.Find(self);
    if (found != -1)
    {
        s64 rem = vec.count - found - 1;
        if (rem > 0)
            MemMove_14119E100(&vec.entries[found], &vec.entries[found + 1], rem * sizeof(void*));
        --vec.count;
    }
    ReleaseBase_1406179B0(networkable);
}
