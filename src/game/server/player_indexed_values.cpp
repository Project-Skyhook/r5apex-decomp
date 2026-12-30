// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>


namespace PlayerValueHandle
{
// Keep the integer arguments live until the handle lookup completes.
static FORCEINLINE int ForwardInt(int value)
{
    return _mm_cvtsi128_si32(_mm_cvtsi32_si128(value));
}

struct Entity;
struct Entry
{
    Entity* entity;
    u32 serial;
    u8 reserved[36];
};
static_assert(sizeof(Entry) == 48, "Entity list entry size");
extern Entry g_Entries_14241F1A8[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle != 0xffffffff)
    {
        Entry& entry = g_Entries_14241F1A8[u16(handle)];
        if (entry.serial == (handle >> 16))
            return entry.entity;
    }
    return nullptr;
}

struct Owner
{
    u8 reserved[0x7a80];
    u32 primary;
    u32 secondary;
};
}
using namespace PlayerValueHandle;

extern "C" int LookupIndex_140BFA410(void*, bool*);

extern "C" void SetIndexedValue_140C191C0(Entity*, void*, int, int);

// @decomp va=0x140dd9b40 size=139 symbol=SetPlayerValue_140DD9B40 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetPlayerValue_140DD9B40(Owner* self, void* key, int value)
{
    bool secondary;
    int index = LookupIndex_140BFA410(key, &secondary);
    if (index >= 0)
    {
        Entity* target = Resolve(secondary ? self->secondary : self->primary);
        u64 ptr;
        _addcarry_u64(0, reinterpret_cast<u64>(target), 0, &ptr);
        target = reinterpret_cast<Entity*>(ptr);
        if (target)
            SetIndexedValue_140C191C0(target, key, ForwardInt(index), ForwardInt(value));
    }
}
