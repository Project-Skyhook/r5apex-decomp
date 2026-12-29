#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Set
{
    int capacity, pad;
    void* entries[1];
};

extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" void QHullError_140588280(int, void*, void*);
extern "C" void SetPrint_140584480(void*, const char*, Set*);
extern "C" Set* NewSet_1405841B0(int);
extern "C" void* qhmem_ferr;

template<int Count>
__forceinline void CopyFixed(void**& src, void**& dst)
{
    void* entry;
    for (int j = 0; j < Count - 1; ++j)
    {
        entry = *src++;
        *dst++ = entry;
    }
    entry = *src++;
    *dst++ = entry;
}

template<bool IsTail>
__forceinline void CopyEntries(void**& src, void**& dst, int count)
{
    switch (count)
    {
    case 4:
        CopyFixed<4>(src, dst);
        break;
    case 3:
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        break;
    case 2:
        if (IsTail)
        {
            *dst++ = *src++;
            *dst++ = *src++;
        }
        else
            CopyFixed<2>(src, dst);
        break;
    case 1:
        *dst++ = *src++;
        break;
    case 0: break;
    default:
        memcpy(dst, src, count * sizeof(void*));
        dst += count;
        src += count;
    }
}
}

// @decomp va=0x140584280 symbol=qh_setnew_delnthsorted status=matched name=qh_setnew_delnthsorted subsys=physics
extern "C" DECOMP_NOINLINE Set* qh_setnew_delnthsorted(Set* set, int size, int nth, int extra)
{
    int tail = size - nth - 1;
    if (tail < 0)
    {
        QHullPrint_14058a1c0("qhull internal error (qh_setaddnth): nth %d is out-of-bounds for set:\n", nth);
        SetPrint_140584480(qhmem_ferr, "", set);
        QHullError_140588280(5, nullptr, nullptr);
    }
    Set* result = NewSet_1405841B0(size + extra - 1);
    *reinterpret_cast<int*>(&result->entries[result->capacity]) = size + extra;
    void** dst = result->entries + extra;
    void** src = set->entries;
    CopyEntries<false>(src, dst, nth);
    ++src;
    CopyEntries<true>(src, dst, tail);
    *dst = nullptr;
    return result;
}
