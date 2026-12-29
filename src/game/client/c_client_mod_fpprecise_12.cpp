// Client trace: executes a line trace through the engine trace interface.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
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
    u32 flags;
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

extern "C" TraceEngine* g_EngineTrace_14D413E80;
extern "C" byte* g_Debug_14232E468;
extern "C" void DrawTrace_1405A9CA0(Trace*, Vector*);

static FORCEINLINE Vector* VectorArg(Value& slot)
{
    return slot.type == 0x40000 ? reinterpret_cast<Vector*>(reinterpret_cast<byte*>(&slot) + 4) : nullptr;
}

static FORCEINLINE int Count(VM* vm)
{
    return vm->top - *reinterpret_cast<u32*>(vm->pad + 0x54);
}

struct Filter
{
    void** table;
    int group;
    void* ignore;
    void* second;
    int flags;
};

extern "C" void* g_FilterTable_141478F30;
}
 
// @decomp va=0x1408aeae0 symbol=TraceLine_1408AEAE0 status=cleaned name=TraceLine subsys=client_entities
extern "C" DECOMP_NOINLINE void TraceLine_1408AEAE0(Vector* start, Vector* end, int mask,
    void* ignore, int group, int flags, int type, Trace* trace, void* second)
{
    Filter filter;
    filter.table = &g_FilterTable_141478F30;
    filter.ignore = ignore;
    filter.flags = group;
    filter.group = 0;
    filter.second = nullptr;
    if (second)
        filter.second = second;
    Ray ray;
    ray.transform = nullptr;
    InitLineRay_1401D1EB0(&ray, start, end);
    ray.tail = flags;
    filter.group = type;
    g_EngineTrace_14D413E80->TraceRay(&ray, mask, &filter, trace);
    if (*reinterpret_cast<int*>(g_Debug_14232E468 + 0x6c))
        DrawTrace_1405A9CA0(trace, end);
}
