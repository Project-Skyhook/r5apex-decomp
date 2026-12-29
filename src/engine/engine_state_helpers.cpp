// Source Engine: Validates max teams, allocates engine pool blocks, and submits client strings.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
static FORCEINLINE u64 Capture(u64 value)
{
    u64 result;
    _addcarry_u64(0, value, 0, &result);
    return result;
}
}

extern "C" const char Error_141331738[];
extern "C" void Warn_140464C60(const char*, u64, int);
extern "C" void Submit_1402790C0(char*);
struct Pool
{
    u64 reserved;
    u64 (**methods)(Pool*, int, int);
    u64 pad[3];
    u64* block;
};
// @decomp va=0x140249ad0 symbol=ValidateMaxTeams status=cleaned name=ValidateMaxTeams subsys=engine_core
extern "C" DECOMP_NOINLINE int ValidateMaxTeams(u64 count)
{
    if (Capture(count) != 1 && Capture(count) != 2 && Capture(count) > 126)
        Warn_140464C60(Error_141331738, count, 126);
    return 2;
}

// @decomp va=0x14027fe10 symbol=EnginePool_AllocateBlock status=cleaned name=EnginePool_AllocateBlock subsys=engine_core
extern "C" DECOMP_NOINLINE void EnginePool_AllocateBlock(Pool* pool)
{
    auto block = pool->block;
    u64 data = pool->methods[0](pool, 1, 4096);
    block[6] = data;
    block[0] = data;
    block[1] = 4096;
}

// @decomp va=0x14028d3e0 symbol=ClientState_SubmitString status=cleaned name=CClientState::vfunc_34 subsys=engine_core
extern "C" DECOMP_NOINLINE bool ClientState_SubmitString(void*, char* message)
{
    char* text = reinterpret_cast<char*>(Capture(reinterpret_cast<u64>(message + 0x20)));
    u64 length = ~0ull;
    do { _addcarry_u64(0, length, 1, &length); } while (text[length]);
    if (length >= 1)
        Submit_1402790C0(text);
    return true;
}
