// @decomp-flags /volatile:iso
// Consolidated Source Engine decompilation unit.
#include <string.h>
#include <intrin.h>
#include "tier0/platform.h"

// --- Merged from sw3_blended_motor_large.cpp ---
namespace src_u0 {
// Server create blended motor.

namespace ServerMotor
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
};

extern Allocator* g_pMemAlloc; // 0x14d40b538
extern "C" Allocator* CreateGlobalMemAlloc(); // 0x140462930
extern "C" void* FactoryMemset_14119FFD0(void*, int, size_t);

static FORCEINLINE void* Allocate(size_t size)
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    void* storage = g_pMemAlloc->Allocate(size);
    FactoryMemset_14119FFD0(storage, 0, size);
    return storage;
}

}

using namespace ServerMotor;


#pragma pack(push, 4)
struct List
{
    void* memory;
    s64 capacity;
    s64 growth;
    int count;
    int padding;
};
struct Sequence
{
    int indices[4];
    int count;
};
struct Motor
{
    void* methods;
    void* owner;
    void* secondary;
    byte pad[0x100 - 0x18];
    List first, second;
    bool active;
    byte reserved[3];
    Sequence current, next;
    byte gap[0x17c - 0x16c];
    float speed, scale;
    int pad2;
    u64 state[3];
    int extra;
    u64 data[2];
    int flags;
};
#pragma pack(pop)
static_assert(sizeof(Motor) == 0x1b8, "Motor size");
extern "C" void Init_140F03430(Motor*, void*);
extern "C" byte g_Methods_1415290E8[];
extern "C" byte g_Secondary_141520E78[];

// @decomp va=0x140d53f90 symbol=CreateBlendedMotor status=cleaned name=CreateBlendedMotor subsys=server_and_world
extern "C" Motor* CreateBlendedMotor(void* owner)
{
    Motor* motor = static_cast<Motor*>(Allocate(sizeof(Motor)));
    if (motor)
    {
        Init_140F03430(motor, owner);
        volatile Motor* m = motor;
        m->methods = g_Methods_1415290E8;
        m->secondary = g_Secondary_141520E78;
        m->first.memory = nullptr;
        m->first.capacity = 0;
        m->first.growth = 0;
        m->first.count = 0;
        m->second.memory = nullptr;
        m->second.capacity = 0;
        m->second.growth = 0;
        m->second.count = 0;
        m->current.count = 0;
        m->active = false;
        m->next.count = 0;
        memset(motor->current.indices, -1, sizeof(motor->current.indices));
        memset(motor->next.indices, -1, sizeof(motor->next.indices));
        m->speed = 1.0f;
        *reinterpret_cast<volatile u64*>(&m->scale) = 0x3f800000;
        m->state[0] = 0;
        m->state[1] = 0;
        m->state[2] = 0;
        m->data[0] = 0;
        m->data[1] = 0;
        m->flags = 0;
        return motor;
    }
    return nullptr;
}
} // namespace src_u0

// --- Merged from sw3_entity_factories_large.cpp ---
namespace src_u1 {
// Server CEntityFactory helper: create entity.

namespace WorldFactory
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
        void (*Destroy)(Entity*, int);
        void* reserved[23];
        bool (*Init)(Entity*, const char*);
    }* methods;
};

extern Allocator* g_pMemAlloc; // 0x14d40b538
extern "C" Allocator* CreateGlobalMemAlloc(); // 0x140462930
extern "C" void* FactoryMemset_14119FFD0(void*, int, size_t);

static FORCEINLINE void* Allocate(size_t size)
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    void* storage = g_pMemAlloc->Allocate(size);
    FactoryMemset_14119FFD0(storage, 0, size);
    return storage;
}

}

using namespace WorldFactory;

// Keep the allocation and the object pointer distinct across the constructor.
static FORCEINLINE Entity* AsEntity(void* storage)
{
    return reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
}

template<typename T>
static FORCEINLINE volatile T& Field(Entity* entity, size_t offset)
{
    return *reinterpret_cast<volatile T*>(reinterpret_cast<byte*>(entity) + offset);
}

extern "C" Entity* ConstructEntity_140CE3770(void*, bool);
extern "C" Entity* ConstructEntity_140E82410(void*);
extern "C" Entity::Methods g_methods_1414DA970;
extern "C" Entity::Methods g_methods_141518290;
extern "C" Entity::Methods g_methods_141519758;
extern "C" Entity::Methods g_methods_14151A0E0;
extern "C" Entity::Methods g_methods_14151A9C0;
extern "C" Entity::Methods g_methods_141520E20;
extern "C" Entity::Methods g_methods_141529180;
extern "C" Entity::Methods g_methods_14152B210;
extern "C" Entity::Methods g_methods_14152BB60;
extern "C" Entity::Methods g_methods_14152CA60;
extern "C" Entity::Methods g_methods_14152FAA0;
extern "C" Entity::Methods g_methods_141535060;
extern "C" int g_Count_14D4ECC1C;
extern "C" void Init_140B87100(void*);
extern "C" void Init_140EDFC40(void*);
extern "C" void Init_140EE1C50(void*);

