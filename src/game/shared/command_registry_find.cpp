#include "game/shared/command_registry.h"
#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"

using namespace CommandRegistry;

// @decomp va=0x1408eae50 size=85 status=cleaned symbol=FindCommandValue_1408EAE50
extern "C" DECOMP_NOINLINE void* FindCommandValue_1408EAE50(Registry* self, u64 key)
{
    const Item search = {key, nullptr};
    const u32 index = Find_1408EB4D0(&self->buckets, search);
    if (index != 0xffffffffu)
    {
        const u64 bucket = static_cast<u64>(IndexOps::ThroughSimd(index)) >> 16;
        Bucket* buckets = PointerOps::ThroughSimd(self->buckets);
        return buckets[bucket][index & 0xffffu].value;
    }
    return nullptr;
}
