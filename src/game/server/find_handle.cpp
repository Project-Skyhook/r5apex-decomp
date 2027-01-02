#include "tier0/platform.h"

namespace
{
struct EntInfo
{
    void* m_pEntity;
    s32 m_SerialNumber;
    u8 pad[36];
};

struct CHandle
{
    u32 m_Index;
};

struct HandleVec
{
    CHandle* m_pMemory;
    u8 pad08[0x10];
    s32 m_nCount;
};

extern "C" EntInfo g_Entries_14241F1A8[];

static __forceinline void* HandleGet(const CHandle& h)
{
    if (h.m_Index == 0xFFFFFFFFu)
        return nullptr;
    const auto& entry = g_Entries_14241F1A8[h.m_Index & 65535u];
    return entry.m_SerialNumber == s32(h.m_Index >> 16) ? entry.m_pEntity : nullptr;

}
}

// @decomp va=0x140c7c040 size=162 status=cleaned symbol=FindHandle_140C7C040
extern "C" DECOMP_NOINLINE s32 FindHandle_140C7C040(HandleVec* self, CHandle* pTarget)
{
    for (s32 i = 0; i < self->m_nCount; ++i)
    {
        void* target = HandleGet(*pTarget);
        void* cur = HandleGet(self->m_pMemory[i]);
        if (cur == target)
            return i;
    }
    return -1;
}
