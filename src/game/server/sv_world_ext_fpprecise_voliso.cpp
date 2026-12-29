// @decomp-flags /volatile:iso /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from sw2_dissolve_init_large.cpp ---
namespace src_u0 {
// Server init server entity.

namespace EntityDissolveInit
{
struct Entity
{
    void* methods;
    byte pad[0x58 - 8];
    short index;
    byte base[0xb10 - 0x5a];
    float values[7];
    int first, second, third;
    byte reserved[8];
    float origin[3];
    int magnitude;
};
extern void Finish_140D35C90(Entity*);
extern void Construct_140CE3770(Entity*, int);
extern byte methods_141521878[];
struct EntityList
{
    byte reserved[0x78];
    short* changeFlags;
};
extern EntityList* list_14D4EC368;

template<class T>
static FORCEINLINE void Set(Entity* entity, T& field, const T& value)
{
    if (field != value)
    {
        short index = entity->index;
        if (index != -1)
            _InterlockedOr16(list_14D4EC368->changeFlags + 32 + index, 0x200);
        field = value;
    }
}
}
using namespace EntityDissolveInit;

// @decomp va=0x140d35aa0 symbol=InitServerEntity_140D35AA0 status=cleaned name=InitServerEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE Entity* InitServerEntity_140D35AA0(Entity* entity)
{
    Construct_140CE3770(entity, 0);
    entity->methods = methods_141521878;
    for (int i = 0; i < 7; ++i)
        entity->values[i] = 0;
    entity->origin[0] = entity->origin[1] = entity->origin[2] = 0;
    Set(entity, entity->values[0], 0.0f);
    Set(entity, entity->magnitude, 250);
    Set(entity, entity->third, 0);
    Set(entity, entity->second, entity->third);
    Set(entity, entity->first, entity->second);
    Finish_140D35C90(entity);
    return entity;
}
} // namespace src_u0

// --- Merged from sw2_entity_init_large.cpp ---
namespace src_u1 {
// Server init server entity.

namespace ServerEntityInit
{
struct Entity
{
    void* methods;
    byte pad[0x58 - 8];
    short index;
    byte base[0xb10 - 0x5a];
    float start, end;
    void* first;
    void* second;
    float scale;
    byte mode;
    bool active, flag1, flag2, flag3;
    float minimum, maximum, offset;
    char name[0x108];
    void* owner;
};
extern void Construct_140CE3770(Entity*, int);
extern byte methods_141531568[];
struct EntityList
{
    byte reserved[0x78];
    short* changeFlags;
};
extern EntityList* list_14D4EC368;

template<class T>
static FORCEINLINE void Set(Entity* entity, T& field, T value)
{
    if (field != value)
    {
        short index = entity->index;
        if (index != -1)
            _InterlockedOr16(list_14D4EC368->changeFlags + 32 + index, 0x200);
        field = value;
    }
}
}
using namespace ServerEntityInit;

// @decomp va=0x140d324f0 symbol=InitServerEntity_140D324F0 status=cleaned name=InitServerEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE Entity* InitServerEntity_140D324F0(Entity* entity)
{
    Construct_140CE3770(entity, 0);
    entity->methods = methods_141531568;
    entity->start = entity->end = 0.0f;
    entity->scale = 0.0f;
    entity->minimum = 0.0f;
    entity->maximum = 0.0f;
    entity->offset = 0.0f;
    Set(entity, entity->active, true);
    Set(entity, entity->minimum, 0.0f);
    Set(entity, entity->maximum, 1000.0f);
    Set(entity, entity->scale, 1.0f);
    Set(entity, entity->offset, 0.0f);
    Set(entity, entity->start, 0.0f);
    Set(entity, entity->end, 0.0f);
    entity->first = nullptr;
    entity->second = nullptr;
    _ReadWriteBarrier();
    short index = entity->index;
    if (index != -1)
        _InterlockedOr16(list_14D4EC368->changeFlags + 32 + index, 0x200);
    entity->name[0] = 0;
    entity->owner = nullptr;
    Set(entity, entity->flag1, false);
    Set(entity, entity->flag2, false);
    Set(entity, entity->flag3, false);
    return entity;
}
} // namespace src_u1

// --- Merged from sw2_factory_large.cpp ---
namespace src_u2 {
// Server entity factory instantiation (EntityList).

namespace ServerEntityFactory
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
    int state;
    int flags;
    void* data;
    bool active, enabled;
    float timer;
    byte tail[8];
};
static_assert(sizeof(Entity) == 0xb30, "Entity layout");
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void Construct_140CE3770(Entity*, int);
extern void Finish_140D028A0(Entity*);
extern Entity::Methods methods_14150D1A0;
struct EntityList
{
    byte reserved[0x78];
    short* changeFlags;
};
extern EntityList* list_14D4EC368;

