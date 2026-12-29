// Source Engine files_and_rpak: locked input row clear and CUtlVector<u16> grow-at-tail helpers.
#include "tier0/platform.h"
#include <cstring>

namespace AgW4lFilesExact
{
struct UtlVec16
{
    u16* m_pMem;
    s64 m_nAlloc;
    s64 m_nGrow;
    s32 m_nSize;
};

extern "C"
{
    void sub_1403a6e30(UtlVec16* vec, s32 count);
    void* MoveBytes_14119E100(void* dst, const void* src, size_t n);
    extern void (*g_pfnLock_1412969c0)(void* m);
    extern void (*g_pfnUnlock_1412969b0)(void* m);
}

struct ScopedMutex_3a0
{
    void* m;
    __forceinline ScopedMutex_3a0(void* p) : m(p) { g_pfnLock_1412969c0(m); }
    __forceinline ~ScopedMutex_3a0() { g_pfnUnlock_1412969b0(m); }
};
} // namespace AgW4lFilesExact

using namespace AgW4lFilesExact;

// @decomp va=0x1403a0350 symbol=InputRow_ClearRange_1403A0350 status=cleaned name=sub_1403a0350 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void InputRow_ClearRange_1403A0350(u8* self, s32 start, s32 end)
{
    ScopedMutex_3a0 lock(self + 0x140);
    memset(reinterpret_cast<u32*>(self + 0x48) + static_cast<s64>(self[0x1A]) * 36 + start,
           0,
           static_cast<size_t>(end - start + 1) * sizeof(u32));
}

// @decomp va=0x1403a6af0 symbol=UtlVec16_GrowAtTail_1403A6AF0 status=cleaned name=sub_1403a6af0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s32 UtlVec16_GrowAtTail_1403A6AF0(UtlVec16* vec, s32 count)
{
    s32 oldSize = vec->m_nSize;
    if (count)
    {
        sub_1403a6e30(vec, count);
        s64 tail = vec->m_nSize - oldSize - count;
        if (tail > 0 && count > 0)
            MoveBytes_14119E100(vec->m_pMem + static_cast<s64>(oldSize + count), vec->m_pMem + oldSize, static_cast<size_t>(tail) * 2);
    }
    return oldSize;
}
