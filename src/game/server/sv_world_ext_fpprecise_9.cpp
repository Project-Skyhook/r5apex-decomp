// @decomp-flags /volatile:ms /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from sw1_factory_140c7acb0_large.cpp ---
namespace src_u0 {
// Server entity factory instantiation helper.

namespace EntityFactory_140C7ACB0
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};
struct Entity
{
    struct Methods
    {
        void* first;
        void (*destroy)(Entity*, int);
        void* reserved[23];
        bool (*init)(Entity*, const char*);
        void* pad[258];
        void (*Changed)(Entity*, u64*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte base[0xb10 - 0x5a];
    byte gap[0xca9 - 0xb10];
    bool enabled;
    u64 flags;
    byte gap2[0x28];
    int state[5];
    byte tail[12];
};
static_assert(sizeof(Entity) == 0xd00, "Entity layout");
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void Construct_140E269A0(Entity*);
extern Entity::Methods methods_1414F5068;
}
using namespace EntityFactory_140C7ACB0;

// @decomp va=0x140c7acb0 symbol=CreateServerEntity_140C7ACB0 status=cleaned name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140C7ACB0(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0xd00);
    Clear_14119FFD0(storage, 0, 0xd00);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140E269A0(entity);
        entity->methods = &methods_1414F5068;
        entity->state[1] = 0;
        entity->state[2] = 0;
        entity->state[0] = 0;
        entity->state[3] = 0;
        entity->state[4] = 0;
        entity->enabled = true;
        _ReadWriteBarrier();
        if (entity->flags != 0x7f807)
        {
            entity->methods->Changed(entity, &entity->flags);
            entity->flags = 0x7f807;
        }
    }
    else
        entity = nullptr;
    if (!entity->methods->init(entity, name))
    {
        entity->methods->destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<byte*>(entity) + 0x40;
}
} // namespace src_u0

// --- Merged from sw1_factory_140c7adc0_large.cpp ---
namespace src_u1 {
// Server entity factory instantiation helper.

namespace EntityFactory_140C7ADC0
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};
struct Entity
{
    struct Methods
    {
        void* first;
        void (*destroy)(Entity*, int);
        void* reserved[23];
        bool (*init)(Entity*, const char*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte base[0xb10 - 0x5a];
    void** secondary;
    int reserved;
    int state[3];
    void** callback;
    byte tail[16];
};
static_assert(sizeof(Entity) == 0xb40, "Entity layout");
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void Construct_140CE3770(Entity*, int);
extern Entity::Methods methods_1414ED4A0;
extern void* secondary_1414EFA10;
extern void* callback_1414EB460;
}
using namespace EntityFactory_140C7ADC0;

// @decomp va=0x140c7adc0 symbol=CreateServerEntity_140C7ADC0 status=cleaned name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140C7ADC0(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0xb40);
    Clear_14119FFD0(storage, 0, 0xb40);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140CE3770(entity, 0);
        entity->methods = &methods_1414ED4A0;
        entity->secondary = &secondary_1414EFA10;
        entity->state[0] = 0;
        entity->state[1] = 0;
        entity->state[2] = 0;
        entity->callback = &callback_1414EB460;
    }
    else
        entity = nullptr;
    if (!entity->methods->init(entity, name))
    {
        entity->methods->destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<byte*>(entity) + 0x40;
}
} // namespace src_u1

// --- Merged from sw1_factory_140c94600_large.cpp ---
namespace src_u2 {
// Server entity factory instantiation (Output).

namespace EntityFactory_140C94600
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};
extern void* outputMethods_1414DA970;
struct Output
{
    void** volatile methods;
    volatile int value;
    byte data[12];
    volatile int handle;
    volatile int type;
    void* actions;
    FORCEINLINE void Init(void** table = &outputMethods_1414DA970)
    {
        value = 0;
        handle = -1;
        type = 0;
        methods = table;
    }
};

