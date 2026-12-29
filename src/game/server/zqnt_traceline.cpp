// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Squirrel binding performing a server line trace and returning a hit result table.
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
};
extern "C" void* g_Methods_1414F5C48;
extern "C" SQTypeTag g_EntityTag_1423A29D0;
extern "C" void TraceLine_140C41E00(Vector*, Vector*, int, void*, int, int, int, Trace*, void*);
extern "C" void Warn_1408DDB70(const char*, ...);
extern "C" bool Populate_140C48C30(VM*, int, Filter*);
extern "C" void Destroy_140716530(Filter*);
extern "C" int g_ResultType_142394D18;
extern "C" void NewTable_141063280(VM*, int);
extern "C" void WriteTraceResult_140C488F0(VM*, Trace*);
}

// @decomp va=0x140c48e60 symbol=ScriptTraceLine_140C48E60 status=cleaned name=ScriptTraceLine subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptTraceLine_140C48E60(VM* vm, int options)
{
    int count = Count(vm);
    Vector* start = VectorArg(vm->args[1]);
    Vector* end = VectorArg(vm->args[2]);
    int mask = 0x2400b;
    if (count >= 5 && (vm->args[4].type & 0x4000000))
        mask = vm->args[4].type == 0x5000004 ? int(vm->args[4].number) : vm->args[4].integer;
    int group = 0;
    if (count >= 6 && (vm->args[5].type & 0x4000000))
        group = vm->args[5].type == 0x5000004 ? int(vm->args[5].number) : vm->args[5].integer;
    void* other = nullptr;
    Value arg;
    if (count >= 7)
    {
        __m128 tag = _mm_loadu_ps(reinterpret_cast<float*>(&vm->args[6]));
        _mm_storeu_ps(reinterpret_cast<float*>(&arg), tag);
        other = arg.type == 0x1000001 ? nullptr : CastType(_mm_cvtss_f32(tag), &arg, &g_EntityTag_1423A29D0);
    }
    Trace trace;
    if (count >= 4)
    {
        if (vm->args[3].type == 0x8000040)
        {
            alignas(16) Filter filter;
            filter.table = &g_Methods_1414F5C48;
            filter.group = 0;
            filter.first = nullptr;
            filter.flags = group;
            filter.excluded.entries = filter.excluded.local;
            filter.ignore = reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
            filter.excluded.capacity = 16;
            filter.excluded.grow = -1;
            filter.excluded.reserved = 0;
            filter.excluded.count = 0;
            filter.excluded.index = 0;
            if (other)
                filter.ignore = other;
            if (!Populate_140C48C30(vm, 4, &filter))
            {
                Warn_1408DDB70("Could not create TraceFilter with array parameter ignoreEnts. Make sure array only contains valid entities");
                Destroy_140716530(&filter);
                return -1;
            }
            Ray ray;
            ray.transform = nullptr;
            InitLineRay_1401D1EB0(&ray, start, end);
            ray.tail = options;
            ray.flags = 0;
            g_EngineTrace_14D4EC380->TraceRay(&ray, mask, &filter, &trace);
            if (*reinterpret_cast<int*>(g_Debug_142394A18 + 0x6c))
                DrawTrace_140B37D60(&trace, end);
            Destroy_140716530(&filter);
        }
        else
        {
            void* ignore;
            bool valid;
            if (vm->args[3].type == 0x1000001)
            {
                ignore = nullptr;
                valid = true;
            }
            else
            {
                arg = vm->args[3];
                ignore = CastType(vm->args, &arg, &g_EntityTag_1423A29D0);
                valid = ignore != nullptr;
            }
            if (valid)
                TraceLine_140C41E00(start, end, mask, ignore, group, options, 0, &trace, other);
            else
            {
                Warn_1408DDB70("Invalid parameter ignoreEntity. Must be a valid entity or null type");
                return -1;
            }
        }
    }
    else
    {
        TraceLine_140C41E00(start, end, mask, nullptr, group, options, 0, &trace, other);
    }
    NewTable_141063280(vm, g_ResultType_142394D18);
    WriteTraceResult_140C488F0(vm, &trace);
    return 1;
}
