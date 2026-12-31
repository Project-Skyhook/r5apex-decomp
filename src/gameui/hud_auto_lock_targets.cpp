// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct MapVec
{
    u8* m_pData;                                     // +0x00
    u8 pad08[0x318];
    s64 m_nCount;                                    // +0x320
};

struct MapObj
{
    u8 pad00[0x08];
    void* m_pSrc;                                    // +0x08
    MapVec* m_pVec;                                  // +0x10
};

extern "C" bool Func_1409F5060(void* weapon, void* entity);
extern "C" void TargetState_1409F8DD0(void* weapon, void* entity, void* out);
extern "C" void UtlVecExt48_EnsureAndInc(MapVec*);
}

// @decomp va=0x14095d4a0 size=162 status=cleaned name=CacheAutoLockTarget subsys=hud_and_rui symbol=CacheAutoLockTarget_14095D4A0
extern "C" DECOMP_NOINLINE bool CacheAutoLockTarget_14095D4A0(MapObj* self, void* key)
{
    MapVec* vec = self->m_pVec;
    for (s32 i = 0; i < vec->m_nCount; ++i)
    {
        if (*reinterpret_cast<void**>(vec->m_pData + static_cast<s64>(i) * 0x30) == key)
            return true;
    }
    if (Func_1409F5060(self->m_pSrc, key))
    {
        struct Item30 { float lanes[12]; };
        Item30 item;
        TargetState_1409F8DD0(self->m_pSrc, key, &item);
        MapVec* dst = self->m_pVec;
        s64 idx = dst->m_nCount;
        UtlVecExt48_EnsureAndInc(dst);
        auto* output = *reinterpret_cast<u8* volatile*>(&dst->m_pData) + idx * 0x30;
        auto* destination = reinterpret_cast<float*>(output);
        auto* source = item.lanes;
        auto lane0 = _mm_loadu_ps(source);
        auto lane1 = _mm_loadu_ps(source + 4);
        _ReadWriteBarrier();
        _mm_storeu_ps(destination, lane0);
        auto lane2 = _mm_loadu_ps(source + 8);
        _mm_storeu_ps(destination + 4, lane1);
        _mm_storeu_ps(destination + 8, lane2);
    }
    return true;
}
