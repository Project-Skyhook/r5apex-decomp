#include "game/client/entity_root_parent.h"

namespace
{
static FORCEINLINE void* Resolve(u32 handle)
{
    if (handle != ~0u)
    {
        EntSlot& entry = g_entList_141f33f58[u16(handle)];
        if (entry.serial == handle >> 16)
            return entry.ent;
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
extern "C" int Lookup_14086E990(const char*, bool*);

extern "C" void ReadAttrIntEnt_140889920(void*, const char*, s32, s32*);
extern "C" void ReadAttrIntDefault_140889AF0(const char*, s32, s32*);

static FORCEINLINE void* ResolvePlayerVar(u32 handle)
{
    _addcarry_u32(0, 0, handle, &handle);
    return Resolve(handle);
}
}

// @decomp va=0x14086ed30 symbol=GetPlayerVarTime_14086ED30 status=cleaned name=GetPlayerVarTime subsys=client_entities
extern "C" DECOMP_NOINLINE float GetPlayerVarTime_14086ED30(PlayerVars* owner, const char* name)
{
    bool second;
    int indexInput = Lookup_14086E990(name, &second);
    unsigned indexBits;
    _addcarry_u32(0, static_cast<unsigned>(indexInput), 0, &indexBits);
    int index = static_cast<int>(indexBits);
    if (index < 0)
        return 0.0f;
    float result = 0.0f;
    void* entityInput = Resolve(second ? owner->second : owner->first);
    u64 entityBits;
    _addcarry_u64(0, reinterpret_cast<u64>(entityInput), 0, &entityBits);
    void* entity = reinterpret_cast<void*>(entityBits);
    if (entity)
    {
        if (g_NetVars_1685A01A0[index].type != 6)
            Warning_1408DDB70("Network var \"%s\" is not a time", name);
        else
        {
            using Read = float (*)(void*, int);
            result = reinterpret_cast<Read>((*reinterpret_cast<void***>(entity))[0x760 / 8])(entity, g_NetVars_1685A01A0[index].index);
        }
    }
    else
    {
        const NetVar& var = g_NetVars_1685A01A0[index];
        Defaults& values = g_Defaults_1685AE020[var.group];
        if (var.type != 6)
            Warning_1408DDB70("Network var \"%s\" is not a time", name);
        else
            result = values.times[var.index];
    }
    return result;
}

// @decomp va=0x14086ebd0 status=cleaned symbol=GetPlayerVarInt_14086EBD0 name=GetPlayerVarInt subsys=client_entities
extern "C" DECOMP_NOINLINE s32 GetPlayerVarInt_14086EBD0(PlayerVars* self, const char* name)
{
    bool useB;
    u64 address;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(name), &address);
    name = reinterpret_cast<const char*>(address);
    s32 idx = Lookup_14086E990(name, &useB);
    if (idx < 0)
        return 0;
    s32 result = 0;
    void* ent = useB ? ResolvePlayerVar(self->second) : ResolvePlayerVar(self->first);
    if (ent)
        ReadAttrIntEnt_140889920(ent, name, idx, &result);
    else
        ReadAttrIntDefault_140889AF0(name, idx, &result);
    return result;
}
