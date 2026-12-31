// @decomp-flags /volatile:iso
#include "tier0/memalloc.h"
#include "tier0/pointer_bits.h"
#include "game/server/weapon_clip_network.h"

namespace
{
#pragma pack(push, 4)
struct Slot
{
    s64 value;
};
#pragma pack(pop)

struct RawEntity
{
    void** m_pVtbl;       // +0x000
    byte pad008[0x50];
    s16 m_iEdict;         // +0x058
    byte pad05A[0xab6];
    s32 m_iFieldB10;      // +0xb10
    byte padB14[0x400];
    Slot m_slots[128];
    byte pad1314[0x0c];
};
static_assert(offsetof(RawEntity, m_slots) == 0xf14, "Slot table offset");
static_assert(sizeof(RawEntity) == 0x1320, "RawEntity size");

extern "C" void* FactoryMemset_14119FFD0(void*, int, size_t);
extern "C" void* ConstructEntity_140CE3770(void* ent, bool flag);
extern "C" void DestroyEntity_140CE49C0(void* ent);
extern "C" bool Init_140CE4CD0(void* ent, const char* name);
extern "C" void* g_Vtbl_141550780[];

static FORCEINLINE void* Allocate(size_t sz)
{
    void* storage = MemAlloc_Get()->AllocImpl(sz);
    FactoryMemset_14119FFD0(storage, 0, sz);
    return storage;
}
}

// @decomp va=0x140e56e10 size=379 symbol=EntityFactory_Create_140E56E10 status=cleaned name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* EntityFactory_Create_140E56E10(void*, const char* name)
{
    RawEntity* storage = static_cast<RawEntity*>(Allocate(sizeof(RawEntity)));
    RawEntity* ent = PointerOps::ThroughSimd(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(ent, false);
        ent->m_pVtbl = g_Vtbl_141550780;
        _ReadBarrier();
        ent->m_iFieldB10 = -1;
        _ReadBarrier();
        if (ent->m_iEdict != -1)
        {
            s64 idx = ent->m_iEdict;
            _InterlockedOr16(NetworkScript::g_entityList_14D4EC368->flags + 32 + idx, 0x200);
        }
        Slot* slot = ent->m_slots;
        for (s32 i = 0; i < 16; ++i)
        {
            slot[0].value = -1;
            slot[1].value = -1;
            _ReadBarrier();
            slot += 8;
            slot[-6].value = -1;
            slot[-5].value = -1;
            slot[-4].value = -1;
            slot[-3].value = -1;
            slot[-2].value = -1;
            slot[-1].value = -1;
        }
    }
    else
    {
        ent = nullptr;
    }
    if (!Init_140CE4CD0(ent, name))
    {
        if (ent)
        {
            DestroyEntity_140CE49C0(ent);
            MemAlloc_Get()->FreeImpl(ent);
        }
        goto finish;
    }
    if (!ent)
        goto finish;
    return reinterpret_cast<byte*>(ent) + 0x40;
finish:
    return nullptr;
}
