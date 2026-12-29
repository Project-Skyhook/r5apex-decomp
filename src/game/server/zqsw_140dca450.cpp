// Server: invokes a callback if the target handle/state is valid.
#include "tier0/platform.h"
namespace {
struct Entry { void* entity; u32 serial; byte pad[36]; };
extern "C" Entry g_Entries_14241F1A8[];
}

// @decomp va=0x140dca450 symbol=IfValid_140DCA450 status=cleaned name=IfValid subsys=server_and_world
extern "C" DECOMP_NOINLINE void* IfValid_140DCA450(void*, byte* self, void* result)
{
    u32 handle = *reinterpret_cast<u32*>(self + 0x6584);
    if (handle != ~0u)
    {
        Entry& entry = g_Entries_14241F1A8[u16(handle)];
        if (entry.serial == handle >> 16 && entry.entity)
            return result;
    }
    return nullptr;
}
