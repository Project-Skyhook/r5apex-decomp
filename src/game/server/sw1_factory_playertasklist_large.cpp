// Server CEntityFactory helper: create player tasklist.
// @decomp-flags /volatile:ms /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace PlayerTasklistFactory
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
extern void* table_1414F5D18;
extern "C" Allocator* Create_140462930();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Construct_140CE3770(void*, int);
extern "C" bool Init_140CE4CD0(void*, const char*);
extern "C" void Destroy_140CE49C0(void*);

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
using namespace PlayerTasklistFactory;

// @decomp va=0x140c7b930 symbol=CreatePlayerTasklist_140C7B930 status=cleaned name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreatePlayerTasklist_140C7B930(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0x1030);
    Clear_14119FFD0(storage, 0, 0x1030);
    auto entity = reinterpret_cast<byte*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140CE3770(entity, 0);
        *reinterpret_cast<void***>(entity) = &table_1414F5D18;
        auto& notifyTime = *reinterpret_cast<volatile float*>(entity + 0xb10);
        notifyTime = 0;
        auto handles = reinterpret_cast<int*>(entity + 0xcb8);
        handles[0] = -1;
        handles[1] = -1;
        handles[2] = -1;
        handles[3] = -1;
        handles[4] = -1;
        handles[5] = -1;
        handles[6] = -1;
        handles[7] = -1;
        handles[8] = -1;
        handles[9] = -1;
        handles[10] = -1;
        handles[11] = -1;
        handles[12] = -1;
        *reinterpret_cast<int*>(entity + 0x102c) = -1;
        if (notifyTime != -99.0f)
        {
            Changed(entity);
            notifyTime = -99.0f;
        }
        ClearField(entity, 0xb14);
    }
    else
        entity = nullptr;
    if (!Init_140CE4CD0(entity, name))
    {
        if (entity)
        {
            Destroy_140CE49C0(entity);
            if (!allocator_14D40B538)
                allocator_14D40B538 = Create_140462930();
            allocator_14D40B538->Free(entity);
            return nullptr;
        }
    }
    if (!entity)
    {
        _ReadWriteBarrier();
        return nullptr;
    }
    return entity + 0x40;
}
