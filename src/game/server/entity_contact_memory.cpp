// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct CEntInfo48
{
    u8* m_pEntity;          // +0x00
    s32 m_SerialNumber;     // +0x08
    u8 pad0C[0x24];
};

extern "C" CEntInfo48 g_EntList_14241F1A8[];

extern "C" u8* AI_FirstContact_140F02250(u8*, u64*);
extern "C" u8* AI_NextContact_140F02310(u8*, u64*);
extern "C" void UpdateEnemyMemory_140E94180(u8*, u8*, u8*, int, u8*);

static inline u8* ResolveHandle(u32 h)
{
    if (h == ~0u || g_EntList_14241F1A8[u16(h)].m_SerialNumber != (h >> 16))
        return nullptr;
    return g_EntList_14241F1A8[u16(h)].m_pEntity;
}
}

// @decomp va=0x140cb59a0 size=165 symbol=Entity_NotifyAllHandles_140CB59A0 status=cleaned name=NotifyAllHandles subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_NotifyAllHandles_140CB59A0(u8* self, u8* target)
{
    u8* map = *reinterpret_cast<u8**>(self + 0x5cd0);
    u64 state;
    u8* it = AI_FirstContact_140F02250(map, &state);
    while (it != nullptr)
    {
        u8* ent = ResolveHandle(*reinterpret_cast<u32*>(it));
        UpdateEnemyMemory_140E94180(target, ent, it + 4, 4, self);
        it = AI_NextContact_140F02310(map, &state);
    }
}
