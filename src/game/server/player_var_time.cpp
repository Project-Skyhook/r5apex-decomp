#include "tier0/pointer_bits.h"
#include "tier0/index_bits.h"
#include "game/server/entity_handle_lookup.h"

namespace
{
static FORCEINLINE void* Resolve(u32 handle)
{
    if (handle != ~0u)
    {
        const auto& entry = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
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
    byte tail[12];
};
extern "C" NetVar g_NetVars_169509820[];
extern "C" void Warning_1408DDB70(const char*, ...);

static_assert(sizeof(NetVar) == 0x20, "Network variable stride");

struct PlayerVars { byte pad[0x7a80]; u32 first, second; };
struct Defaults { byte pad[0x28]; bool flags[128]; float times[24]; };
extern "C" Defaults g_Defaults_1695091F0[];
extern "C" int FindPlayerNetVar_140BFA410(const char*, bool*);
}

// @decomp va=0x140bfa7c0 symbol=GetPlayerVarTime_140BFA7C0 status=cleaned name=GetPlayerVarTime subsys=particles
extern "C" DECOMP_NOINLINE float GetPlayerVarTime_140BFA7C0(PlayerVars* owner, const char* name)
{
    bool second;
    const int index = IndexOps::ThroughSimd(FindPlayerNetVar_140BFA410(name, &second));
    if (index < 0)
        return 0.0f;
    float result = 0.0f;
    void* entity = PointerOps::ThroughCarry(Resolve(second ? owner->second : owner->first));

    const size_t slot = static_cast<size_t>(index);
    if (entity)
    {
        const auto* var = &g_NetVars_169509820[slot];
        if (var->type != 6)
            Warning_1408DDB70("Network var \"%s\" is not a time", name);
        else
        {
            using Read = float (*)(void*, int);
            result = reinterpret_cast<Read>((*reinterpret_cast<void***>(entity))[0x8e0 / 8])(entity, var->index);
        }
    }
    else
    {
        const NetVar& var = g_NetVars_169509820[slot];
        Defaults& values = g_Defaults_1695091F0[var.group];
        if (var.type != 6)
            Warning_1408DDB70("Network var \"%s\" is not a time", name);
        else
            result = values.times[var.index];
    }
    return result;
}
