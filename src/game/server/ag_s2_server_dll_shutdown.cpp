// CServerGameDLL::LevelShutdown: tears down non-preserved entities, cleans registered systems, and resets global state.
#include "tier0/platform.h"

namespace ServerGameDLLShutdown
{
struct BaseEntity
{
    void** vtbl;
    u32 m_hRef;     // +0x08
    byte pad0C[0x224];
    u32 m_iEFlags;  // +0x230
};

struct EntInfo
{
    BaseEntity* m_pEntity; // +0x00
    u32 m_SerialNumber;    // +0x08
    u32 m_pad0C;
    EntInfo* m_pPrev;      // +0x10
    EntInfo* m_pNext;      // +0x18
    byte pad20[0x10];
};
static_assert(sizeof(EntInfo) == 0x30, "EntInfo size");

struct SystemVec
{
    void** m_pMemory;
    s64 m_Capacity;
    s64 m_GrowSize;
    s32 m_Size;
};

struct SubState
{
    byte pad00[0x6c];
    s32 m_nState;
};

struct GlobalState
{
    byte pad00[0x48];
    SubState* m_pSub;
};

struct IServerSystem
{
    void** vtbl;
};

extern "C" u8 g_bFlag_14D4ECBDC;
extern "C" u8 g_bFlag_14D4E6F1B;
extern "C" EntInfo* g_pFirstEnt_14271F1A8;
extern "C" EntInfo g_EntInfoList_14241F1A8[];
extern "C" s32 g_nCount_165C55768;
extern "C" SystemVec g_Systems_142371A98;
extern "C" GlobalState* g_pGlobalState_14D4ECBE8;
extern "C" IServerSystem* g_pSystem_14232C938;
extern "C" void CleanupItem_1403CC600(void* item);

using TermFn = void (*)(BaseEntity*);
using ResetFn = void (*)(IServerSystem*, u32);
} // namespace ServerGameDLLShutdown

// @decomp va=0x140d56b20 symbol=CServerGameDLL_LevelShutdown_140D56B20 status=cleaned name=CServerGameDLL::vfunc_4 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameDLL_LevelShutdown_140D56B20(void*)
{
    using namespace ServerGameDLLShutdown;
    if (g_bFlag_14D4ECBDC)
        return;

    g_nCount_165C55768 = 0;
    for (BaseEntity* ent = g_pFirstEnt_14271F1A8 ? g_pFirstEnt_14271F1A8->m_pEntity : nullptr; ent; )
    {
        if (!(u8(ent->m_iEFlags >> 1) & 1))
            reinterpret_cast<TermFn>(ent->vtbl[0xe8 / 8])(ent);

        u32 idx = ent->m_hRef == 0xffffffffu ? 0xffffu : (ent->m_hRef & 0xffffu);
        EntInfo* info = &g_EntInfoList_14241F1A8[idx];
        EntInfo* next = info ? info->m_pNext : nullptr;
        ent = next ? next->m_pEntity : nullptr;
    }

    s32 count = g_Systems_142371A98.m_Size;
    for (s64 i = 0; i < count; ++i)
        CleanupItem_1403CC600(g_Systems_142371A98.m_pMemory[i]);

    g_bFlag_14D4E6F1B = 0;
    if (g_pGlobalState_14D4ECBE8->m_pSub->m_nState == 0)
        reinterpret_cast<ResetFn>(g_pSystem_14232C938->vtbl[0x80 / 8])(g_pSystem_14232C938, 0);
}
