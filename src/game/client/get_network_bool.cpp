#include "tier0/pointer_bits.h"
#include <cstring>

namespace
{
struct Owner
{
    struct Methods
    {
        void* reserved[0x748 / 8];
        bool (*GetBool)(Owner*, int);
    }* methods;
};
struct NetworkVars { byte reserved[0x734]; u32 ownerHandle; };
struct EntSlot
{
    Owner* ent;
    u32 serial;
    u8 pad[0x14];
};
extern "C" EntSlot g_entList_141f33f58[];

static FORCEINLINE Owner* ResolveClientHandle(u32 h)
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
    u8 values[0x20c - 0x28];
};
static_assert(sizeof(Variable) == 0x38, "Variable stride");
static_assert(sizeof(Group) == 0x20c, "Network group size");
extern "C" Group g_Groups_1685AE020[];
extern "C" Variable g_Variables_1685A01A0[];
extern "C" int FindVariable_1407DCAA0(NetworkVars*, const char*);
extern "C" void Warning_1408DDB70(const char*, ...);
}

// @decomp va=0x1407dcc30 symbol=GetNetworkBool_1407DCC30 status=cleaned name=GetNetworkBool subsys=animation
extern "C" DECOMP_NOINLINE bool GetNetworkBool_1407DCC30(NetworkVars* self, const char* name)
{
    name = PointerOps::ThroughCarry(name);
    int index = FindVariable_1407DCAA0(self, name);
    if (index < 0)
        return false;
    bool result = false;
    u32 handle = self->ownerHandle;
    if (ResolveClientHandle(handle))
    {
        Owner* owner = ResolveClientHandle(handle);
        if (g_Variables_1685A01A0[index].type == 0)
        {
            result = owner->methods->GetBool(owner, g_Variables_1685A01A0[index].slot);
        }
        else
            Warning_1408DDB70("Network var \"%s\" is not a bool", name);
    }
    else
    {
        if (g_Variables_1685A01A0[index].type != 0)
        {
            Warning_1408DDB70("Network var \"%s\" is not a bool", name);
        }
        else
        {
            Group& group = g_Groups_1685AE020[g_Variables_1685A01A0[index].group];
            std::memcpy(&result, &group.values[g_Variables_1685A01A0[index].slot], sizeof(result));
        }
    }
    return result;
}
