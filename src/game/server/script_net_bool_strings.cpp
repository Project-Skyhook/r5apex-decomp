// @decomp-flags /d2SSAOptimizer-
// Server script bindings updating networked text and string table fields.
#include "tier0/platform.h"
#include <intrin.h>

namespace NetworkScript
{
struct Value
{
    u32 type, extra;
    union { int integer; float number; void* object; };
};

struct SharedState
{
    u8 pad[0x4428];
    void* errorHandler;
    u8 reserved[8];
    int hasError;
};

struct VM
{
    u8 pad[0x58];
    Value* args;
    SharedState* shared;
};

struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern "C" EntityList* g_entityList_14D4EC368;
extern "C" bool SQ_GetNetEntity_1410586E0(VM*, u8**);
extern "C" void SQ_ReportNetError_141055B50(void*, VM*);

template<class Index>
static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<Index*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(g_entityList_14D4EC368->flags + (short)index + 32, 0x200);
}

static FORCEINLINE int Finish(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_ReportNetError_141055B50(shared->errorHandler, vm);
    return -1;
}

extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" const char EffectName_1413BE850[];
extern "C" const char Texture_14135CEB8[];
extern "C" const char Model_141328198[];

struct Methods
{
    void* reserved[27];
    void (*setKeyValue)(u8*, const char*, const char*);
};

template<size_t Offset, size_t Capacity>
static FORCEINLINE int SetText(VM* vm)
{
    u8* entity;
    if (!SQ_GetNetEntity_1410586E0(vm, &entity))
        return -1;
    const char* text = static_cast<const char*>(vm->args[1].object) + 0x40;
    char* dest = reinterpret_cast<char*>(entity + Offset);
    NetworkStateChanged<volatile u16>(entity);
    CopyText_1411BD6D0(dest, text, Capacity);
    dest[Capacity - 1] = 0;
    return Finish(vm);
}

static FORCEINLINE int SetKeyValue(VM* vm, const char* key)
{
    u8* entity;
    if (!SQ_GetNetEntity_1410586E0(vm, &entity))
        return -1;
    const char* text = static_cast<const char*>(vm->args[1].object) + 0x40;
    NetworkStateChanged<u16>(entity);
    (*reinterpret_cast<Methods**>(entity))->setKeyValue(entity, key, text);
    return Finish(vm);
}
}

using namespace NetworkScript;

// @decomp va=0x140c8b190 symbol=SQ_SetNetworkText_140C8B190 status=cleaned name=SQ_SetNetworkText_140C8B190 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkText_140C8B190(VM* vm)
{
    return SetText<0xbfc, 32>(vm);
}

// @decomp va=0x140c8b650 symbol=SQ_SetNetworkText_140C8B650 status=cleaned name=SQ_SetNetworkText_140C8B650 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkText_140C8B650(VM* vm)
{
    return SetText<0xc20, 32>(vm);
}

// @decomp va=0x140d1a030 symbol=SQ_SetNetworkText_140D1A030 status=cleaned name=SQ_SetNetworkText_140D1A030 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkText_140D1A030(VM* vm)
{
    return SetKeyValue(vm, EffectName_1413BE850);
}

// @decomp va=0x140d1a1b0 symbol=SQ_SetNetworkText_140D1A1B0 status=cleaned name=SQ_SetNetworkText_140D1A1B0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkText_140D1A1B0(VM* vm)
{
    return SetKeyValue(vm, Texture_14135CEB8);
}

// @decomp va=0x140d1a330 symbol=SQ_SetNetworkText_140D1A330 status=cleaned name=SQ_SetNetworkText_140D1A330 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkText_140D1A330(VM* vm)
{
    return SetKeyValue(vm, Model_141328198);
}

// @decomp va=0x140d1e330 symbol=SQ_SetNetworkText_140D1E330 status=cleaned name=SQ_SetNetworkText_140D1E330 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkText_140D1E330(VM* vm)
{
    return SetText<0x5908, 64>(vm);
}
