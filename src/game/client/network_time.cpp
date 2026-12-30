#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct EntSlot
{
    u8* ent;
    u32 serial;
    u8 pad[0x14];
};
extern "C" EntSlot g_entList_141f33f58[];

static FORCEINLINE u8* ResolveClientHandle(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntSlot* e = &g_entList_141f33f58[static_cast<u16>(h)];
    return (e->serial == (h >> 16)) ? e->ent : nullptr;
}
}

namespace
{
struct Variable { u8 reserved[8]; int group, type; int slot; u8 reserved14[36]; };
struct Group
{
    u8 reserved[0x28];
    bool flags[128];
    float times[89];
};
static_assert(sizeof(Group) == 0x20c, "Network group size");
extern "C" Group g_Groups_1685AE020[];
extern "C" Variable g_Variables_1685A01A0[];
extern "C" int FindVariable_1407DCAA0(u8*, const char*);
extern "C" void Warning_1408DDB70(const char*, ...);
}

// @decomp va=0x1407dcea0 symbol=GetNetworkTime_1407DCEA0 status=cleaned name=GetNetworkTime subsys=client_entities
extern "C" DECOMP_NOINLINE float GetNetworkTime_1407DCEA0(u8* self, const char* name)
{
    u64 nameValueBits;
    _addcarry_u64(0, reinterpret_cast<u64>(name), 0, &nameValueBits);
    name = reinterpret_cast<const char*>(nameValueBits);

    s64 index = FindVariable_1407DCAA0(self, name);
    if (index < 0)
        return 0.0f;
    float result = 0.0f;
    u32 handle = *reinterpret_cast<u32*>(self + 0x734);
    if (ResolveClientHandle(handle))
    {
        u8* owner = ResolveClientHandle(handle);
        _ReadBarrier();
        if (g_Variables_1685A01A0[index].type == 6)
        {
            using Query = float (*)(u8*, int);
            result = (*reinterpret_cast<Query**>(owner))[0x760 / 8](owner, g_Variables_1685A01A0[index].slot);
        }
        else
            Warning_1408DDB70("Network var \"%s\" is not a time", name);
    }
    else
    {
        Group& group = g_Groups_1685AE020[g_Variables_1685A01A0[index].group];
        if (g_Variables_1685A01A0[index].type != 6)
            Warning_1408DDB70("Network var \"%s\" is not a time", name);
        else
            result = group.times[g_Variables_1685A01A0[index].slot];
    }
    return result;
}
