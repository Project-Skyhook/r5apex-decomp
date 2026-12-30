#include <intrin.h>
#include "tier0/platform.h"

namespace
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
struct Defaults { byte pad[0x28]; bool flags[128]; float times[64]; byte tail[0x20c - 0x1a8]; };
extern "C" Defaults g_Defaults_1685AE020[];
extern "C" int FindPlayerNetVar_14086E990(const char*, bool*);

// @decomp va=0x14086eab0 symbol=GetPlayerVarBool_14086EAB0 status=cleaned name=GetPlayerNetBool subsys=client_entities
extern "C" DECOMP_NOINLINE bool GetPlayerVarBool_14086EAB0(PlayerVars* owner, const char* name)
{
    bool second;
    int indexInput = FindPlayerNetVar_14086E990(name, &second);
    unsigned indexBits;
    _addcarry_u32(0, static_cast<unsigned>(indexInput), 0, &indexBits);
    int index = static_cast<int>(indexBits);
    if (index < 0)
        return false;
    bool result = false;
    void* entity = Resolve(second ? owner->second : owner->first);
    if (entity)
    {
        if (g_NetVars_1685A01A0[index].type != 0)
            Warning_1408DDB70("Network var \"%s\" is not a bool", name);
        else
        {
            using Read = bool (*)(void*, int);
            result = reinterpret_cast<Read>((*reinterpret_cast<void***>(entity))[0x748 / 8])(entity, g_NetVars_1685A01A0[index].index);
        }
    }
    else
    {
        if (g_NetVars_1685A01A0[index].type != 0)
            Warning_1408DDB70("Network var \"%s\" is not a bool", name);
        else
            result = g_Defaults_1685AE020[g_NetVars_1685A01A0[index].group].flags[g_NetVars_1685A01A0[index].index];
    }
    return result;
}
}
