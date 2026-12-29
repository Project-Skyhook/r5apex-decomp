// CleanupEntities: clears flagged entity slots, flushes deferred queues, and invokes critical-section cleanup callbacks.
#include "tier0/platform.h"

namespace ClearListD67BC0
{
struct Entity
{
    byte pad00[0x230];
    u32 m_iEFlags; // +0x230
};

struct Slot
{
    Entity* m_pEntity; // +0x00
    byte pad08[0x18];
};

struct Manager
{
    byte pad00[0x10];
    Slot* m_pSlots;    // +0x10
    byte pad18[0x20];
    s32 m_nSlots;      // +0x38
};

struct QueueObj
{
    void** vtbl;
};

struct GlobalMgr
{
    void* p0; // +0x00
    void* p8; // +0x08
};

extern "C" GlobalMgr* g_pGlobalMgr_14172C018;
extern "C" void* g_CritSec_165789460;
extern "C" QueueObj** g_ppCleanup_165C55750;
extern "C" s32 g_nCleanupCount_165C55768;
extern "C" void (*__imp_EnterCriticalSection_1412969C0)(void*);
extern "C" void (*__imp_LeaveCriticalSection_1412969B0)(void*);
extern "C" void FlushQueues_140D7A070();
extern "C" void CleanupMgr_140F62C00();

using RunFn = void (*)(QueueObj*);
} // namespace ClearListD67BC0

// @decomp va=0x140d67bc0 symbol=CleanupEntities_140D67BC0 status=cleaned name=sub_140d67bc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CleanupEntities_140D67BC0(ClearListD67BC0::Manager* self)
{
    using namespace ClearListD67BC0;
    for (s32 i = 0; i < self->m_nSlots; ++i)
    {
        Entity* ent = self->m_pSlots[i].m_pEntity;
        if (ent && (ent->m_iEFlags & 1))
            self->m_pSlots[i].m_pEntity = nullptr;
    }
    FlushQueues_140D7A070();
    if (g_pGlobalMgr_14172C018 && g_pGlobalMgr_14172C018->p0 && g_pGlobalMgr_14172C018->p8)
        CleanupMgr_140F62C00();

    __imp_EnterCriticalSection_1412969C0(&g_CritSec_165789460);
    for (s32 i = 0; i < g_nCleanupCount_165C55768; ++i)
    {
        QueueObj* obj = g_ppCleanup_165C55750[i];
        reinterpret_cast<RunFn>(obj->vtbl[0])(obj);
    }
    g_nCleanupCount_165C55768 = 0;
    __imp_LeaveCriticalSection_1412969B0(&g_CritSec_165789460);
}
