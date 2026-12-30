#include "tier0/platform.h"

namespace
{
struct NetVarEntry
{
    u8 pad[12];
    int type;
    int offset;
    u8 reserved[12];
};

struct Owner
{
    void** methods;
};

extern "C" NetVarEntry g_NetVars_169509820[];
extern "C" Owner* g_pNetVarMgr_1695075E8;
extern "C" bool FindNetVar_140C197B0(const char*, int*);
extern "C" void DevWarning_8ddb70(const char*, ...);

static FORCEINLINE bool ResolveIndex(const char* name, int& index)
{
    int id;
    if (!FindNetVar_140C197B0(name, &id))
        return false;
    index = id;
    return true;
}
}

// @decomp va=0x140c19980 size=115 symbol=NetVar_SetTime_140C19980 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void NetVar_SetTime_140C19980(const char* name, float value)
{
    int index;
    if (!ResolveIndex(name, index))
        return;

    if (g_NetVars_169509820[index].type != 6)
    {
        DevWarning_8ddb70("Network var \"%s\" is not a time", name);
        return;
    }
    Owner* owner = g_pNetVarMgr_1695075E8;
    using Set = void (*)(Owner*, int, float);
    reinterpret_cast<Set>(owner->methods[0x908 / 8])(owner, g_NetVars_169509820[index].offset, value);
}

// @decomp va=0x140c19900 size=115 symbol=NetVar_SetBool_140C19900 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void NetVar_SetBool_140C19900(const char* name, bool value)
{
    int index;
    if (!ResolveIndex(name, index))
        return;

    if (g_NetVars_169509820[index].type != 0)
    {
        DevWarning_8ddb70("Network var \"%s\" is not a bool", name);
        return;
    }
    Owner* owner = g_pNetVarMgr_1695075E8;
    using Set = void (*)(Owner*, int, bool);
    reinterpret_cast<Set>(owner->methods[0x8f0 / 8])(owner, g_NetVars_169509820[index].offset, value);
}
