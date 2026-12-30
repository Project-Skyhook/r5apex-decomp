#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Engine
{
    void** methods;
};

struct Entity
{
    byte pad[0x58];
    u16 index;
};

extern "C" Engine* g_engine_14D4EC388;
}

// @decomp va=0x140dd7840 size=28 symbol=SetEntityParameter_140DD7840 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int SetEntityParameter_140DD7840(Entity* self, int valueInput)
{
    unsigned input = _mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<unsigned>(valueInput)));
    unsigned bits;
    _addcarry_u32(0, static_cast<unsigned>(input), 0, &bits);
    int value = static_cast<int>(bits);
    using Method = int (*)(Engine*, int, int);
    _ReadBarrier();
    Engine* engine = g_engine_14D4EC388;
    return reinterpret_cast<Method>(engine->methods[0x128 / sizeof(void*)])(engine, self->index, value);
}
