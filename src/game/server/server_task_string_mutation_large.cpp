// Server mutable task string update helper.
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerMutableTasks
{
struct Data
{
    u8 reserved[0x58];
    volatile u16 entityIndex;
    u8 gap[0xcec - 0x5a];
    char fields[13][64];
};

struct Globals
{
    u8 reserved[0x78];
    short* flags;
};
extern Globals* g_globals; // 0x14d4ec368

template<int Index>
static FORCEINLINE char* Modify(Data* self)
{
    char* result = self->fields[Index];
    int number = self->entityIndex;
    if (short(number) != -1)
        _InterlockedOr16(g_globals->flags + short(number) + 32, 0x200);
    return result;
}
}

using namespace ServerMutableTasks;

// @decomp va=0x140c038c0 symbol=MutableTaskString_140C038C0 status=cleaned name=MutableTaskString subsys=server_and_world
extern "C" DECOMP_NOINLINE char* MutableTaskString_140C038C0(Data* self, int index)
{
    if (index < 0 || index >= 13)
        return nullptr;
    switch (index)
    {
    case 1: return Modify<1>(self);
    case 2: return Modify<2>(self);
    case 3: return Modify<3>(self);
    case 4: return Modify<4>(self);
    case 5: return Modify<5>(self);
    case 6: return Modify<6>(self);
    case 7: return Modify<7>(self);
    case 8: return Modify<8>(self);
    case 9: return Modify<9>(self);
    case 10: return Modify<10>(self);
    case 11: return Modify<11>(self);
    case 12: return Modify<12>(self);
    default: return Modify<0>(self);
    }
}
