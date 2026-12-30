// @decomp-flags /fp:precise
#include <intrin.h>
#include "tier0/platform.h"

namespace ClientTransition
{
struct VectorBits
{
    u32 x, y, z;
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
    u8 pad360[0x40];
    void (*OnTransition)(void*);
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
    VectorBits m_vecCur;        // +0x108 (= self + 0xF0)
    u8 m_pad114[0x66C];
    u8 m_bFlag780;           // +0x780 (= self + 0x768)
    u8 m_pad781[0x283];
    VectorBits m_vecPrev;       // +0xA04 (= self + 0x9EC)
    float m_flLastTime;      // +0xA10 (= self + 0x9F8)
    u8 m_padA14[0x0C];
    s32 m_nActiveCount;      // +0xA20 (= self + 0xA08)
    u8 m_padA24[0x04];
    u8 m_bWasActive;         // +0xA28 (= self + 0xA10)
    u8 padA29[0xaac - 0xa29];
    int state;
    u8 padAB0[4];
    float start;
    float end;
};

extern "C" CGlobalVars* g_pGlobals_14171F448;
extern "C" void Entity_BaseUpdate_14061B960(u8* self);
} // namespace ClientTransition

using namespace ClientTransition;

// @decomp va=0x1406d73c0 symbol=Entity_SnapshotTransition_1406D73C0 status=cleaned name=Entity_SnapshotTransition subsys=client_entities
extern "C" DECOMP_NOINLINE void Entity_SnapshotTransition_1406D73C0(u8* self)
{
    Entity_BaseUpdate_14061B960(self);
    EntityState* st = reinterpret_cast<EntityState*>(self - 0x18);
    u32 x = static_cast<volatile EntityState*>(st)->m_vecCur.x;
    auto* globals = g_pGlobals_14171F448;
    st->m_vecPrev.x = x;
    st->m_vecPrev.y = st->m_vecCur.y;
    st->m_vecPrev.z = st->m_vecCur.z;
    _ReadWriteBarrier();
    st->m_flLastTime = globals->m_flCurTime;
    if (st->m_bFlag780 && st->m_bWasActive && st->m_nActiveCount == 0)
    {
        st->m_bFlag780 = 0;
        reinterpret_cast<ISubObj*>(st)->vtbl->OnDeactivated(st);
        globals = g_pGlobals_14171F448;
    }
    st->m_bWasActive = (st->m_nActiveCount != 0) ? 1 : 0;
    _ReadWriteBarrier();
    if (st->state == 2 && st->start != st->end && st->end > globals->m_flCurTime)
        reinterpret_cast<ISubObj*>(st)->vtbl->OnTransition(st);
}