template<class T>
static FORCEINLINE void Set(Entity* entity, T& field, T value)
{
    if (field != value)
    {
        short index = entity->index;
        if (index != -1)
            _InterlockedOr16(list_14D4EC368->changeFlags + 32 + index, 0x200);
        field = value;
    }
}
}
using namespace ServerEntityFactory;

// @decomp va=0x140d12100 symbol=CreateServerEntity_140D12100 status=cleaned name=CreateServerEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140D12100(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0xb30);
    Clear_14119FFD0(storage, 0, 0xb30);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140CE3770(entity, 0);
        entity->methods = &methods_14150D1A0;
        entity->data = nullptr;
        entity->flags = 0;
        entity->timer = 0.0f;
        Set(entity, entity->state, 0);
        Set(entity, entity->active, true);
        Set(entity, entity->enabled, false);
        Set(entity, entity->timer, 0.0f);
        Finish_140D028A0(entity);
    }
    else
        entity = nullptr;
    if (!entity->methods->init(entity, name))
    {
        entity->methods->destroy(entity, 1);
        return nullptr;
    }
    return entity;
}
} // namespace src_u2

// --- Merged from sw2_target_value_large.cpp ---
namespace src_u3 {
// Server set target value.

namespace ServerTargetValue
{
struct Entity
{
    void* methods;
    byte pad[0x58 - 8];
    short index;
    byte base[0xb10 - 0x5a];
    byte reserved[0x3c];
    float startTime, endTime, startValue, endValue;
};
extern "C" void ScriptError_1408DDB70(const char*, ...);
struct EntityList
{
    byte pad[0x10];
    float time;
    byte reserved[0x64];
    short* changeFlags;
};
extern EntityList* list_14D4EC368;

template<class T>
static FORCEINLINE void Set(Entity* entity, T& field, const T& value)
{
    if (field != value)
    {
        short index = entity->index;
        if (index != -1)
            _InterlockedOr16(list_14D4EC368->changeFlags + 32 + index, 0x200);
        field = value;
    }
}
}
using namespace ServerTargetValue;

// @decomp va=0x140ccb280 symbol=SetTargetValue_140CCB280 status=cleaned name=SetTargetValue subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetTargetValue_140CCB280(Entity* __restrict entity, float target, float delta)
{
    if (delta <= 0)
    {
        ScriptError_1408DDB70("targetTimeDelta must be positive.\n");
        return;
    }
    float ratio = (list_14D4EC368->time - entity->startTime) / (entity->endTime - entity->startTime);
    float t = _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(ratio), _mm_setzero_ps()), _mm_set_ss(1.0f)));
    Set(entity, entity->startValue, entity->startValue + (entity->endValue - entity->startValue) * t);
    Set(entity, entity->endValue, target);
    Set(entity, entity->startTime, list_14D4EC368->time);
    Set(entity, entity->endTime, delta + list_14D4EC368->time);
}
} // namespace src_u3

// --- Merged from sw4_callback_factory_large.cpp ---
namespace src_u4 {
// Server entity factory instantiation (EntityList).

namespace EntityFactory_140E59270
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
    void* slots[6];
    void (*callback)();
    void* more[3];
    int indexLimit, handle;
    void* context;
};
static_assert(sizeof(Entity) == 0xb70, "Entity layout");
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void Construct_140CE3770(Entity*, int);
extern Entity* entities_165D2D670[];
extern volatile size_t count_165DAD670;
extern void Dispatch_140E0C0C0();
extern Entity::Methods methods_1415460E0;
struct EntityList
{
    byte reserved[0x78];
    short* changeFlags;
};
extern EntityList* list_14D4EC368;

template<class T>
static FORCEINLINE void Set(Entity* entity, T& field, T value)
{
    if (field != value)
    {
        short index = entity->index;
        if (index != -1)
            _InterlockedOr16(list_14D4EC368->changeFlags + 32 + index, 0x200);
        field = value;
    }
}
}
using namespace EntityFactory_140E59270;

// @decomp va=0x140e59270 symbol=CreateServerEntity_140E59270 status=cleaned name=CreateServerEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E59270(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0xb70);
    Clear_14119FFD0(storage, 0, 0xb70);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140CE3770(entity, 0);
        entity->methods = &methods_1415460E0;
        entity->slots[0] = nullptr;
        entity->slots[1] = nullptr;
        entity->slots[2] = nullptr;
        entity->slots[3] = nullptr;
        entity->slots[4] = nullptr;
        entity->slots[5] = nullptr;
        entity->callback = nullptr;
        entity->more[0] = nullptr;
        entity->more[1] = nullptr;
        entity->more[2] = nullptr;
        entity->context = nullptr;
        entity->indexLimit = 0xffff;
        entity->handle = -1;
        size_t slot = count_165DAD670;
        count_165DAD670 = slot + 1;
        entities_165D2D670[slot] = entity;
        if (!entity->callback)
            entity->callback = Dispatch_140E0C0C0;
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
} // namespace src_u4

