#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: GetNetworkVarFloat.
// ---------------------------------------------------------------------------

namespace ClientEntityNetworkVars
{
struct Entry { void* entity; u32 serial; byte reserved[20]; };
struct Owner { byte pad[0xa08]; u32 handle; };

extern "C" Entry g_Entities_141F33F58[];
extern "C" const char* GetString_1407BEE60();
extern "C" int FindVar_1408894E0(const char*, const char*, int, int, void*);
extern "C" void ReadFloat_1408899D0(void*, const char*, int, float*);

static FORCEINLINE void* Resolve(u32 handle)
{
    if (handle != ~0u)
    {
        Entry& entry = g_Entities_141F33F58[u16(handle)];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}

// @decomp va=0x1407bf0c0 symbol=GetNetworkVarFloat_1407BF0C0 status=cleaned name=GetNetworkVarFloat subsys=client_entities
extern "C" DECOMP_NOINLINE float GetNetworkVarFloat_1407BF0C0(Owner* owner, const char* name)
{
    int index = FindVar_1408894E0(name, GetString_1407BEE60(), 3, -1, nullptr);
    if (index < 0)
        return 0.0f;
    float result = 0.0f;
    void* entity = Resolve(owner->handle);
    ReadFloat_1408899D0(entity, name, index, &result);
    return result;
}
}
