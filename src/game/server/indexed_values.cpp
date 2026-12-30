// Server indexed entity table value forwarding helpers.
#include "tier0/platform.h"
#include <intrin.h>


namespace ServerHandle
{
// Keep the lookup result live while resolving the entity handle.
template<class T>
static FORCEINLINE T Hold(T value)
{
    u32 result;
    _addcarry_u32(0, value, 0, &result);
    return static_cast<T>(result);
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
    u8 reserved[0x49c];
    u32 handle;

    Entity* GetEntity() const
    {
        if (handle == 0xffffffff)
            return nullptr;
        Entry* entry = &g_Entries_14241F1A8[handle & 0xffffu];
        return entry->serial == (handle >> 16) ? entry->entity : nullptr;
    }
};
}
using namespace ServerHandle;

extern "C" int LookupIndex_140B62790(Owner*, void*);

extern "C" void SetIndexedValue_140C191C0(Entity*, void*, int, int);

// @decomp va=0x140d0c2b0 symbol=ForwardValue_140D0C2B0 status=cleaned name=ForwardValue subsys=server_and_world
extern "C" DECOMP_NOINLINE void ForwardValue_140D0C2B0(Owner* self, void* key, int value)
{
    int index = Hold(LookupIndex_140B62790(self, key));
    if (index >= 0)
        SetIndexedValue_140C191C0(Resolve(Hold(self->handle)), key, index, value);
}

extern "C" void SetIndexedValue_140C19690(Entity*, void*, int, void*);

// @decomp va=0x140d0c4d0 symbol=ForwardValue_140D0C4D0 status=cleaned name=ForwardValue subsys=server_and_world
extern "C" DECOMP_NOINLINE void ForwardValue_140D0C4D0(Owner* self, void* key, void* value)
{
    int index = Hold(LookupIndex_140B62790(self, key));
    if (index >= 0)
        SetIndexedValue_140C19690(Resolve(Hold(self->handle)), key, index, value);
}

extern "C" void SetIndexedValue_140C19290(Entity*, void*, int, float);

// @decomp va=0x140d0c320 symbol=ForwardValue_140D0C320 status=cleaned name=ForwardValue subsys=server_and_world
extern "C" DECOMP_NOINLINE void ForwardValue_140D0C320(Owner* self, void* key, float value)
{
    int index = Hold(LookupIndex_140B62790(self, key));
    if (index >= 0)
        SetIndexedValue_140C19290(Resolve(Hold(self->handle)), key, index, value);
}

extern "C" void SetIndexedValue_140C193C0(Entity*, void*, int, float, float);

// @decomp va=0x140d0c390 symbol=ForwardValue_140D0C390 status=cleaned name=ForwardValue subsys=server_and_world
extern "C" DECOMP_NOINLINE void ForwardValue_140D0C390(Owner* self, void* key, float target, float duration)
{
    int index = LookupIndex_140B62790(self, key);
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(index)) >= 0)
        SetIndexedValue_140C193C0(self->GetEntity(), key, index, target, duration);
}