// --- Merged from sw4_entity_factory_140E59F30_large.cpp ---
namespace src_u5 {
// Server entity factory instantiation (EntityList).

namespace EntityFactory_140E59F30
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
    volatile short index;
    byte base[0xb10 - 0x5a];
    byte pad1[0x6e0];
    void** secondary;
    byte pad2[0x138];
    volatile bool active;
    byte tail[15];
};
static_assert(sizeof(Entity) == 0x1340, "Entity layout");
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void Construct_140DF8510(Entity*);
extern void* secondary_14154D8B0;
extern Entity::Methods methods_14155B430;
struct EntityList
{
    byte reserved[0x78];
    short* changeFlags;
};
extern EntityList* list_14D4EC368;

template<class T>
static FORCEINLINE void Set(Entity* entity, T& field, T value)
{
    if (field != value)
    {
        short index = entity->index;
        if (index != -1)
            _InterlockedOr16(list_14D4EC368->changeFlags + 32 + index, 0x200);
        field = value;
    }
}
}
using namespace EntityFactory_140E59F30;

// @decomp va=0x140e59f30 symbol=CreateServerEntity_140E59F30 status=cleaned name=CreateServerEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E59F30(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0x1340);
    Clear_14119FFD0(storage, 0, 0x1340);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140DF8510(entity);
        entity->methods = &methods_14155B430;
        entity->secondary = &secondary_14154D8B0;
        entity->active = false;
        short index = entity->index;
        if (index != -1)
            _InterlockedOr16(list_14D4EC368->changeFlags + 32 + index, 0x200);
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
} // namespace src_u5

// --- Merged from sw4_entity_factory_140E5A460_large.cpp ---
namespace src_u6 {
// Server entity factory instantiation (EntityList).

namespace EntityFactory_140E5A460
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
    volatile short index;
    byte base[0xb10 - 0x5a];
    byte pad1[0x18];
    volatile bool active;
};
static_assert(sizeof(Entity) == 0xb30, "Entity layout");
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void Construct_140CE3770(Entity*, int);
extern Entity::Methods methods_14153A790;
struct EntityList
{
    byte reserved[0x78];
    short* changeFlags;
};
extern EntityList* list_14D4EC368;

template<class T>
static FORCEINLINE void Set(Entity* entity, T& field, T value)
{
    if (field != value)
    {
        short index = entity->index;
        if (index != -1)
            _InterlockedOr16(list_14D4EC368->changeFlags + 32 + index, 0x200);
        field = value;
    }
}
}
using namespace EntityFactory_140E5A460;

// @decomp va=0x140e5a460 symbol=CreateServerEntity_140E5A460 status=cleaned name=CreateServerEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E5A460(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0xb30);
    Clear_14119FFD0(storage, 0, 0xb30);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140CE3770(entity, 0);
        entity->methods = &methods_14153A790;
        entity->active = false;
        short index = entity->index;
        if (index != -1)
            _InterlockedOr16(list_14D4EC368->changeFlags + 32 + index, 0x200);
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
} // namespace src_u6

// --- Merged from sw4_entity_factory_140E5AAE0_large.cpp ---
namespace src_u7 {
// Server entity factory instantiation (EntityList).

namespace EntityFactory_140E5AAE0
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
    void* data;
    volatile int state;
    bool active, enabled, pending;
    Entity* next;
    byte tail[8];
};
static_assert(sizeof(Entity) == 0xb30, "Entity layout");
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void Construct_140CE3770(Entity*, int);
extern Entity* head_16981D1A8;
extern Entity::Methods methods_14154BCC0;
struct EntityList
{
    byte reserved[0x78];
    short* changeFlags;
};
extern EntityList* list_14D4EC368;

template<class T>
static FORCEINLINE void Set(Entity* entity, T& field, T value)
{
    if (field != value)
    {
        short index = entity->index;
        if (index != -1)
            _InterlockedOr16(list_14D4EC368->changeFlags + 32 + index, 0x200);
        field = value;
    }
}
}
using namespace EntityFactory_140E5AAE0;

// @decomp va=0x140e5aae0 symbol=CreateServerEntity_140E5AAE0 status=cleaned name=CreateServerEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E5AAE0(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0xb30);
    Clear_14119FFD0(storage, 0, 0xb30);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140CE3770(entity, 0);
        entity->methods = &methods_14154BCC0;
        entity->state = 0;
        Set(entity, entity->enabled, false);
        entity->pending = false;
        Set(entity, entity->active, false);
        entity->next = head_16981D1A8;
        head_16981D1A8 = entity;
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

