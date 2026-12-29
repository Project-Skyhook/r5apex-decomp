// Particle entity handle predicate helpers.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct EntInfo48
{
    void* entity;
    u32 serial;
    u8 pad0C[0x24];
};
static_assert(sizeof(EntInfo48) == 0x30, "EntInfo48 size");

struct PredVtbl310
{
    u8 pad[0x310];
    bool (*Check310)(void* self);
};

struct PredVtbl230
{
    u8 pad[0x230];
    bool (*Check230)(void* self);
};

struct PredVtbl5E8
{
    u8 pad[0x5e8];
    bool (*Check5E8)(void* self);
};
} // namespace

extern "C" EntInfo48 g_EntList_14241F1A8[];

static FORCEINLINE void* ResolveHandleCheck(u32 handle)
{
    u32 tmp;
    _addcarry_u32(0, handle, 0, &tmp);
    if (handle != 0xffffffffu)
    {
        EntInfo48& s = g_EntList_14241F1A8[static_cast<u16>(handle)];
        if (s.serial == (handle >> 16))
            return s.entity;
    }
    return nullptr;
}

// @decomp va=0x140b5e520 symbol=ParticleEnt_CheckParent5E8_140B5E520 status=cleaned name=shared_vfunc_b5e520 subsys=particles
extern "C" DECOMP_NOINLINE bool ParticleEnt_CheckParent5E8_140B5E520(u8* self)
{
    u8* ent = static_cast<u8*>(ResolveHandleCheck(*reinterpret_cast<u32*>(self + 0x310)));
    return ent && (*reinterpret_cast<PredVtbl5E8**>(ent))->Check5E8(ent);
}

// @decomp va=0x140bf54d0 symbol=ParticleEnt_CheckHandle67D4_140BF54D0 status=cleaned name=sub_140bf54d0 subsys=particles
extern "C" DECOMP_NOINLINE bool ParticleEnt_CheckHandle67D4_140BF54D0(u8* self)
{
    u8* ent = static_cast<u8*>(ResolveHandleCheck(*reinterpret_cast<u32*>(self + 0x67d4)));
    if (ent && (*reinterpret_cast<PredVtbl310**>(ent))->Check310(ent))
        return *reinterpret_cast<s32*>(ent + 0xb1c) == 2;
    return false;
}

// @decomp va=0x140bf4690 symbol=ParticleEnt_CheckHandle6EF8_140BF4690 status=cleaned name=sub_140bf4690 subsys=particles
extern "C" DECOMP_NOINLINE bool ParticleEnt_CheckHandle6EF8_140BF4690(u8* self)
{
    u8* ent = static_cast<u8*>(ResolveHandleCheck(*reinterpret_cast<u32*>(self + 0x6ef8)));
    return ent && (*reinterpret_cast<PredVtbl230**>(ent))->Check230(ent) && (static_cast<u8>(*reinterpret_cast<u32*>(ent + 0x64a8) >> 11) & 1u);
}
