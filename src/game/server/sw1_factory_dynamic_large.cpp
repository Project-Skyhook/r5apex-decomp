// Server create dynamic entity.
// @decomp-flags /volatile:ms /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace DynamicEntityFactory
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
struct Methods
{
    void* first;
    void (*Destroy)(void*, int);
    void* reserved[23];
    bool (*Init)(void*, const char*);
};

extern Methods table_1414F2220;
extern float g_origin_167215060[3];
extern "C" Allocator* Create_140462930();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Construct_140CC4A10(void*);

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
using namespace DynamicEntityFactory;

// @decomp va=0x140c81c00 symbol=CreateDynamicEntity_140C81C00 status=cleaned name=CreateDynamicEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateDynamicEntity_140C81C00(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0x12f0);
    Clear_14119FFD0(storage, 0, 0x12f0);
    auto entity = reinterpret_cast<byte*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140CC4A10(entity);
        Field<Methods*>(entity, 0) = &table_1414F2220;
        auto& time = Field<volatile float>(entity, 0x11f8);
        time = 0;
        Field<int>(entity, 0x1224) = -1;
        Field<int>(entity, 0x1228) = -1;
        Field<void*>(entity, 0x12e8) = nullptr;
        ClearField(entity, 0x11f0);
        Field<int>(entity, 0x1210) = 0;
        Field<float>(entity, 0x1214) = -1;
        Field<float>(entity, 0x1218) = -1;
        Field<int>(entity, 0x121c) = 0;
        Field<int>(entity, 0x1220) = -1;
        ClearField(entity, 0x11f4);
        Field<int>(entity, 0x122c) = 0;
        Field<int>(entity, 0x1230) = 0;
        Field<int>(entity, 0x1234) = 0;
        Field<int>(entity, 0x1238) = 0;
        Field<float>(entity, 0x123c) = -1;
        Field<int>(entity, 0x1240) = 0;
        Field<float>(entity, 0x1244) = 5.0f;
        Field<int>(entity, 0x1248) = 0;
        Field<int>(entity, 0x124c) = 0;
        Field<int>(entity, 0x1250) = 0;
        Field<float>(entity, 0x1258) = -1;
        Field<float>(entity, 0x125c) = -1;
        if (time != -1.0f)
        {
            Changed(entity);
            time = -1.0f;
        }
        Field<float>(entity, 0x126c) = g_origin_167215060[0];
        Field<float>(entity, 0x1270) = g_origin_167215060[1];
        Field<float>(entity, 0x1274) = g_origin_167215060[2];
        Field<float>(entity, 0x1278) = g_origin_167215060[0];
        Field<float>(entity, 0x127c) = g_origin_167215060[1];
        Field<float>(entity, 0x1280) = g_origin_167215060[2];
        Field<int>(entity, 0x1290) = -1;
        Field<int>(entity, 0x1294) = 0;
    }
    else
        entity = nullptr;
    if (!Field<Methods*>(entity, 0)->Init(entity, name))
    {
        Field<Methods*>(entity, 0)->Destroy(entity, 1);
        return nullptr;
    }
    return entity;
}
