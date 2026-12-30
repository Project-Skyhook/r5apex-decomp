#include "tier0/pointer_bits.h"

namespace
{
struct RecvProxyData
{
    byte reserved[0x20];
    int index;
};
struct InstanceEntity
{
    byte reserved[0x670];
    char name[64];
};
struct InstanceNames
{
    struct Methods
    {
        void* reserved[10];
        const char* (*GetName)(InstanceNames*, int);
    }* methods;
};
extern "C" InstanceNames* g_InstanceNames_14D413E18;
extern "C" char* Strncpy_1411BD6D0(char*, const char*, size_t);
}

// @decomp va=0x14060a2a0 symbol=RecvProxy_InstanceName_14060A2A0 status=cleaned name=sub_14060a2a0 subsys=client_entities
extern "C" DECOMP_NOINLINE void RecvProxy_InstanceName_14060A2A0(const RecvProxyData* proxy, InstanceEntity* entity)
{
    InstanceNames* names = g_InstanceNames_14D413E18;
    proxy = PointerOps::ThroughSimd(proxy);
    const char* nameInput = names->methods->GetName(PointerOps::ThroughCarry(names), proxy->index);
    const char* name = PointerOps::ThroughCarry(nameInput);
    if (name && name[0])
    {
        Strncpy_1411BD6D0(entity->name, name, sizeof(entity->name));
        PointerOps::ThroughCarry(entity->name)[sizeof(entity->name) - 1] = 0;
    }
    else
    {
        entity->name[0] = 0;
    }
}
