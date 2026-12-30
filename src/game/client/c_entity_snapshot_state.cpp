#include <intrin.h>
#include "tier0/platform.h"

namespace EntitySnapshot
{
struct Vector3
{
    float x, y, z;
};

struct CGlobalVars
{
    u8 m_pad00[0x10];
    float m_flCurTime; // +0x10
};

struct ISubObjVtbl
{
    u8 m_pad00[0x358];
    void (*OnDeactivated)(void* self);
};

struct ISubObj
{
    ISubObjVtbl* vtbl;
};

struct EntityState
{
    u8 m_pad00[0x18];
    ISubObj* m_pSub;         // +0x18 -> +0x18 of base (= self - 0x18)
    u8 m_pad20[0xE8];
    Vector3 m_vecCur;        // +0x108 (= self + 0xF0)
    u8 m_pad114[0x66C];
    u8 m_bFlag780;           // +0x780 (= self + 0x768)
    u8 m_pad781[0x283];
    Vector3 m_vecPrev;       // +0xA04 (= self + 0x9EC)
    float m_flLastTime;      // +0xA10 (= self + 0x9F8)
    u8 m_padA14[0x0C];
    s32 m_nActiveCount;      // +0xA20 (= self + 0xA08)
    u8 m_padA24[0x04];
    u8 m_bWasActive;         // +0xA28 (= self + 0xA10)
};

extern "C" CGlobalVars* g_pGlobals_14171F448;
extern "C" void Entity_BaseUpdate_14061B960(u8* self);
} // namespace EntitySnapshot

using namespace EntitySnapshot;

// @decomp va=0x140625f80 symbol=Entity_SnapshotState_140625F80 status=cleaned name=Entity_SnapshotState subsys=client_entities
extern "C" DECOMP_NOINLINE void Entity_SnapshotState_140625F80(u8* self)
{
    Entity_BaseUpdate_14061B960(self);
    EntityState* st = reinterpret_cast<EntityState*>(self - 0x18);
    st->m_vecPrev.x = st->m_vecCur.x;
    st->m_vecPrev.y = st->m_vecCur.y;
    st->m_vecPrev.z = st->m_vecCur.z;
    _ReadWriteBarrier();
    st->m_flLastTime = g_pGlobals_14171F448->m_flCurTime;
    if (st->m_bFlag780 && st->m_bWasActive && st->m_nActiveCount == 0)
    {
        st->m_bFlag780 = 0;
        reinterpret_cast<ISubObj*>(st)->vtbl->OnDeactivated(st);
    }
    st->m_bWasActive = (st->m_nActiveCount != 0) ? 1 : 0;
}
