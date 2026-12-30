// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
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
    extern s32 g_Mode_1655B9644;
    extern s32 g_Id_1655B9660;
    void Stop_14095B420(void*);
    void SetMode_140956660(int);
    extern PtrVecRel g_Vec_16434DBD8;
    void* MemMove_14119E100(void*, const void*, size_t);
    void ReleaseBase_1406179B0(u8*);
}
}

// @decomp va=0x1405e1720 symbol=ReleaseEntity_1405E1720 status=cleaned name=ReleaseEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void ReleaseEntity_1405E1720(u8* networkable)
{
    void* entry = *reinterpret_cast<void**>(networkable + 0x9f0);
    if (entry)
    {
        g_Mode_1655B9644 = 3;
        g_Id_1655B9660 = *reinterpret_cast<s32*>(networkable + 0x20);
        Stop_14095B420(entry);
        SetMode_140956660(2);
    }
    void* self = networkable - 0x18;
    PtrVecRel& vec = g_Vec_16434DBD8;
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
