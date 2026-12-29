// Server character animation state update helper.
// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerCharacter
{
struct EntityList
{
    u8 reserved[0x10];
    float time;
    u8 reserved2[0x2c];
    int tick;
    u8 reserved3[0x34];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368


static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
}


extern "C" void UpdateNPC_140EBA380(u8*);
extern "C" void Error_1408DDB70(const char*, ...);

static FORCEINLINE void Mark(u8* entity)
{
    NetworkStateChanged(entity);
    entity[0xdc1] = 1;
    NetworkStateChanged(entity);
    entity[0xdc2] = 0;
}
}
using namespace ServerCharacter;

// @decomp va=0x140cc91b0 symbol=UpdateCharacterAnimation_140CC91B0 status=cleaned name=UpdateCharacterAnimation subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdateCharacterAnimation_140CC91B0(u8* entity)
{
    using Predicate = bool (*)(u8*);
    if ((*reinterpret_cast<Predicate**>(entity))[0x2e8 / 8](entity))
        Mark(entity);
    else if ((*reinterpret_cast<Predicate**>(entity))[0x230 / 8](entity))
    {
        Mark(entity);
        UpdateNPC_140EBA380(entity);
    }
    else
        Error_1408DDB70("This function has been implemented only for NPCs and players.");
}
