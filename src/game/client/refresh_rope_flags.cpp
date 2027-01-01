#include <cstddef>
#include <cstring>
#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include "tier0/platform.h"

namespace
{
struct Rope
{
    byte pad[0xb18];
    u32 flags;
    int active;
    byte gap[0xb58 - 0xb20];
    byte data[0x10];
    byte items[0x18];
    int size;
    byte gap2[0xb98 - 0xb84];
    byte state[0xdd8 - 0xb98];
    int count;
};
static_assert(offsetof(Rope, count) == 0xdd8, "Rope segment count offset");
extern "C" int Refresh_140C152D0(void*, void*, int, void*, float);
}

// @decomp va=0x1406c3ca0 symbol=RefreshRopeFlags_1406C3CA0 status=cleaned name=RefreshRopeFlags subsys=client_entities
extern "C" DECOMP_NOINLINE int RefreshRopeFlags_1406C3CA0(Rope* self, float time)
{
    // Rope initialization clamps the segment count to 2 through 15.
    auto* flags = reinterpret_cast<byte*>(self) + offsetof(Rope, flags);
    for (int i = 0; i < self->count; ++i)
    {
        byte* word = flags + (s64(i) >> 5) * s64(sizeof(u32));
        u32 bits;
        std::memcpy(&bits, word, sizeof(bits));
        bits &= IndexOps::ThroughSimd(~(u32(1) << (i & 31)));
        std::memcpy(word, &bits, sizeof(bits));
    }
    int result = Refresh_140C152D0(PointerOps::ThroughCarry(self->state), PointerOps::ThroughCarry(self->items), self->size, self->data, time);
    self->active = 0;
    for (int i = 0; i < self->count; ++i)
    {
        const byte* word = flags + (s64(i) >> 5) * s64(sizeof(u32));
        u32 bits;
        std::memcpy(&bits, word, sizeof(bits));
        if (bits & (u32(1) << (i & 31)))
            ++self->active;
    }
    return result;
}
