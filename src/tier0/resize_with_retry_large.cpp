// Tier0 buffer resize-with-retry allocation helper
#include "tier0/platform.h"

namespace
{
struct Arena
{
    byte reserved[0x40];
    size_t tag;
};
extern "C" size_t g_ArenaTag_167F4F510;
extern "C" __declspec(noreturn) void Abort_1411BEAF0();
extern "C" void* Allocate_14046B4A0(size_t);
extern "C" void* Resize_14046B240(Arena*, void*, size_t);
extern "C" void Compact_1404615A0();

static FORCEINLINE void* TryResize(byte* data, size_t size)
{
    if (!data)
        return Allocate_14046B4A0(size);
    size_t span = reinterpret_cast<size_t*>(data)[-1] & ~size_t(7);
    size_t owner = *reinterpret_cast<size_t*>(data + span - 16);
    Arena* arena = reinterpret_cast<Arena*>(owner ^ g_ArenaTag_167F4F510);
    if (arena->tag != g_ArenaTag_167F4F510)
        Abort_1411BEAF0();
    return Resize_14046B240(arena, data, size);
}
}

// @decomp va=0x140461d60 symbol=ResizeWithRetry_140461D60 status=cleaned name=ResizeWithRetry subsys=engine_core
extern "C" DECOMP_NOINLINE void* ResizeWithRetry_140461D60(byte* data, size_t size)
{
    void* result = TryResize(data, size);
    if (!result)
    {
        Compact_1404615A0();
        result = TryResize(data, size);
    }
    return result;
}
