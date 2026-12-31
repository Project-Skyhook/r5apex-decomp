#include "tier0/platform.h"
#include "tier1/utlmemory.h"

namespace
{
struct GibList
{
    CUtlMemory<u8> storage;
    u16 head;
    u16 tail;
    u16 firstFree;
    u16 count;
    u16 total;
    u16 last;
    u8 reserved[4];
    void* elements;
};
extern "C" void ClearGibList_140C8DB80(GibList*);
}

// @decomp va=0x140c0e3d0 symbol=CGameGibManager_Reset_140C0E3D0 status=cleaned name=CGameGibManager::vfunc_29 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CGameGibManager_Reset_140C0E3D0(u8* self)
{
    GibList* list = reinterpret_cast<GibList*>(self + 0xb10);
    ClearGibList_140C8DB80(list);
    list->storage.Purge();
    list->firstFree = 0xffff;
    list->total = 0;
    list->last = 0xffff;
    list->elements = list->storage.Base();
    *reinterpret_cast<u32*>(self + 0xb44) = *reinterpret_cast<u32*>(self + 0xb48);
}
