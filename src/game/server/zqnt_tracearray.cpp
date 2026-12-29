// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Squirrel binding tracing a line and returning an array of hit server entities.
#include "vscript/script_instance.h"

namespace
{
using namespace ScriptBinding;
struct Vector
{
    float x, y, z;
};

#pragma pack(push, 4)
struct alignas(16) Ray
{
    Vector start;
    u32 startPadding;
    Vector delta;
    u32 deltaPadding;
    u32 offsetX;
    u64 offsetYZ;
    u32 offsetPadding;
    u32 extentX;
    u64 extentYZ;
    u64 extentPaddingAndAxisX;
    u32 axisY;
    volatile u64 axisZAndPadding;
    void* transform;
    float flags;
    volatile bool isRay;
    bool isSwept;
    u16 reserved;
    union
    {
        void* user;
        struct { u32 low, tail; };
    };
};
#pragma pack(pop)
static DECOMP_NOINLINE void InitLineRay_1401D1EB0(Ray* ray, const Vector* start, const Vector* end)
{
    const float x = ray->delta.x = end->x - start->x;
    const float y = ray->delta.y = end->y - start->y;
    const float z = ray->delta.z = end->z - start->z;
    ray->isSwept = x * x + y * y + z * z != 0.0f;
    ray->extentYZ = 0;
    ray->extentX = 0;
    ray->extentPaddingAndAxisX = 0;
    ray->axisY = 0;
    ray->axisZAndPadding = 0x3f800000;
    ray->transform = nullptr;
    ray->isRay = true;
    ray->flags = 0;
    ray->user = nullptr;
    ray->offsetYZ = 0;
    ray->offsetX = 0;
    ray->start.x = start->x;
    ray->start.y = start->y;
    ray->start.z = start->z;
    ray->startPadding = 0;
    ray->deltaPadding = 0;
    ray->offsetPadding = 0;
}


struct Trace
{
    u8 prefix[0x30];
    float fraction;
    u8 reserved[5];
    bool startSolid;
    u8 gap[0x16];
    float fractionLeftSolid;
    u8 padding[0x12c];
};

struct TraceEngine
{
    virtual void Reserved() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void TraceRay(Ray*, int, void*, Trace*) = 0;
    virtual void TraceWorld(Ray*, int, Trace*) = 0;
};

extern "C" TraceEngine* g_EngineTrace_14D4EC380;
extern "C" byte* g_Debug_142394A18;
extern "C" void DrawTrace_140B37D60(Trace*, Vector*);

static FORCEINLINE Vector* VectorArg(Value& slot)
{
    return slot.type == 0x40000 ? reinterpret_cast<Vector*>(reinterpret_cast<byte*>(&slot) + 4) : nullptr;
}

static FORCEINLINE int Count(VM* vm)
{
    return vm->top - *reinterpret_cast<u32*>(vm->pad + 0x54);
}

struct Entity;
struct List
{
    Entity** entries;
    s64 capacity, grow;
    s64 reserved;
    Entity* local[16];
    int count, index;
};
struct Filter
{
    void** table;
    int group;
    void* first;
    void* ignore;
    int flags;
    List excluded;
    List hits;
};
extern "C" void* g_Methods_1414EB5B0;
extern "C" SQTypeTag g_EntityTag_1423A29D0;
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_140B5EB70(Entity*);
extern "C" void Append_1410621F0(VM*, int);
extern "C" void Destroy_1408B66D0(Filter*);
}

// @decomp va=0x140c49900 symbol=TraceEntities_140C49900 status=cleaned name=TraceEntities subsys=server_and_world
extern "C" DECOMP_NOINLINE int TraceEntities_140C49900(VM* vm)
{
    int count = Count(vm);
    Vector* start = VectorArg(vm->args[1]);
    Vector* end = VectorArg(vm->args[2]);
    int mask = 0x46404033;
    if (count >= 4 && (vm->args[3].type & 0x4000000))
        mask = vm->args[3].type == 0x5000004 ? int(vm->args[3].number) : vm->args[3].integer;
    int flags = 0;
    if (count >= 5 && (vm->args[4].type & 0x4000000))
        flags = vm->args[4].type == 0x5000004 ? int(vm->args[4].number) : vm->args[4].integer;
    void* ignore = nullptr;
    if (count >= 6)
    {
        Value arg = vm->args[5];
        if (arg.type != 0x1000001)
            ignore = CastType(ignore, &arg, &g_EntityTag_1423A29D0);
    }
    Filter filter;
    filter.group = 0;
    filter.first = nullptr;
    filter.ignore = ignore;
    filter.flags = flags;
    filter.excluded.entries = filter.excluded.local;
    filter.table = &g_Methods_1414EB5B0;
    filter.excluded.capacity = 16;
    filter.excluded.grow = -1;
    filter.excluded.reserved = 0;
    filter.excluded.count = 0;
    filter.excluded.index = 0;
    filter.hits.entries = filter.hits.local;
    filter.hits.capacity = 16;
    filter.hits.grow = -1;
    filter.hits.reserved = 0;
    filter.hits.count = 0;
    filter.hits.index = 0;
    Ray ray;
    ray.transform = nullptr;
    InitLineRay_1401D1EB0(&ray, start, end);
    ray.tail = 0;
    ray.flags = 0;
    Trace trace;
    g_EngineTrace_14D4EC380->TraceRay(&ray, mask, &filter, &trace);
    if (*reinterpret_cast<int*>(g_Debug_142394A18 + 0x6c))
        DrawTrace_140B37D60(&trace, end);
    NewArray_141062040(vm, 0);
    s64 size = filter.hits.count;
    for (s64 i = 0; i < size; ++i)
    {
        auto* entity = filter.hits.entries[i];
        if (!entity)
            continue;
        if (Value* instance = GetInstance_140B5EB70(entity))
        {
            Value value = *instance;
            RefCounted* object = value.object;
            u32 refs = value.type & 0x08000000;
            if (refs)
                ++object->refs;
            const u32 index = vm->top++;
            Value* slot = vm->stack + index;
            if (refs)
                ++object->refs;
            ReplaceSlot(*slot, value);
            if (refs && !--object->refs)
                object->Release();
            Append_1410621F0(vm, -2);
        }
    }
    Destroy_1408B66D0(&filter);
    return 1;
}
