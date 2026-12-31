#include "tier0/pointer_bits.h"
#include <intrin.h>
#include "tier0/platform.h"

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

static FORCEINLINE u8* ResolveServerHandle(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    ServerEntSlot* e = &g_svEntList_14241F1A8[static_cast<u16>(h)];
    return (e->serial == (h >> 16)) ? e->ent : nullptr;
}

struct Variable
{
    u8 reserved[8];
    int group;
    int type;
    int slot;
    u8 reserved14[12];
};
static_assert(sizeof(Variable) == 0x20, "Variable");

struct Group
{
    u8 reserved[0xa8];
    float times[24];
};
static_assert(sizeof(Group) == 0x108, "Group");

extern "C" Group g_Groups_1695091F0[];
extern "C" Variable g_Variables_169509820[];
extern "C" int FindVariable_140B62790(u8*, const char*);
extern "C" void Warning_1408DDB70(const char*, ...);
}

// @decomp va=0x140b62ba0 symbol=GetServerNetworkTime_140B62BA0 status=cleaned name=GetServerNetworkTime subsys=particles
extern "C" DECOMP_NOINLINE float GetServerNetworkTime_140B62BA0(u8* self, const char* name)
{
    u64 nameValueBits;
    _addcarry_u64(0, reinterpret_cast<u64>(name), 0, &nameValueBits);
    name = reinterpret_cast<const char*>(nameValueBits);

    s64 index = FindVariable_140B62790(self, name);
    if (index < 0)
        return 0.0f;
    float result = 0.0f;
    u32 handle;
    _addcarry_u32(0, *reinterpret_cast<u32*>(self + 0x49c), 0, &handle);
    if (ResolveServerHandle(handle))
    {
        u8* owner = ResolveServerHandle(handle);
        if (g_Variables_169509820[index].type == 6)
        {
            using Query = float (*)(u8*, int);
            result = (*reinterpret_cast<Query**>(owner))[0x8e0 / 8](owner, g_Variables_169509820[index].slot);
        }
        else
            Warning_1408DDB70("Network var \"%s\" is not a time", name);
    }
    else
    {
        Group& group = g_Groups_1695091F0[g_Variables_169509820[index].group];
        if (g_Variables_169509820[index].type != 6)
            Warning_1408DDB70("Network var \"%s\" is not a time", name);
        else
            result = group.times[g_Variables_169509820[index].slot];
    }
    return result;
}
