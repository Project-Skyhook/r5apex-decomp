// @decomp-flags /d2SSAOptimizer-
#include "game/client/local_player_lookup.h"
#include <intrin.h>
#include "tier0/platform.h"
#include "mathlib/vector.h"

namespace
{
struct Args
{
    int source, count;
    byte pad[0x408];
    const char* values[64];

    FORCEINLINE const char* Arg(int i, int n) const
    {
        const char* value = "";
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(n)) > i)
            value = values[i];
        return value;
    }
};

struct Player
{
    byte pad[0x2f7c];
    Vector offsets[4];
};

extern "C" float ParseFloat_14047C650(const char*);

static FORCEINLINE void Adjust(Vector& out, const char* x, const char* y, const char* z)
{
    float dy = ParseFloat_14047C650(y);
    float dz = ParseFloat_14047C650(z);
    float dx = ParseFloat_14047C650(x);
    out.x += dx;
    out.y += dy;
    out.z += dz;
}

template<int First>
static FORCEINLINE void ApplyOffsets(const Args* args)
{
    const int n = args->count;
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(n)) < 7)
        return;
    Player* player = reinterpret_cast<Player*>(ClientHandles::ResolveLocalByIndex(ClientHandles::g_LocalPlayer_14172E9CC));
    if (player)
    {
        const char* z = args->Arg(3, n);
        const char* y = args->Arg(2, n);
        const char* x = args->Arg(1, n);
        Adjust(player->offsets[First], x, y, z);
        Adjust(player->offsets[First + 1], args->Arg(4, args->count), args->Arg(5, args->count), args->Arg(6, args->count));
    }
}
}

// @decomp va=0x14067c250 symbol=AdjustPlayerOffsets_14067C250 status=cleaned name=AdjustPlayerOffsets subsys=client_entities
extern "C" void AdjustPlayerOffsets_14067C250(const Args* args)
{
    ApplyOffsets<0>(args);
}

// @decomp va=0x14067c3e0 symbol=AdjustPlayerOffsets_14067C3E0 status=cleaned name=AdjustPlayerOffsetsSecondPair subsys=client_entities
extern "C" void AdjustPlayerOffsets_14067C3E0(const Args* args)
{
    ApplyOffsets<2>(args);
}
