// Server create player waypoint.
// @decomp-flags /volatile:ms /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace PlayerWaypointFactory
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

struct Globals
{
    u8 pad[0x10];
    int tick;
    u8 gap[0x64];
    short* flags;
};

extern Allocator* allocator_14D40B538;
extern Globals* globals_14D4EC368;
extern void* table_1414F34F8;
extern "C" Allocator* Create_140462930();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Construct_140CE3770(void*, int);
extern "C" bool Init_140CE4CD0(void*, const char*);
extern "C" void Destroy_140C07340(void*);
extern "C" void SetSolid_140B72690(void*, int);
extern "C" void SetFlags_140B72A90(void*, int);

static FORCEINLINE void Changed(byte* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if (short(index) != -1)
        _InterlockedOr16(globals_14D4EC368->flags + short(index) + 32, 0x200);
}

static FORCEINLINE void ClearField(byte* entity, size_t offset)
{
    int& field = *reinterpret_cast<int*>(entity + offset);
    if (field != 0)
    {
        Changed(entity);
        field = 0;
    }
}
}
using namespace PlayerWaypointFactory;

// @decomp va=0x140c81a00 symbol=CreatePlayerWaypoint_140C81A00 status=cleaned name=CreatePlayerWaypoint subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreatePlayerWaypoint_140C81A00(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0xde0);
    Clear_14119FFD0(storage, 0, 0xde0);
    auto entity = reinterpret_cast<byte*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140CE3770(entity, 0);
        *reinterpret_cast<void***>(entity) = &table_1414F34F8;
        auto handles = reinterpret_cast<int*>(entity + 0xb18);
        handles[0] = -1;
        handles[1] = -1;
        handles[2] = -1;
        handles[3] = -1;
        handles[4] = -1;
        handles[5] = -1;
        handles[6] = -1;
        handles[7] = -1;
        *reinterpret_cast<u64*>(entity + 0xdc8) = ~u64(0);
        *reinterpret_cast<volatile int*>(entity + 0xdcc) = -1;
        *reinterpret_cast<float*>(entity + 0xdc4) = -1.0f;
        ClearField(entity, 0xb14);
        entity[0xdd0] = 0;
        ClearField(entity, 0xbf8);
        ClearField(entity, 0xc1c);
        *reinterpret_cast<int*>(entity + 0xdc0) = globals_14D4EC368->tick;
        SetSolid_140B72690(entity + 0x328, 0);
        SetFlags_140B72A90(entity + 0x328, *reinterpret_cast<int*>(entity + 0x350) | 4);
    }
    else
        entity = nullptr;
    if (!Init_140CE4CD0(entity, name))
    {
        if (entity)
        {
            Destroy_140C07340(entity);
            if (!allocator_14D40B538)
                allocator_14D40B538 = Create_140462930();
            allocator_14D40B538->Free(entity);
        }
        return nullptr;
    }
    return entity;
}
