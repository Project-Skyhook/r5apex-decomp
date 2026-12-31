#include "tier0/pointer_bits.h"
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

static FORCEINLINE void* ResolveOwner(const Owner* owner)
{
    u32 handle, index;
    _addcarry_u32(0, owner->handle, 0, &handle);
    _addcarry_u32(0, handle, 0, &index);
    return ResolveClientHandle(index);
}
}

// @decomp va=0x1407bf220 symbol=GetNetworkVarEntity_1407BF220 status=cleaned name=GetNetworkVarEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void* GetNetworkVarEntity_1407BF220(Owner* __restrict owner, const char* __restrict name)
{
    int index = FindVar_1408894E0(name, GetString_1407BEE60(owner), 3, -1, nullptr);
    if (index < 0)
        return nullptr;
    void* result = nullptr;
    void* entity = ResolveOwner(owner);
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

// @decomp va=0x1407bef50 symbol=GetNetworkVarBool_1407BEF50 status=cleaned name=GetNetworkVarBool subsys=client_entities
extern "C" DECOMP_NOINLINE bool GetNetworkVarBool_1407BEF50(Owner* __restrict owner, const char* name)
{
    int index = FindVar_1408894E0(name, GetString_1407BEE60(owner), 3, -1, nullptr);
    if (index < 0)
        return false;
    bool result = false;
    void* entity = ResolveOwner(owner);
    if (g_Variables_1685A01A0[index].type != 0)
        Warning_1408DDB70("Network var \"%s\" is not a bool", name);
    else
    {
        using Read = bool (*)(void*, int);
        result = reinterpret_cast<Read>((*reinterpret_cast<void***>(entity))[0x748 / 8])(entity, g_Variables_1685A01A0[index].slot);
    }
    return result;
}

// @decomp va=0x1407bf150 symbol=GetNetworkVarTime_1407BF150 status=cleaned name=GetNetworkVarTime subsys=client_entities
extern "C" DECOMP_NOINLINE float GetNetworkVarTime_1407BF150(Owner* owner, const char* name)
{
    s64 index = FindVar_1408894E0(name, GetString_1407BEE60(PointerOps::ThroughSimd(owner)), 3, -1, nullptr);
    if (index < 0)
        return 0.0f;
    float result = 0.0f;
    void* entity = ResolveOwner(owner);
    if (g_Variables_1685A01A0[index].type != 6)
        Warning_1408DDB70("Network var \"%s\" is not a time", name);
    else
    {
        using Read = float (*)(void*, int);
        result = reinterpret_cast<Read>((*reinterpret_cast<void***>(entity))[0x760 / 8])(entity, g_Variables_1685A01A0[index].slot);
    }
    return result;
}
