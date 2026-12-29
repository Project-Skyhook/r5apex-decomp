// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Squirrel binding performing a hull trace and returning only the hit fraction.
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
extern "C" void InitHullRay_140229510(Ray*, Vector*, Vector*, Vector*, Vector*, Vector*);
extern "C" bool Validate_140C484F0(Vector*, Vector*);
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

struct Filter
{
    void** table;
    int group;
    void* ignore;
    void* second;
    int flags;
};

extern "C" void* g_FilterTable_1414F5BE0;
extern "C" SQTypeTag g_EntityTag_1423A29D0;
extern "C" void Warn_1408DDB70(const char*, ...);
extern "C" void PushFloat_141061DA0(VM*, float);
}

// @decomp va=0x140c486d0 symbol=Script_TraceHullFraction_140C486D0 status=cleaned name=Script_TraceHullFraction subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_TraceHullFraction_140C486D0(VM* vm)
{
    int count = Count(vm);
    Vector* start = VectorArg(vm->args[1]);
    Vector* end = VectorArg(vm->args[2]);
    Vector* mins = VectorArg(vm->args[3]);
    Vector* maxs = VectorArg(vm->args[4]);
    union { Value arg; Vector up; };
    void* ignore;
    bool valid;
    if (vm->args[5].type == 0x1000001)
    {
        ignore = nullptr;
        valid = true;
    }
    else
    {
        arg = vm->args[5];
        ignore = CastType(vm, &arg, &g_EntityTag_1423A29D0);
        valid = ignore != nullptr;
    }
    if (valid)
    {
        void* other = nullptr;
        if (count >= 7)
        {
            arg = vm->args[6];
            other = arg.type == 0x1000001 ? nullptr : CastType(vm->args, &arg, &g_EntityTag_1423A29D0);
        }
        if (!Validate_140C484F0(mins, maxs))
            return 0;
        up.x = 0;
        up.y = 0;
        up.z = 1;
        Ray ray;
        ray.transform = nullptr;
        InitHullRay_140229510(&ray, start, end, mins, maxs, &up);
        Filter filter;
        ray.user = nullptr;
        filter.table = &g_FilterTable_1414F5BE0;
        filter.ignore = ignore;
        filter.group = 0;
        filter.flags = 0;
        filter.second = other;
        Trace trace;
        g_EngineTrace_14D4EC380->TraceRay(&ray, 0x2000b, &filter, &trace);
        if (*reinterpret_cast<int*>(g_Debug_142394A18 + 0x6c))
            DrawTrace_140B37D60(&trace, end);
        const auto address = _mm_cvtsi64_si128(reinterpret_cast<s64>(vm));
        if (trace.fractionLeftSolid != 0 && trace.startSolid)
            PushFloat_141061DA0(reinterpret_cast<VM*>(_mm_cvtsi128_si64(address)), 0.0f);
        else
            PushFloat_141061DA0(reinterpret_cast<VM*>(_mm_cvtsi128_si64(address)), trace.fraction);
        return 1;
    }
    else
    {
        Warn_1408DDB70("Invalid parameter ignoreEntity. Must be a valid entity or null type");
        return -1;
    }
}
