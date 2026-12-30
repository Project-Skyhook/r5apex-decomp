#include <intrin.h>
#include <new>
#include "tier0/platform.h"
namespace ClientNetEntity
{
struct Entry { void* entity; u32 serial; byte reserved[20]; };

extern "C" Entry g_Entities_141F33F58[];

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


struct NetVar
{
    byte pad[8];
    int group;
    int type, index;
    byte tail[36];
};
extern "C" NetVar g_NetVars_1685A01A0[];
extern "C" void Warning_1408DDB70(const char*, ...);


struct PlayerVars { byte pad[0x403c]; u32 first, second; };
extern "C" int FindPlayerNetVar_14086E990(const char*, bool*);

// @decomp va=0x14086ee40 symbol=GetPlayerVarEntity_14086EE40 status=cleaned name=GetPlayerVarEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void* GetPlayerVarEntity_14086EE40(PlayerVars* owner, const char* name)
{
    union { bool second; u32 handle; } scratch;
    new (&scratch.second) bool;
    int index = FindPlayerNetVar_14086E990(name, &scratch.second);
    if (index < 0)
        return nullptr;
    void* result = nullptr;
    void* entityInput = Resolve(scratch.second ? owner->second : owner->first);
    u64 entityBits;
    _addcarry_u64(0, reinterpret_cast<u64>(entityInput), 0, &entityBits);
    void* entity = reinterpret_cast<void*>(entityBits);
    if (entity)
    {
        if (g_NetVars_1685A01A0[index].type != 7)
            Warning_1408DDB70("Network var \"%s\" is not an entity", name);
        else
        {
            using Read = const u32* (*)(void*, u32*, int);
            new (&scratch.handle) u32;
            result = Resolve(*reinterpret_cast<Read>((*reinterpret_cast<void***>(entity))[0x768 / 8])(entity, &scratch.handle, g_NetVars_1685A01A0[index].index));
        }
    }
    else
    {
        const NetVar& var = g_NetVars_1685A01A0[index];
        if (var.type != 7)
            Warning_1408DDB70("Network var \"%s\" is not an entity", name);
    }
    return result;
}
}