struct Entity
{
    struct Methods
    {
        void* first;
        void (*destroy)(Entity*, int);
        void* reserved[23];
        bool (*init)(Entity*, const char*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte base[0xb10 - 0x5a];
    byte gap[0x11f0 - 0xb10];
    volatile bool enabled;
    Output first;
    Output second;
    byte tail[0x18];
};
static_assert(sizeof(Entity) == 0x1260, "Entity layout");
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void Construct_140CC4A10(Entity*);
extern Entity::Methods methods_1414F6CE8;
}
using namespace EntityFactory_140C94600;

// @decomp va=0x140c94600 symbol=CreateServerEntity_140C94600 status=cleaned name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140C94600(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0x1260);
    Clear_14119FFD0(storage, 0, 0x1260);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140CC4A10(entity);
        entity->first.Init();
        entity->second.Init();
        entity->enabled = false;
        entity->methods = &methods_1414F6CE8;
    }
    else
        entity = nullptr;
    if (!entity->methods->init(entity, name))
    {
        entity->methods->destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<byte*>(entity) + 0x40;
}
} // namespace src_u2

// --- Merged from sw1_factory_dynamic_large.cpp ---
namespace src_u3 {
// Server create dynamic entity.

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
} // namespace src_u3

// --- Merged from sw1_factory_playertasklist_large.cpp ---
namespace src_u4 {
// Server CEntityFactory helper: create player tasklist.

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
} // namespace src_u4

// --- Merged from sw1_factory_playerwaypoint_large.cpp ---
namespace src_u5 {
// Server create player waypoint.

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
} // namespace src_u5

// --- Merged from sw1_sprite_constructor_large.cpp ---
namespace src_u6 {
// Server construct sprite.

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
} // namespace src_u6

// --- Merged from sw4_output_factory_140E57A60_large.cpp ---
namespace src_u7 {
// Server entity factory instantiation (Output).

namespace EntityFactory_140E57A60
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};
extern void* outputMethods_1414DA970;
struct Output
{
    void** volatile methods;
    volatile int value;
    byte data[12];
    volatile int handle;
    volatile int type;
    void* actions;
    FORCEINLINE void Init(void** table = &outputMethods_1414DA970)
    {
        value = 0;
        handle = -1;
        type = 0;
        methods = table;
    }
};

struct Entity
{
    struct Methods
    {
        void* first;
        void (*destroy)(Entity*, int);
        void* reserved[23];
        bool (*init)(Entity*, const char*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte base[0xb10 - 0x5a];
    byte pad1[0x1d0];
    Output first;
    byte pad2[0x18];
    Output second;
    byte tail[8];
};
static_assert(sizeof(Entity) == 0xd50, "Entity layout");
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void Construct_140E269A0(Entity*);
extern void* outputMethods_14154CEB0;
extern Entity::Methods methods_141563E18;
}
using namespace EntityFactory_140E57A60;

// @decomp va=0x140e57a60 symbol=CreateServerEntity_140E57A60 status=cleaned name=CreateServerEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E57A60(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0xd50);
    Clear_14119FFD0(storage, 0, 0xd50);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140E269A0(entity);
        entity->first.Init();
        entity->methods = &methods_141563E18;
        entity->second.Init(&outputMethods_14154CEB0);
    }
    else
        entity = nullptr;
    if (!entity->methods->init(entity, name))
    {
        entity->methods->destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<byte*>(entity) + 0x40;
}
} // namespace src_u7

// --- Merged from sw4_output_factory_140E58220_large.cpp ---
namespace src_u8 {
// Server entity factory instantiation (Output).

namespace EntityFactory_140E58220
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};
extern void* outputMethods_1414DA970;
struct Output
{
    void** methods;
    volatile int value;
    byte data[12];
    volatile int handle;
    int type;
    void* actions;
    FORCEINLINE void Init(void** table = &outputMethods_1414DA970)
    {
        value = 0;
        handle = -1;
        type = 0;
        methods = table;
    }
};

