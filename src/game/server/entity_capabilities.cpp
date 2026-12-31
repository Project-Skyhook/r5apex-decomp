#include "tier0/pointer_bits.h"
#include "tier0/index_bits.h"
#include <intrin.h>
#include "game/server/entity_handle_lookup.h"
// Server entity ObjectCaps overrides and parent capability inheritance.
#include "tier0/platform.h"

namespace ServerObjectCaps
{
struct ConVarValue
{
    u8 pad[0x6c];
    int nValue;
};
struct Entity
{
    void** methods;
    u8 pad[0xde - 8];
    s16 model;
    u8 pad2[0x310 - 0xe0];
    u32 parent;
    u8 pad3[0x5b4 - 0x314];
    u32 flags;
    u8 gap[0x624 - 0x5b8];
    int toggle;
};
struct Player : Entity
{
    u8 gap2[0x5e3c - sizeof(Entity)];
    u8 flag_5e3c;
};
struct Models { void** methods; };
using ServerHandles::Entry;

extern "C" Models* g_models_14D4EC360;
using ServerHandles::g_EntInfoList_14241F1A8;
extern "C" bool Check_140BEEF90(Entity*, float, float);
extern "C" ConVarValue* g_Var_1427AA338;
extern "C" ConVarValue* g_Var_142370FE8;

template<class Handle = u32>
static FORCEINLINE Entity* Resolve(Handle handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& entry = g_EntInfoList_14241F1A8[(u16)handle];
    return entry.serial == handle >> 16 ? reinterpret_cast<Entity*>(entry.entity) : nullptr;
}

template<class Handle>
static FORCEINLINE int ModelIndex(Entity* self)
{
    return self->model;
}

template<>
FORCEINLINE int ModelIndex<const u32&>(Entity* self)
{
    // Read the model field as a word before extending the signed index.
    u64 raw;
    _addcarry_u64(0, u16(self->model), 0, &raw);
    return s16(raw);
}

// Preserve the network field reference through slot and serial validation.
template<>
FORCEINLINE Entity* Resolve<const u32&>(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    int index = handle == ~0u ? 65535 : int(handle & 65535);
    Entry& entry = g_EntInfoList_14241F1A8[index];
    return entry.serial == handle >> 16 ? reinterpret_cast<Entity*>(entry.entity) : nullptr;
}

template<bool materialize = false, class Handle = u32, bool stageModel = false>
static FORCEINLINE u32 ObjectCaps(Entity* self)
{
    using GetModel = void* (*)(Models*, int);
    using ModelType = int (*)(Models*, void*);
    using Check = bool (*)(Entity*);
    using GetCaps = u32 (*)(Entity*);

    int modelIndex = materialize ? self->model : ModelIndex<Handle>(self);
    if (stageModel)
        modelIndex = IndexOps::ThroughCarry(modelIndex);
    u32 caps = 0;
    if (self->toggle)
        caps |= 1;

    auto* models = g_models_14D4EC360;
    if (stageModel)
        models = PointerOps::ThroughCarry(models);
    void* model = reinterpret_cast<GetModel>(models->methods[1])(models, modelIndex);
    bool brush = model && reinterpret_cast<ModelType>(g_models_14D4EC360->methods[12])(g_models_14D4EC360, model) == 1;
    if (!brush)
        caps |= 0x80;

    Entity* entity = self;
    if (materialize)
    {
        entity = PointerOps::ThroughCarry(self);
    }
    Entity* parent = Resolve<Handle>(entity->parent);
    if (parent && !reinterpret_cast<Check>(entity->methods[93])(entity))
    {
        u32 inherited = reinterpret_cast<GetCaps>(parent->methods[32])(parent);
        if (!brush)
            inherited &= 0x8f;
        else
            inherited &= 0x0f;
        if (reinterpret_cast<Check>(parent->methods[93])(parent))
            inherited |= 0x80;
        caps |= inherited;
    }
    return caps;
}
}
using namespace ServerObjectCaps;

// @decomp va=0x140cf87f0 symbol=ObjectCaps_140CF87F0 status=cleaned name=ObjectCaps_CF87F0 subsys=server_and_world
extern "C" __declspec(noinline) unsigned ObjectCaps_140CF87F0(Entity* self)
{
    return ObjectCaps(self);
}

// @decomp va=0x140d2abe0 symbol=ObjectCaps_140D2ABE0 status=cleaned name=ObjectCaps_D2ABE0 subsys=server_and_world
extern "C" __declspec(noinline) unsigned ObjectCaps_140D2ABE0(Entity* self)
{
    return (ObjectCaps(self) & ~0x80u) | 0x80000001u;
}

// @decomp va=0x140d8d630 symbol=ObjectCaps_140D8D630 status=cleaned name=ObjectCaps_D8D630 subsys=server_and_world
extern "C" __declspec(noinline) unsigned ObjectCaps_140D8D630(Entity* self)
{
    unsigned caps = ObjectCaps(self) | 0x40000000u;
    if (Check_140BEEF90(self, 35.0f, 128.0f))
        caps |= 1;
    return caps;
}

// @decomp va=0x140d8b650 symbol=ObjectCaps_140D8B650 status=cleaned name=ObjectCaps_D8B650 subsys=server_and_world
extern "C" __declspec(noinline) unsigned ObjectCaps_140D8B650(Entity* self)
{
    unsigned caps = ObjectCaps(self) | 0x40000000u;
    if ((static_cast<unsigned char>(self->flags >> 13) & 1) && Check_140BEEF90(self, 35.0f, 128.0f))
        caps |= 1;
    return caps;
}
// @decomp va=0x140dd90c0 symbol=Player_ObjectCaps_140DD90C0 status=cleaned name=CPlayer::vfunc_32 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 Player_ObjectCaps_140DD90C0(Player* self)
{
    u32 extra = self->flag_5e3c ? 0x80000000u : 0u;
    return (ObjectCaps<true>(self) & ~0x80u) | extra;
}

