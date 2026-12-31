#include "tier1/utlvector.h"
#include <string.h>

namespace
{
struct GameSystem;
extern "C" CUtlVector<GameSystem*> g_Systems_142371A98;
extern "C" CUtlVector<GameSystem*> g_FrameSystems_142364E80;
extern "C" u8 g_RttiSource_142896048[];
extern "C" u8 g_RttiFrameSystem_142895950[];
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

// @decomp va=0x140bbf470 symbol=RemoveSystemFromLists_140BBF470 status=cleaned name=RemoveSystemFromLists subsys=particles
extern "C" DECOMP_NOINLINE void RemoveSystemFromLists_140BBF470(GameSystem* system)
{
    RemoveSystem(g_Systems_142371A98, system);
    if (DynamicCast_14119FA5C(system, 0, g_RttiSource_142896048, g_RttiFrameSystem_142895950, 0))
        RemoveSystem(g_FrameSystems_142364E80, system);
}
