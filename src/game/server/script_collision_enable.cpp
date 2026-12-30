#include <intrin.h>
#include "vscript/script_instance.h"

using namespace ScriptBinding;
extern "C" void UpdateBounds_140B75090(u8*);
extern "C" void SetCollisionFlags_140B72A90(u8*, u32);

// @decomp va=0x140d19560 symbol=SQ_EnableCollisionFlag_140D19560 status=cleaned name=EnableCollisionFlag subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_EnableCollisionFlag_140D19560(VM* vm)
{
    vm = reinterpret_cast<VM*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(vm))));

    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;

    u8* collision = static_cast<u8*>(entity) + 0x328;
    const u32& flags = *reinterpret_cast<const u32*>(collision + 0x28);
    if (!(u8(flags >> 14) & 1))
    {
        UpdateBounds_140B75090(collision);
        SetCollisionFlags_140B72A90(collision, flags | (1u << 14));
    }
    return Finish(vm, 0);
}