struct Entity
{
    struct Methods
    {
        void* first;
        void (*destroy)(Entity*, int);
        void* reserved[23];
        bool (*init)(Entity*, const char*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte base[0xb10 - 0x5a];
    byte pad1[0x1d0];
    Output first;
    int pad2[2], handle1;
    byte pad3[0x18];
    int handle2;
    Output second;
    byte tail[8];
};
static_assert(sizeof(Entity) == 0xd60, "Entity layout");
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void Construct_140E269A0(Entity*);
extern Entity::Methods methods_1415444C0;
}
using namespace EntityFactory_140E58220;

// @decomp va=0x140e58220 symbol=CreateServerEntity_140E58220 status=cleaned name=CreateServerEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E58220(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0xd60);
    Clear_14119FFD0(storage, 0, 0xd60);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140E269A0(entity);
        entity->first.Init();
        entity->methods = &methods_1415444C0;
        entity->handle2 = entity->handle1 = -1;
        entity->second.Init();
    }
    else
        entity = nullptr;
    if (!entity->methods->init(entity, name))
    {
        entity->methods->destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<byte*>(entity) + 0x40;
}
} // namespace src_u8

// --- Merged from sw4_output_factory_140E58510_large.cpp ---
namespace src_u9 {
// Server entity factory instantiation (Output).

namespace EntityFactory_140E58510
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};
extern void* outputMethods_1414DA970;
struct Output
{
    void** volatile methods;
    volatile int value;
    byte data[12];
    volatile int handle;
    volatile int type;
    void* actions;
    FORCEINLINE void Init(void** table = &outputMethods_1414DA970)
    {
        value = 0;
        handle = -1;
        type = 0;
        methods = table;
    }
};

struct Entity
{
    struct Methods
    {
        void* first;
        void (*destroy)(Entity*, int);
        void* reserved[23];
        bool (*init)(Entity*, const char*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte base[0xb10 - 0x5a];
    byte pad1[0x1d8];
    float radius;
    byte pad2[0x14];
    Output first, second;
    void* pointers[3];
    int count, reserved, flags, handle;
    byte tail[8];
};
static_assert(sizeof(Entity) == 0xd80, "Entity layout");
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void Construct_140E269A0(Entity*);
extern Entity::Methods methods_141560848;
}
using namespace EntityFactory_140E58510;

// @decomp va=0x140e58510 symbol=CreateServerEntity_140E58510 status=cleaned name=CreateServerEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E58510(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0xd80);
    Clear_14119FFD0(storage, 0, 0xd80);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140E269A0(entity);
        entity->methods = &methods_141560848;
        entity->first.Init();
        entity->second.Init();
        entity->pointers[2] = entity->pointers[1] = entity->pointers[0] = nullptr;
        entity->flags = entity->count = 0;
        entity->handle = -1;
        entity->radius = 20.0f;
    }
    else
        entity = nullptr;
    if (!entity->methods->init(entity, name))
    {
        entity->methods->destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<byte*>(entity) + 0x40;
}
} // namespace src_u9

// --- Merged from sw4_output_factory_140E59D70_large.cpp ---
namespace src_u10 {
// Server entity factory instantiation (Output).

namespace EntityFactory_140E59D70
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};
extern void* outputMethods_1414DA970;
struct Output
{
    void** methods;
    volatile int value;
    byte data[12];
    volatile int handle;
    int type;
    void* actions;
    FORCEINLINE void Init(void** table = &outputMethods_1414DA970)
    {
        value = 0;
        handle = -1;
        type = 0;
        methods = table;
    }
};

