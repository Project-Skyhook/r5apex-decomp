// @decomp-flags /d2SSAOptimizer-
#include "game/server/entity_slot_handle.h"

namespace
{
struct Player
{
    u8 reserved[0x7a80];
    ServerHandles::SlotHandle primary;
    ServerHandles::SlotHandle secondary;
};
extern "C" int LookupIndex_140BFA410(const char*, bool*);
extern "C" bool SetNetVarEntity_140C19690(u8*, const char*, int, u8*);
extern "C" bool SetNetVarFloat_140C19290(u8*, const char*, int, float);
extern "C" bool SetNetVarRange_140C193C0(u8*, const char*, int, float, float);

// Keep both arguments live across the player handle lookup.
static FORCEINLINE int ForwardIndex(int index)
{
    return _mm_cvtsi128_si32(_mm_cvtsi32_si128(index));
}

static FORCEINLINE u8* ForwardEntity(u8* entity)
{
    auto bits = _mm_cvtsi64_si128(reinterpret_cast<u64>(entity));
    return reinterpret_cast<u8*>(_mm_cvtsi128_si64(bits));
}

static FORCEINLINE u8* Resolve(Player* self, bool secondary)
{
    ServerHandles::SlotHandle handle = {secondary ? self->secondary.index : self->primary.index};
    auto target = handle.Resolve<false>();
    _ReadWriteBarrier();
    return target;
}
}

// @decomp va=0x140dd9dd0 size=139 symbol=SetPlayerEntity_140DD9DD0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetPlayerEntity_140DD9DD0(Player* self, const char* name, u8* entity)
{
    bool secondary;
    int index = LookupIndex_140BFA410(name, &secondary);
    if (index >= 0)
        if (auto target = Resolve(self, secondary))
            SetNetVarEntity_140C19690(target, name, ForwardIndex(index), ForwardEntity(entity));
}

// @decomp va=0x140dd9bd0 size=139 symbol=SetPlayerFloat_140DD9BD0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetPlayerFloat_140DD9BD0(Player* self, const char* name, float value)
{
    bool secondary;
    const int index = LookupIndex_140BFA410(name, &secondary);
    unsigned bits;
    _addcarry_u32(0, index, 0, &bits);
    const int validatedIndex = static_cast<int>(bits);
    if (validatedIndex >= 0)
    {
        if (auto target = Resolve(self, secondary))
        {
            _ReadWriteBarrier();
            SetNetVarFloat_140C19290(target, name, index, value);
        }
    }
}

// @decomp va=0x140dd9c60 size=158 symbol=SetPlayerRange_140DD9C60 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetPlayerRange_140DD9C60(Player* self, const char* name, float first, float last)
{
    bool secondary;
    const int index = LookupIndex_140BFA410(name, &secondary);
    unsigned bits;
    _addcarry_u32(0, index, 0, &bits);
    const int validatedIndex = static_cast<int>(bits);
    if (validatedIndex >= 0)
    {
        if (auto target = Resolve(self, secondary))
        {
            _ReadWriteBarrier();
            SetNetVarRange_140C193C0(target, name, index, first, last);
        }
    }
}