// @decomp va=0x140d82ea0 symbol=CreateEntity_140D82EA0 status=cleaned name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateEntity_140D82EA0(void*, const char* name)
{
    void* storage = Allocate(0xb40);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        ++g_Count_14D4ECC1C;
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14151A0E0;
    }
    else
        entity = nullptr;

    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140d83550 symbol=CreateEntity_140D83550 status=cleaned name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateEntity_140D83550(void*, const char* name)
{
    void* storage = Allocate(0x69d0);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E82410(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14152CA60;
        Field<Entity::Methods*>(entity, 0x5960) = &g_methods_141520E20;
        Field<Entity::Methods*>(entity, 0x5968) = &g_methods_14151A9C0;
        Init_140EDFC40(reinterpret_cast<byte*>(entity) + 0x6790);
        Init_140EE1C50(reinterpret_cast<byte*>(entity) + 0x6878);
        Field<int>(entity, 0x69b8) = -1;
    }
    else
        entity = nullptr;

    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140d83650 symbol=CreateEntity_140D83650 status=cleaned name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateEntity_140D83650(void*, const char* name)
{
    void* storage = Allocate(0x69b0);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140E82410(entity);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14152BB60;
        Field<Entity::Methods*>(entity, 0x5960) = &g_methods_141519758;
        Field<Entity::Methods*>(entity, 0x5968) = &g_methods_141518290;
        Init_140EDFC40(reinterpret_cast<byte*>(entity) + 0x6790);
        Init_140EE1C50(reinterpret_cast<byte*>(entity) + 0x6878);
    }
    else
        entity = nullptr;

    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140d85080 symbol=CreateEntity_140D85080 status=cleaned name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateEntity_140D85080(void*, const char* name)
{
    void* storage = Allocate(0xce0);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141535060;
        Init_140B87100(reinterpret_cast<byte*>(entity) + 0xb10);
        Field<Entity::Methods*>(entity, 0xb10) = &g_methods_14152B210;
    }
    else
        entity = nullptr;

    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140d83bd0 symbol=CreateEntity_140D83BD0 status=cleaned name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateEntity_140D83BD0(void*, const char* name)
{
    void* storage = Allocate(0xb90);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141529180;
        Field<int>(entity, 0xb18) = 0;
        Field<int>(entity, 0xb28) = -1;
        Field<int>(entity, 0xb2c) = 0;
        Field<Entity::Methods*>(entity, 0xb10) = &g_methods_1414DA970;
        Field<int>(entity, 0xb40) = 0;
        Field<int>(entity, 0xb50) = -1;
        Field<int>(entity, 0xb54) = 0;
        Field<Entity::Methods*>(entity, 0xb38) = &g_methods_1414DA970;
        Field<int>(entity, 0xb68) = 0;
        Field<int>(entity, 0xb78) = -1;
        Field<int>(entity, 0xb7c) = 0;
        Field<Entity::Methods*>(entity, 0xb60) = &g_methods_1414DA970;
    }
    else
        entity = nullptr;

    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}

// @decomp va=0x140d84670 symbol=CreateEntity_140D84670 status=cleaned name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateEntity_140D84670(void*, const char* name)
{
    void* storage = Allocate(0xc20);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        Field<int>(entity, 0xb60) = -1;
        Field<u64>(entity, 0xb68) = 0;
        Field<int>(entity, 0xb64) = 0;
        Field<int>(entity, 0xb80) = 0;
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_14152FAA0;
        Field<int>(entity, 0xbd0) = 0;
        Field<int>(entity, 0xbe0) = -1;
        Field<int>(entity, 0xbe4) = 0;
        Field<Entity::Methods*>(entity, 0xbc8) = &g_methods_1414DA970;
        Field<int>(entity, 0xbf8) = 0;
        Field<int>(entity, 0xc08) = -1;
        Field<int>(entity, 0xc0c) = 0;
        Field<Entity::Methods*>(entity, 0xbf0) = &g_methods_1414DA970;
    }
    else
        entity = nullptr;

    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}
} // namespace src_u1

