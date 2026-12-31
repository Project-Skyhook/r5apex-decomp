#include "tier1/utlvector.h"
#include <string.h>

namespace
{
struct GameSystem;
extern "C" CUtlVector<GameSystem*> g_Systems_142319240;
extern "C" CUtlVector<GameSystem*> g_FrameSystems_1422E4E38;
extern "C" u8 g_RttiSource_1428895E0[];
extern "C" u8 g_RttiFrameSystem_142889530[];
extern "C" void* DynamicCast_14119FA5C(void*, s32, void*, void*, s32);

static FORCEINLINE int FindSystem(const CUtlVector<GameSystem*>& list, GameSystem* system)
{
    for (int i = 0; i < list.Count(); ++i)
        if (list[i] == system)
            return i;
    return -1;
}

static FORCEINLINE void RemoveSystem(CUtlVector<GameSystem*>& list, GameSystem* system)
{
    const int index = FindSystem(list, system);
    if (index == -1)
        return;
    const s64 tail = list.Count() - index - 1;
    if (tail > 0)
        memmove(list.Base() + index, list.Base() + (index + 1), static_cast<size_t>(tail) * sizeof(GameSystem*));
    --list.m_Size;
}
}

// @decomp va=0x14083b410 symbol=RemoveSystemFromLists_14083B410 status=cleaned name=RemoveSystemFromLists subsys=client_entities
extern "C" DECOMP_NOINLINE void RemoveSystemFromLists_14083B410(GameSystem* system)
{
    RemoveSystem(g_Systems_142319240, system);
    if (DynamicCast_14119FA5C(system, 0, g_RttiSource_1428895E0, g_RttiFrameSystem_142889530, 0))
        RemoveSystem(g_FrameSystems_1422E4E38, system);
}
