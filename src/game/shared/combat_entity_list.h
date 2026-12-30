#pragma once
#include "tier1/utlvector.h"

namespace CombatEntityList
{
template<class Entity>
static FORCEINLINE void FastRemove(CUtlVector<Entity*>& list, int index)
{
    if (index != -1 && list.Count() > 0)
    {
        if (index != list.Count() - 1)
            list[index] = list[list.Count() - 1];
        --list.m_Size;
    }
}
}
