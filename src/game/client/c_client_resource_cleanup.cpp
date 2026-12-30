#include "tier1/utlmemory.h"

namespace
{
struct ClientRegistry
{
    void* compare;
    CUtlMemory<u8> records;
    u16 root;
    u16 count;
    u16 firstFree;
    u16 lastAlloc;
};

struct ClientResource
{
    void* methods;
    u8 pad08[0x18];
    ClientRegistry registry;
    u8 pad48[0xd8 - 0x48];
};
static_assert(sizeof(ClientResource) == 0xd8, "Client resource size");

extern "C" void* g_ResourceMethods_141486650;
extern "C" void ClearRegistry_1409508B0(ClientRegistry*);
extern "C" void Delete_14117FCF0(void*, size_t);
}

// @decomp va=0x140939960 symbol=DeleteClientResource_140939960 status=cleaned name=DeleteClientResource subsys=client_entities
extern "C" DECOMP_NOINLINE ClientResource* DeleteClientResource_140939960(ClientResource* self, unsigned flags)
{
    self->methods = &g_ResourceMethods_141486650;
    auto& registry = self->registry;
    ClearRegistry_1409508B0(&registry);
    registry.firstFree = 0xffff;
    registry.records.Purge();
    registry.lastAlloc = 0xffff;
    registry.records.Purge();
    if (flags & 1)
        Delete_14117FCF0(self, sizeof(*self));
    return self;
}
