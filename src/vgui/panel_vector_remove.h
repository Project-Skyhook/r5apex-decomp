#pragma once

#include "tier1/utlvector.h"

namespace
{
extern "C" void* Move_14119E100(void*, const void*, size_t);

template<class T, class Key>
static FORCEINLINE int FindIndex(const CUtlVector<T>& list, Key key)
{
    for (int n = 0; n < list.Count(); ++n)
    {
        if (list[n] == key)
            return n;
    }
    return -1;
}

template<class T, class Key>
static FORCEINLINE void FindAndRemove(CUtlVector<T>& list, Key key)
{
    int index = FindIndex<T, Key>(list, key);
    if (index == -1)
        return;

    s64 tail = list.Count() - index - 1;
    if (tail > 0)
        Move_14119E100(&list[index], &list[index + 1], size_t(tail) * sizeof(T));
    --list.m_Size;
}
}
