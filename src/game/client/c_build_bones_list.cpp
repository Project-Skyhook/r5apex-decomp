#include "tier0/pointer_bits.h"
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Renderable
{
    struct Methods
    {
        void* reserved[16];
        bool (*SetupBones)(Renderable*, void*, int, unsigned, float);
    }* methods;
};

struct ClientAnimating
{
    byte reserved00[0x10];
    Renderable renderable;
    byte reserved18[0xea0 - 0x18];
    u64 elapsedCycles;
    u64 reservedEA8;
    ClientAnimating* next;
    unsigned reservedEB8;
    unsigned boneMask;
};
}

// @decomp va=0x1405ef120 symbol=BuildBonesForList_1405EF120 status=cleaned name=BuildBonesForList subsys=client_entities
extern "C" DECOMP_NOINLINE void BuildBonesForList_1405EF120(ClientAnimating* firstInput)
{
    ClientAnimating* first = PointerOps::ThroughCarry(firstInput);
    for (ClientAnimating* entity = PointerOps::ThroughSimd(first); entity;)
    {
        ClientAnimating* next = entity->next;
        const u64 start = _mm_cvtsi128_si64(_mm_cvtsi64_si128(__rdtsc()));
        entity->renderable.methods->SetupBones(&entity->renderable, nullptr, -1, entity->boneMask | (1u << 18), 0.0f);
        const u64 elapsed = __rdtsc() - start;
        entity->elapsedCycles = elapsed;

        first = PointerOps::ThroughSimd(first);
        for (ClientAnimating* combined = first; combined != entity; combined = combined->next)
            combined->elapsedCycles += elapsed;
        entity = next;
    }

    // Detach the list after all cumulative cycle counts have been recorded.
    while (first)
    {
        ClientAnimating** next = &first->next;
        first = *next;
        *next = nullptr;
    }
}
