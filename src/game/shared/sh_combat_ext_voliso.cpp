// @decomp-flags /volatile:iso
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from wc3_marvin_factory_large.cpp ---
namespace src_u0 {
// Source Engine game/shared: CEntityFactory::CreateMarvin implementation.

namespace MarvinFactory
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
    byte pad[0x5960 - 8];
    void* secondary;
    void* tertiary;
    byte reserved[0x6790 - 0x5970];
    byte primary[0xe8];
    byte auxiliary[0x138];
    struct Component
    {
        void* methods;
        void* parent;
        void* secondary;
        void* storage;
        size_t capacity;
        size_t grow;
        int count;
        byte unused[12];
        void* owner;
        bool active;
        int mode;
    } components[2];
};
static_assert(sizeof(Entity) == 0x6a50, "Entity layout");
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void Construct_140E82410(Entity*);
extern void InitPrimary_140EDFC40(void*);
extern void InitAuxiliary_140EE1C50(void*);
extern Entity::Methods methods_1415AB2F8;
extern byte methods_1415AC1F8[], methods_1415AC250[];
extern byte methods_1415993E0[], methods_14159ADB8[];
extern byte methods_141595950[], methods_1415930F8[];

static FORCEINLINE void InitComponent(Entity::Component& c, byte* primary, byte* secondary, int mode)
{
    c.parent = nullptr;
    c.storage = nullptr;
    c.capacity = 0;
    c.grow = 0;
    c.count = 0;
    c.owner = nullptr;
    c.active = false;
    c.methods = primary;
    c.secondary = secondary;
    static_cast<volatile Entity::Component&>(c).mode = mode;
}
}
using namespace MarvinFactory;

// @decomp va=0x14102ceb0 symbol=CreateMarvin_14102CEB0 status=cleaned name=CEntityFactory::CreateMarvin subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CreateMarvin_14102CEB0(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0x6a50);
    Clear_14119FFD0(storage, 0, 0x6a50);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140E82410(entity);
        entity->methods = &methods_1415AB2F8;
        entity->secondary = methods_1415AC1F8;
        entity->tertiary = methods_1415AC250;
        InitPrimary_140EDFC40(entity->primary);
        InitAuxiliary_140EE1C50(entity->auxiliary);
        InitComponent(entity->components[0], methods_1415993E0, methods_14159ADB8, 3);
        InitComponent(entity->components[1], methods_141595950, methods_1415930F8, 4);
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

// --- Merged from wc3_missile_factory_large.cpp ---
namespace src_u1 {
// Source Engine game/shared: CEntityFactory::CreateMissile implementation.

namespace MissileFactory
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
    byte data[0x2560 - 8];
};
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern Entity::Methods methods_1415A35B0;
extern void Construct_140FA9F40(Entity*);
extern float origin_167215060[3];
extern byte* globals_14D4EC368;
extern byte* setting_1427D0548;
extern byte* setting_1427CFEA8;
template<class T> static FORCEINLINE T& Field(byte* p, size_t offset)
{
    return *reinterpret_cast<T*>(p + offset);
}
}
using namespace MissileFactory;

// @decomp va=0x140fdf2d0 symbol=CreateMissile_140FDF2D0 status=cleaned name=CEntityFactory::CreateMissile subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CreateMissile_140FDF2D0(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0x2560);
    Clear_14119FFD0(storage, 0, 0x2560);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140FA9F40(entity);
        entity->methods = &methods_1415A35B0;
        _ReadWriteBarrier();
        byte* p = reinterpret_cast<byte*>(entity);
        Field<int>(p, 0x24c8) = -1;
        Field<u64>(p, 0x24dc) = 0;
        Field<int>(p, 0x24d8) = 0;
        Field<int>(p, 0x2554) = -1;
        Field<volatile u16>(p, 0x24f0) = 0;
        p[0x24f2] = 0;
        p[0x23cd] = 0;
        Field<u64>(p, 0x24ac) = 0;
        Field<float>(p, 0x24cc) = origin_167215060[0];
        Field<float>(p, 0x24d0) = origin_167215060[1];
        Field<float>(p, 0x24d4) = origin_167215060[2];
        Field<void*>(p, 0x1228) = nullptr;
        if (p[0x24e4])
        {
            short index = Field<short>(p, 0x58);
            if (index != -1)
            {
                short* flags = Field<short*>(globals_14D4EC368, 0x78);
                _InterlockedOr16(flags + index + 32, 0x200);
            }
            p[0x24e4] = 0;
        }
        p[0x2400] = 0;
        Field<int>(p, 0x2470) = Field<int>(setting_1427D0548, 0x68);
        float value = Field<float>(setting_1427CFEA8, 0x68);
        Field<float>(p, 0x24b4) = value;
        Field<float>(p, 0x24b8) = value;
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

// --- Merged from wc3_zipline_end_factory_large.cpp ---
namespace src_u2 {
// Source Engine game/shared: CEntityFactory::CreateZiplineEnd implementation.

namespace ZiplineEndFactory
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
    byte data[0xb30 - 8];
};
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
struct Vector { float x, y, z; };
extern const Vector invalidVector_141F06DE0;
extern Entity::Methods methods_1415A7D60;
extern void Construct_140CE3770(Entity*, bool);
}
using namespace ZiplineEndFactory;

// @decomp va=0x140fdf1e0 symbol=CreateZiplineEnd_140FDF1E0 status=cleaned name=CEntityFactory::CreateZiplineEnd subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CreateZiplineEnd_140FDF1E0(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0xb30);
    Clear_14119FFD0(storage, 0, 0xb30);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140CE3770(entity, false);
        entity->methods = &methods_1415A7D60;
        _ReadWriteBarrier();
        byte* p = reinterpret_cast<byte*>(entity);
        *reinterpret_cast<int*>(p + 0xb10) = 0;
        *reinterpret_cast<int*>(p + 0xb18) = -1;
        *reinterpret_cast<Vector*>(p + 0xb1c) = invalidVector_141F06DE0;
        *reinterpret_cast<int*>(p + 0x320) = 1;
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