// --- Merged from sw4_entity_factory_140E5B620_large.cpp ---
namespace src_u8 {
// Server entity factory instantiation (EntityList).

namespace EntityFactory_140E5B620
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
    byte base[0x63c - 0x5a];
    bool enabled;
    byte extra[0xb10 - 0x63d];
    void** secondary;
    Entity* next;
    int handles[2];
    byte tail[0x18];
};
static_assert(sizeof(Entity) == 0xb40, "Entity layout");
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void Construct_140CE3770(Entity*, bool);
extern Entity* head_16981D1C0;
extern void* secondary_141556B50;
extern Entity::Methods methods_141557538;
struct EntityList
{
    byte reserved[0x78];
    short* changeFlags;
};
extern EntityList* list_14D4EC368;

template<class T>
static FORCEINLINE void Set(Entity* entity, T& field, T value)
{
    if (field != value)
    {
        short index = entity->index;
        if (index != -1)
            _InterlockedOr16(list_14D4EC368->changeFlags + 32 + index, 0x200);
        field = value;
    }
}
}
using namespace EntityFactory_140E5B620;

// @decomp va=0x140e5b620 symbol=CreateServerEntity_140E5B620 status=cleaned name=CreateServerEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E5B620(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0xb40);
    Clear_14119FFD0(storage, 0, 0xb40);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140CE3770(entity, true);
        entity->enabled = false;
        entity->methods = &methods_141557538;
        entity->secondary = &secondary_141556B50;
        entity->handles[0] = entity->handles[1] = -1;
        entity->next = head_16981D1C0;
        head_16981D1C0 = entity;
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

// --- Merged from sw4_handle_array_factory_large.cpp ---
namespace src_u9 {
// Server entity factory instantiation (EntityList).

namespace EntityFactory_140E598B0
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
    struct Entry
    {
        u64 handles;
        int reserved, state;
        byte data[24];
    };
    byte prefix[8];
    Entry entries[256];
    byte tail[8];
};
static_assert(sizeof(Entity) == 0x3320, "Entity layout");
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void Construct_140E0D910(Entity*);
extern Entity::Methods methods_14155AB90;
struct EntityList
{
    byte reserved[0x78];
    short* changeFlags;
};
extern EntityList* list_14D4EC368;

template<class T>
static FORCEINLINE void Set(Entity* entity, T& field, T value)
{
    if (field != value)
    {
        short index = entity->index;
        if (index != -1)
            _InterlockedOr16(list_14D4EC368->changeFlags + 32 + index, 0x200);
        field = value;
    }
}
}
using namespace EntityFactory_140E598B0;

// @decomp va=0x140e598b0 symbol=CreateServerEntity_140E598B0 status=cleaned name=CreateServerEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E598B0(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0x3320);
    Clear_14119FFD0(storage, 0, 0x3320);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140E0D910(entity);
        entity->methods = &methods_14155AB90;
        auto entry = entity->entries;
        for (size_t i = 256; i; --i, ++entry)
        {
            entry->handles = ~0ull;
            entry->state = 0;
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
} // namespace src_u9

// --- Merged from sw4_range_factory_large.cpp ---
namespace src_u10 {
// Server entity factory instantiation (EntityList).

namespace EntityFactory_140E56F90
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
    float start, end;
    byte tail[8];
};
static_assert(sizeof(Entity) == 0xb20, "Entity layout");
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void* Clear_14119FFD0(void*, int, size_t);
extern void Construct_140CE3770(Entity*, int);
extern Entity::Methods methods_141561148;
struct EntityList
{
    byte reserved[0x78];
    short* changeFlags;
};
extern EntityList* list_14D4EC368;

template<class T>
static FORCEINLINE void Set(Entity* entity, volatile T& field, T value)
{
    if (field != value)
    {
        short index = entity->index;
        if (index != -1)
            _InterlockedOr16(list_14D4EC368->changeFlags + 32 + index, 0x200);
        field = value;
    }
}
}
using namespace EntityFactory_140E56F90;

// @decomp va=0x140e56f90 symbol=CreateServerEntity_140E56F90 status=cleaned name=CreateServerEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CreateServerEntity_140E56F90(void*, const char* name)
{
    if (!allocator_14D40B538)
        allocator_14D40B538 = Create_140462930();
    void* storage = allocator_14D40B538->Allocate(0xb20);
    Clear_14119FFD0(storage, 0, 0xb20);
    auto entity = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(storage))));
    if (storage)
    {
        Construct_140CE3770(entity, 0);
        entity->methods = &methods_141561148;
        *reinterpret_cast<volatile u64*>(&entity->start) = 0;
        Set(entity, entity->start, 1000.0f);
        Set(entity, entity->end, 2000.0f);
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