struct Entity
{
    struct Methods
    {
        void* first;
        void (*destroy)(Entity*, int);
        void* reserved[23];
        bool (*init)(Entity*, const char*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte base[0xb10 - 0x5a];
    byte pad1[0x6e0];
    void** secondary;
    byte pad2[0x168];
    Output first, second;
};
static_assert(sizeof(Entity) == 0x13b0, "Entity layout");
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void Construct_140DF8510(Entity*);
extern void* secondary_1415546A0;
extern Entity::Methods methods_1415622D8;
}
using namespace EntityFactory_140E59D70;

// @decomp va=0x140e59d70 symbol=CreateServerEntity_140E59D70 status=cleaned name=CreateServerEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E59D70(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0x13b0);
    Clear_14119FFD0(storage, 0, 0x13b0);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140DF8510(entity);
        entity->methods = &methods_1415622D8;
        entity->secondary = &secondary_1415546A0;
        entity->first.Init();
        entity->second.Init();
    }
    else
        entity = nullptr;
    if (!entity->methods->init(entity, name))
    {
        entity->methods->destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<byte*>(entity) + 0x40;
}
} // namespace src_u10

// --- Merged from sw4_output_factory_140E5A640_large.cpp ---
namespace src_u11 {
// Server entity factory instantiation (Output).

namespace EntityFactory_140E5A640
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};
extern void* outputMethods_1414DA970;
struct Output
{
    void** methods;
    volatile int value;
    byte data[12];
    volatile int handle;
    int type;
    void* actions;
    FORCEINLINE void Init(void** table = &outputMethods_1414DA970)
    {
        value = 0;
        handle = -1;
        type = 0;
        methods = table;
    }
};

struct Entity
{
    struct Methods
    {
        void* first;
        void (*destroy)(Entity*, int);
        void* reserved[23];
        bool (*init)(Entity*, const char*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte base[0xb10 - 0x5a];
    byte pad1[16];
    Output outputs[4];
};
static_assert(sizeof(Entity) == 0xbc0, "Entity layout");
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void Construct_140E0D910(Entity*);
extern Entity::Methods methods_141558F90;
}
using namespace EntityFactory_140E5A640;

// @decomp va=0x140e5a640 symbol=CreateServerEntity_140E5A640 status=cleaned name=CreateServerEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E5A640(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0xbc0);
    Clear_14119FFD0(storage, 0, 0xbc0);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140E0D910(entity);
        entity->methods = &methods_141558F90;
        entity->outputs[0].Init();
        entity->outputs[1].Init();
        entity->outputs[2].Init();
        entity->outputs[3].Init();
    }
    else
        entity = nullptr;
    if (!entity->methods->init(entity, name))
    {
        entity->methods->destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<byte*>(entity) + 0x40;
}
} // namespace src_u11

// --- Merged from sw4_output_factory_140E5A8B0_large.cpp ---
namespace src_u12 {
// Server entity factory instantiation (Output).

namespace EntityFactory_140E5A8B0
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};
extern void* outputMethods_1414DA970;
struct Output
{
    void** methods;
    volatile int value;
    byte data[12];
    volatile int handle;
    int type;
    void* actions;
    FORCEINLINE void Init(void** table = &outputMethods_1414DA970)
    {
        value = 0;
        handle = -1;
        type = 0;
        methods = table;
    }
};

struct Entity
{
    struct Methods
    {
        void* first;
        void (*destroy)(Entity*, int);
        void* reserved[23];
        bool (*init)(Entity*, const char*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte base[0xb10 - 0x5a];
    byte pad1[0x2c];
    int handles[2];
    float radius, reserved, speed, scale;
    Output first, second;
    byte tail[8];
};
static_assert(sizeof(Entity) == 0xbb0, "Entity layout");
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void Construct_140E0D910(Entity*);
extern Entity::Methods methods_14154D010;
}
using namespace EntityFactory_140E5A8B0;

// @decomp va=0x140e5a8b0 symbol=CreateServerEntity_140E5A8B0 status=cleaned name=CreateServerEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E5A8B0(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0xbb0);
    Clear_14119FFD0(storage, 0, 0xbb0);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140E0D910(entity);
        entity->methods = &methods_14154D010;
        entity->handles[0] = entity->handles[1] = -1;
        entity->first.Init();
        entity->second.Init();
        entity->scale = 1.0f;
        entity->radius = 500.0f;
        entity->speed = 102.3f;
    }
    else
        entity = nullptr;
    if (!entity->methods->init(entity, name))
    {
        entity->methods->destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<byte*>(entity) + 0x40;
}
} // namespace src_u12

