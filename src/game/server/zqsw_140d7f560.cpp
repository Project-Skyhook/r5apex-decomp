// Server: destroys a server object and restores its vtable.
#include "tier0/platform.h"
extern "C" void Destroy_140D7F5B0(void*);
extern "C" void* g_VTable_141329A98[];
extern "C" void Delete_14117FCF0(void*, size_t);

// @decomp va=0x140d7f560 symbol=Destroy_140D7F560 status=cleaned name=Destroy subsys=server_and_world
extern "C" DECOMP_NOINLINE void* Destroy_140D7F560(byte* self, unsigned flags)
{
    Destroy_140D7F5B0(self + 0x18);
    *reinterpret_cast<void***>(self) = g_VTable_141329A98;
    if (flags & 1)
        Delete_14117FCF0(self, 0x70);
    return self;
}
