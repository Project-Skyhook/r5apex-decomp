// Client entities (< 200 B): entity handle team comparisons, 3-element key sort,
// state table field setter, and handle-dispatched virtual query.
#include "tier0/platform.h"

namespace AgW1cEntities
{

struct EntityHandle
{
    u16 index;
    u16 serial;
};

struct EntInfo
{
    u8* entity;
    u32 serial;
    u8 pad0C[0x14];
};

struct EntVtbl2C0
{
    u8 pad00[0x2c0];
    u32 (*GetTeam)(void* self);
};

struct Vtbl128
{
    u8 pad00[0x128];
    u8 (*Func)(void* self);
};

struct Target4B8Vtbl
{
    u8 pad00[0x4b8];
    bool (*CheckReady)(void* self);
};

struct Target4B8
{
    Target4B8Vtbl* vtbl;
    u8 pad08[0x3a8a];
    u8 m_bActive;
};

struct State622Entry
{
    u32 bits;
    u32 pad[3];
};

extern "C"
{
    extern EntityHandle g_HandleA_14172E9CC;
    extern EntityHandle g_HandleB_141732B04;
    extern EntInfo g_EntList_141F33F58[];
    extern u16 g_SortKeys_164C7C9C0[];
    extern State622Entry g_State622_1643F2B60[];

    bool CompareTeam_14082D8A0(u32 a, u32 b);
}

static __forceinline u8* ResolveHandle(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntInfo* info = &g_EntList_141F33F58[static_cast<u16>(h)];
    if (info->serial != (h >> 16))
        return nullptr;
    return info->entity;
}

static __forceinline s32 CompareEntityHandle(u8* self, EntityHandle* handle)
{
    u8* other;
    if (*reinterpret_cast<u32*>(handle) == 0xffffffffu)
    {
        other = nullptr;
    }
    else
    {
        EntInfo* info = &g_EntList_141F33F58[handle->index];
        if (info->serial == handle->serial)
            other = info->entity;
        else
            other = nullptr;
    }
    if (!self || !other)
        return 0;

    u32 team = reinterpret_cast<EntVtbl2C0*>(*reinterpret_cast<void**>(self))->GetTeam(self);
    if (team <= 1)
        return 0;

    return CompareTeam_14082D8A0(team, *reinterpret_cast<u32*>(other + 0x3f0)) ? -1 : 1;
}

} // namespace AgW1cEntities

using namespace AgW1cEntities;

// @decomp va=0x14071bb40 symbol=CompareEntHandleA_14071BB40 status=cleaned name=sub_14071bb40 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 CompareEntHandleA_14071BB40(u8* self)
{
    return CompareEntityHandle(self, &g_HandleA_14172E9CC);
}

// @decomp va=0x14071bbc0 symbol=CompareEntHandleB_14071BBC0 status=cleaned name=sub_14071bbc0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 CompareEntHandleB_14071BBC0(u8* self)
{
    return CompareEntityHandle(self, &g_HandleB_141732B04);
}

// @decomp va=0x14091d110 symbol=Sort3ByKey_14091D110 status=cleaned name=sub_14091d110 subsys=client_entities
extern "C" DECOMP_NOINLINE void Sort3ByKey_14091D110(u16* a, u16* b, u16* c)
{
    u16* keys = reinterpret_cast<u16*>(reinterpret_cast<u8*>(g_SortKeys_164C7C9C0) + 0x12df0);
    if (keys[*b] < keys[*a])
    {
        u16 t = *b;
        *b = *a;
        *a = t;
    }
    if (keys[*c] < keys[*b])
    {
        u16 t = *c;
        *c = *b;
        *b = t;
        if (*b < 0 || keys[*b] < keys[*a])
        {
            u16 t2 = *b;
            *b = *a;
            *a = t2;
        }
    }
}

// @decomp va=0x140622fb0 symbol=SetState622Field_140622FB0 status=cleaned name=sub_140622fb0 subsys=client_entities
extern "C" DECOMP_NOINLINE void SetState622Field_140622FB0(u8* self, u32 val)
{
    if (val != self[0x451])
    {
        u16 slot = *reinterpret_cast<u16*>(self + 0x742);
        self[0x451] = static_cast<u8>(val);
        g_State622_1643F2B60[slot].bits = (g_State622_1643F2B60[slot].bits & 0xfffffe1fu) | ((val & 0xfu) << 5);
    }
}

// @decomp va=0x140693b70 symbol=SharedHandleVtbl128_140693B70 status=cleaned name=shared_vfunc_693b70 subsys=client_entities
extern "C" DECOMP_NOINLINE u8 SharedHandleVtbl128_140693B70(u8* self)
{
    u8* ent = ResolveHandle(*reinterpret_cast<u32*>(self + 0x108));
    if (ent)
    {
        u8* iface = ent + 0x10;
        return reinterpret_cast<Vtbl128*>(*reinterpret_cast<void**>(iface))->Func(iface);
    }
    return self[0x430];
}

// @decomp va=0x140628540 symbol=CBaseViewModel_vfunc135_140628540 status=cleaned name=C_BaseViewModel::vfunc_135 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CBaseViewModel_vfunc135_140628540(u8* self)
{
    Target4B8* target = reinterpret_cast<Target4B8*>(ResolveHandle(*reinterpret_cast<u32*>(self + 0x16d8)));
    if (target && target->vtbl->CheckReady(target) && target->m_bActive)
        return true;
    return false;
}