// --- Merged from sw4_output_factory_140E5B3E0_large.cpp ---
namespace src_u13 {
// Server entity factory instantiation (Output).

namespace EntityFactory_140E5B3E0
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};
extern void* outputMethods_1414DA970;
struct Output
{
    void** methods;
    volatile int value;
    byte data[12];
    volatile int handle;
    int type;
    void* actions;
    FORCEINLINE void Init(void** table = &outputMethods_1414DA970)
    {
        value = 0;
        handle = -1;
        type = 0;
        methods = table;
    }
};

struct Entity
{
    struct Methods
    {
        void* first;
        void (*destroy)(Entity*, int);
        void* reserved[23];
        bool (*init)(Entity*, const char*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte base[0xb10 - 0x5a];
    void** secondary;
    byte pad1[0x128];
    Output outputs[5];
    byte tail[8];
};
static_assert(sizeof(Entity) == 0xd10, "Entity layout");
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void Construct_140D858C0(Entity*);
extern void* secondary_141537E68;
extern Entity::Methods methods_1415469D0;
}
using namespace EntityFactory_140E5B3E0;

// @decomp va=0x140e5b3e0 symbol=CreateServerEntity_140E5B3E0 status=cleaned name=CreateServerEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E5B3E0(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0xd10);
    Clear_14119FFD0(storage, 0, 0xd10);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140D858C0(entity);
        entity->methods = &methods_1415469D0;
        entity->secondary = &secondary_141537E68;
        entity->outputs[0].Init();
        entity->outputs[1].Init();
        entity->outputs[2].Init();
        entity->outputs[3].Init();
        entity->outputs[4].Init();
    }
    else
        entity = nullptr;
    if (!entity->methods->init(entity, name))
    {
        entity->methods->destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<byte*>(entity) + 0x40;
}
} // namespace src_u13

// --- Merged from sw4_physics_prop_construct_large.cpp ---
namespace src_u14 {
// Server construct physics prop.

namespace PhysicsProp
{
extern void* outputMethods_1414DA970;
struct Output
{
    void** volatile methods;
    volatile int value;
    byte data[12];
    volatile int handle;
    volatile int type;
    void* actions;
    FORCEINLINE void Init(void** table = &outputMethods_1414DA970)
    {
        value = 0;
        handle = -1;
        type = 0;
        methods = table;
    }
};


struct Prop
{
    struct Methods
    {
        void* slots[307];
        void (*change)(Prop*, int*);
    }* methods;
    byte pad1[0x50];
    volatile short index;
    byte pad2[0x230 - 0x5a];
    int flags;
    byte pad3[0x11f0 - 0x234];
    void** secondary;
    byte pad4[0x1278 - 0x11f8];
    int mode;
    byte pad5[0x12f0 - 0x127c];
    void** physics;
    Output outputs[6];
    int reserved;
    float axis[3];
    byte pad6[0x1411 - 0x13f8];
    bool enabled;
    byte pad7[6];
    volatile bool active;
    volatile int state, time;
    short pad8;
    bool rolling;
    int sound;
    volatile int count;
    volatile bool hidden;
    int first[3], second[3];
    volatile bool initialized;
};
static_assert(offsetof(Prop, initialized) == 0x144c, "Physics prop field layout");
struct EntityList
{
    byte pad[0x78];
    short* flags;
};
extern EntityList* list_14D4EC368;
extern Prop::Methods methods_141552B98;
extern void* secondary_1415414B0;
extern void* physics_14153EC08;
extern void Construct_140DF1C80(Prop*);

static FORCEINLINE void Dirty(Prop* prop)
{
    short index = prop->index;
    if (index != -1)
        _InterlockedOr16(list_14D4EC368->flags + 32 + index, 0x200);
}
}
using namespace PhysicsProp;

// @decomp va=0x140dfe030 symbol=ConstructPhysicsProp_140DFE030 status=cleaned name=ConstructPhysicsProp subsys=server_and_world
extern "C" DECOMP_NOINLINE Prop* ConstructPhysicsProp_140DFE030(Prop* prop)
{
    Construct_140DF1C80(prop);
    prop->methods = &methods_141552B98;
    prop->secondary = &secondary_1415414B0;
    prop->physics = &physics_14153EC08;
    prop->outputs[0].Init();
    prop->outputs[1].Init();
    prop->outputs[2].Init();
    prop->outputs[3].Init();
    prop->outputs[4].Init();
    prop->outputs[5].Init();
    prop->active = false;
    prop->state = 0;
    prop->count = 0;
    prop->first[0] = prop->first[1] = prop->first[2] = 0;
    prop->second[0] = prop->second[1] = prop->second[2] = 0;
    prop->initialized = true;
    if (prop->mode)
    {
        prop->methods->change(prop, &prop->mode);
        prop->mode = 0;
    }
    prop->hidden = false;
    prop->axis[0] = 1.0f;
    prop->axis[1] = prop->axis[2] = 0;
    prop->enabled = true;
    if (prop->sound)
    {
        Dirty(prop);
        prop->sound = 0;
    }
    prop->time = 0;
    if (prop->rolling)
    {
        Dirty(prop);
        prop->rolling = false;
    }
    prop->flags |= 0x8000000;
    return prop;
}
} // namespace src_u14

