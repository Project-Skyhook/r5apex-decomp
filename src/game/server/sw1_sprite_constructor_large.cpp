// Server construct sprite.
// @decomp-flags /volatile:ms /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace SpriteConstructor
{
struct Globals
{
    byte pad[0x78];
    short* flags;
};

extern Globals* globals_14D4EC368;
extern void* table_1414EE778;
extern "C" void Construct_140CE3770(void*, int);
extern "C" void SetFlags_140B72A90(u8*, int);
extern "C" void UpdateBounds_140B75090(u8*);
extern "C" void UpdatePartition_140B74D70(u8*);

template<class T>
static FORCEINLINE T& Field(byte* entity, size_t offset)
{
    return *reinterpret_cast<T*>(entity + offset);
}

static FORCEINLINE void Changed(byte* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if (short(index) != -1)
        _InterlockedOr16(globals_14D4EC368->flags + short(index) + 32, 0x200);
}

template<class T>
static FORCEINLINE void Update(byte* entity, size_t offset, T value)
{
    volatile T& field = Field<volatile T>(entity, offset);
    if (field != value)
    {
        Changed(entity);
        field = value;
    }
}
}
using namespace SpriteConstructor;

// @decomp va=0x140c31900 symbol=ConstructSprite_140C31900 status=cleaned name=ConstructSprite subsys=server_and_world
extern "C" DECOMP_NOINLINE byte* ConstructSprite_140C31900(byte* entity)
{
    Construct_140CE3770(entity, 0);
    Field<void**>(entity, 0) = &table_1414EE778;
    Field<volatile int>(entity, 0xb10) = -1;
    Field<volatile u64>(entity, 0xb18) = 0;
    Field<volatile u64>(entity, 0xb2c) = 0;
    Field<volatile int>(entity, 0xb34) = 0;
    Field<volatile u64>(entity, 0xb3c) = 0;
    Update(entity, 0xb3c, 2.0f);
    Update(entity, 0xb40, 1.0f);
    SetFlags_140B72A90(entity + 0x328, Field<int>(entity, 0x350) | 0x4000);
    UpdateBounds_140B75090(entity + 0x328);
    UpdatePartition_140B74D70(entity + 0x328);
    return entity;
}