// @decomp va=0x140bbeff0 symbol=GlobalNonRewinding_ObjectCaps_140BBEFF0 status=cleaned name=CGlobalNonRewinding::vfunc_32 subsys=particles
extern "C" DECOMP_NOINLINE u32 GlobalNonRewinding_ObjectCaps_140BBEFF0(Entity* self)
{
    s32 caps = ObjectCaps<true>(self);
    if (g_Var_142370FE8->nValue)
        caps |= 0x80000000u;
    return caps;
}

// @decomp va=0x140e135c0 symbol=Team_ObjectCaps_140E135C0 status=cleaned name=CTeam::vfunc_32 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 Team_ObjectCaps_140E135C0(Entity* self)
{
    s32 caps = ObjectCaps<true>(self);
    if (g_Var_1427AA338->nValue)
        caps |= 0x80000000u;
    return caps;
}

// @decomp va=0x140deae40 symbol=SpotlightEnd_ObjectCaps_140DEAE40 status=cleaned name=CSpotlightEnd::vfunc_32 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 SpotlightEnd_ObjectCaps_140DEAE40(Entity* self)
{
    return (ObjectCaps<true>(self) & ~0x80u) | 0x80000000u;
}

// @decomp va=0x140c940c0 symbol=Item_ObjectCaps_140C940C0 status=cleaned name=CItem::vfunc_32 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 Item_ObjectCaps_140C940C0(Entity* self)
{
    return ObjectCaps<true>(self) | 0x40000001u;
}

// @decomp va=0x140d2a930 symbol=ObjectCaps_140D2A930 status=cleaned name=shared_vfunc_d2a930 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ObjectCaps_140D2A930(Entity* self)
{
    return ObjectCaps<true>(self) | 0x200u;
}

// @decomp va=0x140d8f290 symbol=PlayerResource_ObjectCaps_140D8F290 status=cleaned name=CPlayerResource::vfunc_32 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 PlayerResource_ObjectCaps_140D8F290(Entity* self)
{
    return ObjectCaps<true>(self) | 0x80000000u;
}

// @decomp va=0x140d4d3b0 symbol=Pushable_ObjectCaps_140D4D3B0 status=cleaned name=CPushable::vfunc_32 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 Pushable_ObjectCaps_140D4D3B0(Entity* self)
{
    return ObjectCaps<true>(self) | 4u;
}

// @decomp va=0x140dff210 symbol=ObjectCaps_140DFF210 status=cleaned name=ObjectCaps_DFF210 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ObjectCaps_140DFF210(Entity* self)
{
    u32 caps = ObjectCaps<true>(self);
    u32 flags = self->flags;
    caps |= 0x40000000u + ((flags >> 9) & 1);
    if (static_cast<byte>(flags >> 14) & 1)
        caps |= 0x20;
    return caps;
}

// @decomp va=0x140f803d0 size=327 symbol=ObjectCaps_140F803D0 status=cleaned name=ObjectCaps_F803D0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 ObjectCaps_140F803D0(Entity* self)
{
    u32 handle = *reinterpret_cast<const u32*>(reinterpret_cast<const byte*>(self) + 0x3a0);
    u32 extra = Resolve(handle) ? 0x80000000u : 0u;
    u32 caps = ObjectCaps<true>(self);
    return (caps & ~0x80u) | extra;
}

// @decomp va=0x140b62db0 symbol=ObjectCaps_140B62DB0 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE u32 ObjectCaps_140B62DB0(Entity* self)
{
    return ObjectCaps<true>(self) | 0x21u;
}

// @decomp va=0x140b59390 symbol=ObjectCaps_140B59390 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE u32 ObjectCaps_140B59390(Entity* self)
{
    return ObjectCaps<true>(self) | 0x100u;
}

// @decomp va=0x140e81800 symbol=AI_TestHull_ObjectCaps_140E81800 status=cleaned name=CAI_TestHull::vfunc_32 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 AI_TestHull_ObjectCaps_140E81800(Entity* self)
{
    return (ObjectCaps<true>(self) & ~0x80000280u) | 0x200u;
}

// @decomp va=0x140b38c20 symbol=ObjectCaps_140B38C20 status=cleaned name=ObjectCaps_B38C20 subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ObjectCaps_140B38C20(Entity* self)
{
    return ObjectCaps<true>(self) & ~0x80u;
}

// @decomp va=0x140d34260 size=494 symbol=ObjectCaps_140D34260 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ObjectCaps_140D34260(Entity* self)
{
    if (u8(self->flags >> 1) & 1)
        return ObjectCaps<false, const u32&>(self);
    return ObjectCaps<false, const u32&>(self) | 1u;
}

// @decomp va=0x140c943f0 size=487 symbol=ObjectCaps_140C943F0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE u32 ObjectCaps_140C943F0(Entity* self)
{
    if (self->toggle & 0xe0)
        return ObjectCaps<false, const u32&, true>(self) | 0x40000001u;
    return (ObjectCaps<false, const u32&, true>(self) & ~0x3fu) | 0x40000000u;
}

// @decomp va=0x140b6c970 symbol=ObjectCaps_140B6C970 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE u32 ObjectCaps_140B6C970(Entity* self)
{
    const u32 flags = static_cast<u8>(self->flags >> 15);
    const u32 adjustedFlags = IndexOps::ThroughSimd((flags ^ 1u) + 1u);
    const u32 extra = (0u - adjustedFlags) << 31;
    return (ObjectCaps<true, const u32&>(self) & ~0x80u) | extra;
}