// --- Merged from sw4_prop_140DF1C80_large.cpp ---
namespace src_u15 {
// Server construct prop.

namespace ServerProp
{
extern void* outputMethods_1414DA970;
struct Output
{
    void** volatile methods;
    volatile int value;
    byte data[12];
    volatile int handle;
    volatile int type;
    void* actions;
    FORCEINLINE void Init(void** table = &outputMethods_1414DA970)
    {
        value = 0;
        handle = -1;
        type = 0;
        methods = table;
    }
};


struct Prop
{
    struct Methods
    {
        void* slots[307];
        void (*change)(Prop*, int*);
    }* methods;
    byte pad1[0x50];
    volatile short index;
    byte pad2[0xe0 - 0x5a];
    byte color[4];
    byte pad3[0x5bc - 0xe4];
    volatile float start, reserved, end;
    byte pad4[0x11f0 - 0x5c8];
    void** secondary;
    Output outputs[3];
    int unused1[2], mode, unused2[2], handle;
    byte pad5[0x12d4 - 0x1288];
    int state, owner, unused3[2], flags;
    int handles[2], unused4;
    bool active;
    int count;
    void* entries[3];
    int size, unused5, frame;
    byte pad6[0x1390 - 0x1324];
    volatile bool enabled;
    volatile int unused6, first, second, type;
};
static_assert(offsetof(Prop, type) == 0x13a0, "Prop field layout");
struct EntityList
{
    byte pad[0x78];
    short* flags;
};
extern EntityList* list_14D4EC368;
extern Prop::Methods methods_14155BDE8, methods_141547BC8, methods_14153B960;
extern void* secondary_14154CEE8, *secondary_141564728, *secondary_14153EC50;
extern void* output_141526F10;
extern void Construct_140CC4A10(Prop*);
extern void Construct_140DF1C80(Prop*);
extern void Construct_140DF8510(Prop*);
extern int propCount_14D4ECEF0;
extern bool transparent_14D4EBF4D;

static FORCEINLINE void Dirty(Prop* prop)
{
    short index = prop->index;
    if (index != -1)
        _InterlockedOr16(list_14D4EC368->flags + 32 + index, 0x200);
}
}
using namespace ServerProp;

// @decomp va=0x140df1c80 symbol=ConstructProp_140DF1C80 status=cleaned name=ConstructProp subsys=server_and_world
extern "C" DECOMP_NOINLINE Prop* ConstructProp_140DF1C80(Prop* prop)
{
    Construct_140CC4A10(prop);
    prop->methods = &methods_14155BDE8;
    prop->secondary = &secondary_14154CEE8;
    prop->outputs[0].Init();
    prop->outputs[1].Init(&output_141526F10);
    prop->outputs[2].Init(&output_141526F10);
    prop->handle = -1;
    prop->state = 0;
    prop->owner = -1;
    prop->handles[0] = prop->handles[1] = -1;
    prop->start = -1.0f;
    if (prop->end != -1.0f)
    {
        Dirty(prop);
        prop->end = -1.0f;
    }
    prop->flags = 0;
    _ReadWriteBarrier();
    if (prop->mode != 1)
    {
        prop->methods->change(prop, &prop->mode);
        prop->mode = 1;
    }
    return prop;
}
} // namespace src_u15

