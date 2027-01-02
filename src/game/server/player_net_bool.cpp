#include <cstring>
#include "tier0/wide_bits.h"
#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include "game/server/entity_handle_lookup.h"

namespace
{
struct Entity;
struct Methods
{
    void* reserved[0x8c8 / sizeof(void*)];
    bool (*readBool)(Entity*, int);
};
struct Entity { Methods* methods; };

static FORCEINLINE Entity* Resolve(u64 h)
{
    u32 handle;
    std::memcpy(&handle, &h, sizeof(handle));
    if (static_cast<u32>(WideOps::ThroughSimd(h)) != ~0u)
    {
        const auto& entry = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
        if (entry.serial == handle >> 16)
            return reinterpret_cast<Entity*>(entry.entity);
    }
    return nullptr;
}

struct NetVar
{
    byte pad[8];
    int group;
    int type, index;
    byte tail[12];
};
extern "C" NetVar g_NetVars_169509820[];
extern "C" void Warning_1408DDB70(const char*, ...);

struct PlayerVars { byte pad[0x7a80]; u32 first, second; };
struct Defaults { byte pad[0x28]; bool flags[128]; byte tail[0x108 - 0xa8]; };
extern "C" Defaults g_Defaults_1695091F0[];
extern "C" int FindPlayerNetVar_140BFA410(const char*, bool*);

}
// @decomp va=0x140bfa530 symbol=GetPlayerVarBool_140BFA530 status=cleaned name=GetPlayerNetBool subsys=server_and_world
extern "C" DECOMP_NOINLINE bool GetPlayerVarBool_140BFA530(PlayerVars* owner, const char* name)
{
    bool second;
    int indexInput = FindPlayerNetVar_140BFA410(name, &second);
    int index = IndexOps::ThroughCarry(indexInput);
    if (index < 0)
        return false;
    bool result = false;
    const u64 h = second ? u64(owner->second) : owner->first;
    Entity* entity = Resolve(h);
    if (entity)
    {
        if (g_NetVars_169509820[index].type != 0)
            Warning_1408DDB70("Network var \"%s\" is not a bool", name);
        else
        {
            result = entity->methods->readBool(entity, g_NetVars_169509820[index].index);
        }
    }
    else
    {
        if (g_NetVars_169509820[index].type != 0)
            Warning_1408DDB70("Network var \"%s\" is not a bool", PointerOps::ThroughCarry(name));
        else
            result = g_Defaults_1695091F0[g_NetVars_169509820[index].group].flags[g_NetVars_169509820[index].index];
    }
    return result;
}
