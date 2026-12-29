// Client trace: processes a batch of line traces for a trace job.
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
extern "C" int g_Count_164C68D18;
extern "C" long g_Clear_164C68D50;
extern "C" Vector* g_Starts_164C68D00;
extern "C" Vector* g_Ends_164C68D20;
extern "C" int g_Mask_164C68D40;
extern "C" int g_Group_164C68D44;
extern "C" void* g_Ignore_164C68D48;
}

// @decomp va=0x1408b6c40 symbol=TraceLinesJob_1408B6C40 status=cleaned name=TraceLinesJob subsys=client_entities
extern "C" DECOMP_NOINLINE void TraceLinesJob_1408B6C40(void* context)
{
    int chunk = g_Count_164C68D18 / 2;
    int first = int(reinterpret_cast<size_t>(context)) * chunk;
    int last = first + chunk;
    if (last >= g_Count_164C68D18)
        last = g_Count_164C68D18;
    for (int i = first; i < last; ++i)
    {
        if (_InterlockedCompareExchange(&g_Clear_164C68D50, 1, 1))
            break;
        Vector* end = g_Ends_164C68D20 + i;
        int mask = g_Mask_164C68D40;
        Filter filter;
        filter.group = 0;
        filter.table = &g_FilterTable_141478F30;
        filter.ignore = g_Ignore_164C68D48;
        filter.second = nullptr;
        filter.flags = g_Group_164C68D44;
        Ray ray;
        ray.transform = nullptr;
        InitLineRay_1401D1EB0(&ray, g_Starts_164C68D00 + i, end);
        ray.tail = 0;
        filter.group = 1;
        Trace trace;
        g_EngineTrace_14D413E80->TraceRay(&ray, mask, &filter, &trace);
        if (*reinterpret_cast<int*>(g_Debug_14232E468 + 0x6c))
            DrawTrace_1405A9CA0(&trace, end);
        if (trace.fraction == 1.0f)
        {
            _InterlockedExchange(&g_Clear_164C68D50, 1);
            break;
        }
    }
}
