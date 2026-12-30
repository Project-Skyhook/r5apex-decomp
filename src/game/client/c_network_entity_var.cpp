#include <intrin.h>
#include "game/shared/entity_handle.h"

namespace
{
struct EntSlot
{
    u8* ent;
    u32 serial;
    u8 pad[0x14];
};
extern "C" EntSlot g_entList_141f33f58[];

template<bool PreserveHandle = false>
static FORCEINLINE u8* ResolveClientHandle(u32 h)
{
    if (PreserveHandle ? EntityHandles::IsAssigned(h) : h != ~0u)
    {
        EntSlot& entry = g_entList_141f33f58[u16(h)];
        if (entry.serial == h >> 16)
            return entry.ent;
    }
    return nullptr;
}
}

namespace
{
struct Variable { u8 reserved[12]; int type; int slot; u8 reserved14[36]; };
extern "C" Variable g_Variables_1685A01A0[];
extern "C" int FindVariable_1407DCAA0(u8*, const char*);
extern "C" void Warning_1408DDB70(const char*, ...);
}

// @decomp va=0x1407dcfb0 symbol=GetNetworkEntity_1407DCFB0 status=cleaned name=GetNetworkEntity subsys=animation
extern "C" DECOMP_NOINLINE u8* GetNetworkEntity_1407DCFB0(u8* self, const char* name)
{
    s64 index = FindVariable_1407DCAA0(self, name);
    if (index < 0)
        return nullptr;
    u8* result = nullptr;
    u32 handle = *reinterpret_cast<u32*>(self + 0x734);
    if (ResolveClientHandle(handle))
    {
        u8* owner = ResolveClientHandle(handle);
        if (g_Variables_1685A01A0[index].type == 7)
        {
            using Query = u32* (*)(u8*, u32*, int);
            u32 temp;
            u32 target = *(*reinterpret_cast<Query**>(owner))[0x768 / 8](owner, &temp, g_Variables_1685A01A0[index].slot);
            result = ResolveClientHandle(target);
        }
        else
            Warning_1408DDB70("Network var \"%s\" is not an entity", name);
    }
    else if (g_Variables_1685A01A0[index].type != 7)
        Warning_1408DDB70("Network var \"%s\" is not an entity", name);
    return result;
}

namespace
{
struct Owner { byte pad[0xa08]; u32 handle; };
extern "C" const char* GetString_1407BEE60(Owner*);
extern "C" int FindVar_1408894E0(const char*, const char*, int, int, void*);
}

// @decomp va=0x1407bf220 symbol=GetNetworkVarEntity_1407BF220 status=cleaned name=GetNetworkVarEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void* GetNetworkVarEntity_1407BF220(Owner* __restrict owner, const char* __restrict name)
{
    int index = FindVar_1408894E0(name, GetString_1407BEE60(owner), 3, -1, nullptr);
    if (index < 0)
        return nullptr;
    void* result = nullptr;
    unsigned ownerHandle;
    _addcarry_u32(0, owner->handle, 0, &ownerHandle);
    unsigned handleValue;
    _addcarry_u32(0, ownerHandle, 0, &handleValue);
    void* entity = ResolveClientHandle(handleValue);
    if (g_Variables_1685A01A0[index].type != 7)
        Warning_1408DDB70("Network var \"%s\" is not an entity", name);
    else
    {
        using Read = const u32* (*)(void*, u32*, int);
        u32 handle;
        result = ResolveClientHandle(*reinterpret_cast<Read>((*reinterpret_cast<void***>(entity))[0x768 / 8])(entity, &handle, g_Variables_1685A01A0[index].slot));
    }
    return result;
}