// --- Merged from sw4_prop_140DF8510_large.cpp ---
namespace src_u16 {
// Server construct prop.

namespace ServerProp
{
extern void* outputMethods_1414DA970;
struct Output
{
    void** volatile methods;
    volatile int value;
    byte data[12];
    volatile int handle;
    volatile int type;
    void* actions;
    FORCEINLINE void Init(void** table = &outputMethods_1414DA970)
    {
        value = 0;
        handle = -1;
        type = 0;
        methods = table;
    }
};


struct Prop
{
    struct Methods
    {
        void* slots[307];
        void (*change)(Prop*, int*);
    }* methods;
    byte pad1[0x50];
    short index;
    byte pad2[0xe0 - 0x5a];
    byte color[4];
    byte pad3[0x5bc - 0xe4];
    float start, reserved, end;
    byte pad4[0x11f0 - 0x5c8];
    void** secondary;
    Output outputs[3];
    int unused1[2], mode, unused2[2], handle;
    byte pad5[0x12d4 - 0x1288];
    int state, owner, unused3[2], flags;
    int handles[2], unused4;
    bool active;
    int count;
    void* entries[3];
    int size, unused5, frame;
    byte pad6[0x1390 - 0x1324];
    bool enabled;
    int unused6, first, second, type;
};
static_assert(offsetof(Prop, type) == 0x13a0, "Prop field layout");
struct EntityList
{
    byte pad[0x78];
    short* flags;
};
extern EntityList* list_14D4EC368;
extern Prop::Methods methods_14155BDE8, methods_141547BC8, methods_14153B960;
extern void* secondary_14154CEE8, *secondary_141564728, *secondary_14153EC50;
extern void* output_141526F10;
extern void Construct_140CC4A10(Prop*);
extern void Construct_140DF1C80(Prop*);
extern void Construct_140DF8510(Prop*);
extern int propCount_14D4ECEF0;
extern bool transparent_14D4EBF4D;

static FORCEINLINE void Dirty(Prop* prop)
{
    short index = prop->index;
    if (index != -1)
        _InterlockedOr16(list_14D4EC368->flags + 32 + index, 0x200);
}
}
using namespace ServerProp;

// @decomp va=0x140df8510 symbol=ConstructProp_140DF8510 status=cleaned name=ConstructProp subsys=server_and_world
extern "C" DECOMP_NOINLINE Prop* ConstructProp_140DF8510(Prop* prop)
{
    Construct_140DF1C80(prop);
    prop->methods = &methods_141547BC8;
    prop->secondary = &secondary_141564728;
    prop->entries[0] = nullptr;
    prop->entries[1] = nullptr;
    prop->entries[2] = nullptr;
    prop->size = 0;
    prop->count = 0;
    prop->frame = 0;
    if (prop->active)
    {
        Dirty(prop);
        prop->active = false;
    }
    ++propCount_14D4ECEF0;
    return prop;
}
} // namespace src_u16
