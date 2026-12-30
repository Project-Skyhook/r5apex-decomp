#include <intrin.h>
#include "game/shared/entity_handle.h"

namespace
{
struct EntSlot
{
    u8* ent;
    u32 serial;
    u8 pad[0x14];
};
extern "C" EntSlot g_entList_141f33f58[];

template<bool PreserveHandle = false>
static FORCEINLINE u8* ResolveClientHandle(u32 h)
{
    if (PreserveHandle ? !EntityHandles::IsAssigned(h) : h == 0xffffffffu)
        return nullptr;
    EntSlot* e = &g_entList_141f33f58[static_cast<u16>(h)];
    return (e->serial == (h >> 16)) ? e->ent : nullptr;
}
}

namespace
{
struct Variable { u8 reserved[12]; int type; int slot; u8 reserved14[36]; };
extern "C" Variable g_Variables_1685A01A0[];
extern "C" int FindVariable_1407DCAA0(u8*, const char*);
extern "C" void Warning_1408DDB70(const char*, ...);
}

// @decomp va=0x1407dcfb0 symbol=GetNetworkEntity_1407DCFB0 status=cleaned name=GetNetworkEntity subsys=animation
extern "C" DECOMP_NOINLINE u8* GetNetworkEntity_1407DCFB0(u8* self, const char* name)
{
    s64 index = FindVariable_1407DCAA0(self, name);
    if (index < 0)
        return nullptr;
    u8* result = nullptr;
    u32 handle = *reinterpret_cast<u32*>(self + 0x734);
    if (ResolveClientHandle(handle))
    {
        u8* owner = ResolveClientHandle(handle);
        if (g_Variables_1685A01A0[index].type == 7)
        {
            using Query = u32* (*)(u8*, u32*, int);
            u32 temp;
            u32 target = *(*reinterpret_cast<Query**>(owner))[0x768 / 8](owner, &temp, g_Variables_1685A01A0[index].slot);
            result = ResolveClientHandle(target);
        }
        else
            Warning_1408DDB70("Network var \"%s\" is not an entity", name);
    }
    else if (g_Variables_1685A01A0[index].type != 7)
        Warning_1408DDB70("Network var \"%s\" is not an entity", name);
    return result;
}
