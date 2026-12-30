#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct CycleSync
{
    u32 handle;
};
struct Entity
{
    struct Methods
    {
        void* slots[34];
        Entity* (*GetAnimating)(Entity*);
    }* methods;
    byte reserved[0xf2c - 8];
    int sequence;
    byte reserved2[0x12a8 - 0xf30];
    CycleSync* sync[8];
    int syncCount;
};
struct Entry { Entity* entity; u32 serial; byte reserved[20]; };
extern "C" Entry g_Entities_141F33F58[];
static FORCEINLINE Entity* ResolveHandle(u32 handle)
{
    if (handle != ~0u)
    {
        const Entry& entry = g_Entities_141F33F58[static_cast<u16>(handle)];
        if (entry.serial == (handle >> 16))
            return entry.entity;
    }
    return nullptr;
}
extern "C" void RemoveSync_1407CE100(Entity*, int);
extern "C" const char* GetSequence_1407C87B0(Entity*, int);
extern "C" const char* GetName_1407DC230(Entity*);
extern "C" void ScriptError_1408DDB70(const char*, ...);
}

// @decomp va=0x1407ce1b0 symbol=StopSync_1407CE1B0 status=cleaned name=StopAnimationSync subsys=animation
extern "C" DECOMP_NOINLINE void StopSync_1407CE1B0(Entity* self, Entity* prop)
{
    if (!prop || !prop->methods->GetAnimating(prop))
    {
        const char* propNameInput = prop ? GetName_1407DC230(prop) : "null";
        unsigned __int64 propNameBits;
        _addcarry_u64(0, reinterpret_cast<unsigned __int64>(propNameInput), 0, &propNameBits);
        const char* propName = reinterpret_cast<const char*>(propNameBits);
        ScriptError_1408DDB70("\nInitiating anim cycle sync for prop. The prop entity should be a valid animating entity. Entity: %s; PropEntity: %s; Sequence: %s\n",
            GetName_1407DC230(self), propName, GetSequence_1407C87B0(self, self->sequence));
        return;
    }
    int count = self->syncCount;
    for (int i = 0; i < count; ++i)
    {
        u64 address;
        _addcarry_u64(0, reinterpret_cast<u64>(ResolveHandle(self->sync[i]->handle)), 0, &address);
        Entity* resolved = reinterpret_cast<Entity*>(address);
        if (resolved == prop)
        {
            RemoveSync_1407CE100(self, i);
            return;
        }
    }
}