// --- Merged from sw3_item_physics_large.cpp ---
namespace src_u2 {
// Server create item physics.
namespace ItemPhysics
{
struct Vector { float x, y, z; Vector(float a, float b, float c) : x(a), y(b), z(c) {} };
struct Object
{
    struct Methods { void* pad[23]; void (*Wake)(Object*); };
    Methods* methods;
};
struct Collision
{
    char pad[0x28];
    unsigned flags;
    unsigned char solid;
};
struct Item
{
    struct Methods { void* pad[174]; void (*Prepare)(Item*); };
    Methods* methods;
    char pad[0x58 - 8];
    short index;
    char gap[0xde - 0x5a];
    short model;
    char gap2[0x230 - 0xe0];
    unsigned flags;
    char gap3[0x328 - 0x234];
    Collision collision;
    char gap4[0x11f0 - 0x328 - sizeof(Collision)];
    bool trigger;
};
extern void SetSolid_140B72690(Collision*, int);
extern void SetSolidFlags_140B72A90(Collision*, unsigned);
extern Vector& GetOrigin_140B38600(Item*);
extern Vector& GetAngles_140B38640(Item*);
extern Object* CreatePhysics_140BD60B0(Item*, int, Vector&, Vector&, void*);
extern void SetObject_140B5D5E0(Item*, Object*);
extern void SetMoveType_140CFA4A0(Item*, int, int);
extern void DropToFloor_140E36C90(Item*, unsigned, Vector);
}
using namespace ItemPhysics;

// @decomp va=0x140d66340 symbol=CreateItemPhysics status=cleaned name=CreateItemPhysics subsys=server_and_world
extern "C" bool CreateItemPhysics(Item* self)
{
    unsigned flags = self->collision.flags | (self->trigger ? 16 : 24);
    if (self->index != -1 && !(self->flags & 1))
    {
        self->methods->Prepare(self);
        int oldSolid = self->collision.solid;
        unsigned oldFlags = self->collision.flags;
        SetSolid_140B72690(&self->collision, 6);
        SetSolidFlags_140B72A90(&self->collision, flags);
        int model = self->model;
        Object* obj = CreatePhysics_140BD60B0(self, model, GetOrigin_140B38600(self), GetAngles_140B38640(self), nullptr);
        if (obj)
        {
            SetObject_140B5D5E0(self, obj);
            SetMoveType_140CFA4A0(self, 7, 0);
            obj->methods->Wake(obj);
            return true;
        }
        SetSolid_140B72690(&self->collision, oldSolid);
        SetSolidFlags_140B72A90(&self->collision, oldFlags);
    }
    SetSolid_140B72690(&self->collision, 2);
    SetSolidFlags_140B72A90(&self->collision, static_cast<volatile Item*>(self)->collision.flags | flags);
    DropToFloor_140E36C90(self, 0x200420b, Vector{0, 0, 1});
    return true;
}
} // namespace src_u2

// --- Merged from sw3_movie_factory_large.cpp ---
namespace src_u3 {
// Server CEntityFactory helper: create entity.

namespace WorldFactory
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
        void (*Destroy)(Entity*, int);
        void* reserved[23];
        bool (*Init)(Entity*, const char*);
    }* methods;
};

extern Allocator* g_pMemAlloc; // 0x14d40b538
extern "C" Allocator* CreateGlobalMemAlloc(); // 0x140462930
extern "C" void* FactoryMemset_14119FFD0(void*, int, size_t);

static FORCEINLINE void* Allocate(size_t size)
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    void* storage = g_pMemAlloc->Allocate(size);
    FactoryMemset_14119FFD0(storage, 0, size);
    return storage;
}

}

using namespace WorldFactory;

// Keep the allocation and the object pointer distinct across the constructor.
static FORCEINLINE Entity* AsEntity(void* storage)
{
    return reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
}

template<typename T>
static FORCEINLINE volatile T& Field(Entity* entity, size_t offset)
{
    return *reinterpret_cast<volatile T*>(reinterpret_cast<byte*>(entity) + offset);
}

extern "C" Entity* ConstructEntity_140CE3770(void*, bool);
extern "C" Entity::Methods g_methods_141520F88;

// @decomp va=0x140d83ae0 symbol=CreateEntity_140D83AE0 status=cleaned name=CEntityFactory::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateEntity_140D83AE0(void*, const char* name)
{
    void* storage = Allocate(0xd20);
    Entity* entity = AsEntity(storage);
    if (storage)
    {
        ConstructEntity_140CE3770(entity, false);
        Field<byte>(entity, 0xb17) = 0;
        reinterpret_cast<volatile Entity*>(entity)->methods = &g_methods_141520F88;
        u64 zero = _mm_cvtsi128_si64(_mm_cvtsi64_si128(0));
        Field<u64>(entity, 0xb1c) = zero;
        Field<u64>(entity, 0xb24) = zero;
        Field<int>(entity, 0xd14) = -1;
    }
    else
        entity = nullptr;

    if (!entity->methods->Init(entity, name))
    {
        entity->methods->Destroy(entity, 1);
        return nullptr;
    }
    return reinterpret_cast<u8*>(entity) + 0x40;
}
} // namespace src_u3
