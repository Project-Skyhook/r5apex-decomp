#include "tier0/pointer_bits.h"
#include <intrin.h>
#include "game/shared/entity_handle.h"

namespace
{
struct ServerEntSlot
{
    u8* ent;
    u32 serial;
    u8 pad[0x24];
};
static_assert(sizeof(ServerEntSlot) == 0x30, "ServerEntSlot");
extern "C" ServerEntSlot g_svEntList_14241F1A8[];

template<bool PreserveHandle = false>
static FORCEINLINE u8* ResolveServerHandle(u32 h)
{
    if (PreserveHandle ? EntityHandles::IsAssigned(h) : h != ~0u)
    {
        ServerEntSlot& entry = g_svEntList_14241F1A8[u16(h)];
        if (entry.serial == h >> 16)
            return entry.ent;
    }
    return nullptr;
}

struct Variable { u8 reserved[12]; int type; int slot; u8 reserved14[12]; };
static_assert(sizeof(Variable) == 0x20, "Variable");
extern "C" Variable g_Variables_169509820[];

struct Owner { byte pad[0xb10]; u32 handle; };
extern "C" const char* GetString_1407BEE60(Owner*);
extern "C" int FindVar_140C18A70(const char*, const char*, int, int, void*);
extern "C" void Warning_1408DDB70(const char*, ...);

template<bool PreserveHandle = false>
static FORCEINLINE void* ResolveOwner(const Owner* owner)
{
    u32 handle, index;
    _addcarry_u32(0, owner->handle, 0, &handle);
    _addcarry_u32(0, handle, 0, &index);
    return ResolveServerHandle<PreserveHandle>(index);
}
}

// @decomp va=0x140b3fdc0 symbol=GetServerNetworkVarBool_140B3FDC0 status=cleaned name=GetServerNetworkVarBool subsys=particles
extern "C" DECOMP_NOINLINE bool GetServerNetworkVarBool_140B3FDC0(Owner* __restrict owner, const char* name)
{
    int index = FindVar_140C18A70(name, GetString_1407BEE60(owner), 3, -1, nullptr);
    if (index < 0)
        return false;
    bool result = false;
    void* entity = ResolveOwner<true>(owner);
    if (g_Variables_169509820[index].type != 0)
        Warning_1408DDB70("Network var \"%s\" is not a bool", name);
    else
    {
        using Read = bool (*)(void*, int);
        result = reinterpret_cast<Read>((*reinterpret_cast<void***>(entity))[0x8c8 / 8])(entity, g_Variables_169509820[index].slot);
    }
    return result;
}
