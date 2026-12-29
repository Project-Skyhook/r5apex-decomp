// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "vscript/script_instance.h"
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>

// --- Merged from zqce_trace_lines_job_8b6c40.cpp ---
namespace src_m0 {
// Client trace: processes a batch of line traces for a trace job.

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
} // namespace src_m0

// --- Merged from zqce_tracearray.cpp ---
namespace src_m1 {
// Squirrel binding tracing a line and returning an array of hit client entities.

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
extern "C" void* g_Methods_14144D7B0;
extern "C" SQTypeTag g_EntityTag_141F30CF0;
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_1407D9330(Entity*);
extern "C" void Append_1410621F0(VM*, int);
extern "C" void Destroy_1408B66D0(Filter*);
}

// @decomp va=0x1408b6790 symbol=TraceEntities_1408B6790 status=cleaned name=TraceEntities subsys=client_entities
extern "C" DECOMP_NOINLINE int TraceEntities_1408B6790(VM* vm)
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
            ignore = CastType(ignore, &arg, &g_EntityTag_141F30CF0);
    }
    Filter filter;
    filter.group = 0;
    filter.first = nullptr;
    filter.ignore = ignore;
    filter.flags = flags;
    filter.excluded.entries = filter.excluded.local;
    filter.table = &g_Methods_14144D7B0;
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
    g_EngineTrace_14D413E80->TraceRay(&ray, mask, &filter, &trace);
    if (*reinterpret_cast<int*>(g_Debug_14232E468 + 0x6c))
        DrawTrace_1405A9CA0(&trace, end);
    NewArray_141062040(vm, 0);
    s64 size = filter.hits.count;
    for (s64 i = 0; i < size; ++i)
    {
        auto* entity = filter.hits.entries[i];
        if (!entity)
            continue;
        if (Value* instance = GetInstance_1407D9330(entity))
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
} // namespace src_m1

// --- Merged from zqnt_evaltime.cpp ---
namespace src_m2 {
namespace
{
struct Timeline
{
    byte pad0[0x370];
    float start, middle, end, cycle;
    int low;
    byte pad1[4];
    int mid;
    byte pad2[4];
    int high;
    byte pad3[0xa7c-0x394];
    float altStart, altMiddle, altEnd;
    int altLow;
    int pad4;
    int altMid;
    byte pad5[0xf80-0xa94];
    int wraps;
};
struct Player
{
    byte pad[0x12e8];
    Timeline timeline;
};
}

// @decomp va=0x1408a2fe0 symbol=EvaluateTimeline_1408A2FE0 status=cleaned name=EvaluateTimeline subsys=client_entities
extern "C" float EvaluateTimeline_1408A2FE0(int mode, void*, Player* player, const Timeline* timeline, float position)
{
    if (!player)
        return 1.0f;
    if (!timeline)
        timeline = &player->timeline;

    int low = -1, mid = -1, high = -1;
    float start = -1.0f;
    float middle = start;
    float end = start;
    if (mode == 2)
    {
        low = timeline->altLow;
        end = timeline->altEnd;
        mid = timeline->altMid;
        start = timeline->altStart;
        middle = timeline->altMiddle;
        high = static_cast<int>(end);
    }
    if (low < 0)
        low = timeline->low;
    if (mid < 0)
        mid = timeline->mid;
    if (high < 0)
        high = timeline->high;
    if (start < 0.0f)
        start = timeline->start;
    if (middle < 0.0f)
        middle = timeline->middle;
    if (end < 0.0f)
        end = timeline->end;

    const float cycle = timeline->cycle;
    if (!timeline->wraps)
    {
        if (position <= start)
            goto finish;
        if (position >= middle)
        {
            if (high >= 0 && !(end < 0.0f))
            {
                if (position >= end)
                    low = high;
                else
                    low = static_cast<int>((position - middle) / (end - middle) * (high - mid) + mid);
            }
            else
                low = mid;
        }
        else
            low = static_cast<int>((position - start) / (middle - start) * (mid - low) + low);
        goto finish;
    }

    if (position <= start)
        goto finish;
    if (position >= middle)
    {
        if (end < 0.0f)
            low = mid;
        else if (position > end)
            low = high;
        else
            low = static_cast<int>((mid - high) * cycle / (position - middle + cycle)) + high;
    }
    else
        low = static_cast<int>((low - mid) * cycle / (position - start + cycle)) + mid;
finish:
    return static_cast<float>(low);
}
} // namespace src_m2

// --- Merged from zqsclient_anim_delta.cpp ---
namespace src_m3 {
namespace
{
struct Header { byte pad[0xc0]; int sequences; };
struct VirtualModel { byte pad[0x20]; int sequences; };
struct Studio { void* table; Header* header; VirtualModel* model; };
struct Renderable
{
    struct Table
    {
        void* reserve[11];
        const void* (*GetModel)(Renderable*);
    }* table;
};
struct Animating
{
    struct Table
    {
        void* reserved[0x120/8];
        Animating* (*GetSource)(Animating*);
    }* table;
    byte pad0[8];
    Renderable renderable;
    byte pad1[0xc4-0x18];
    float cycle;
    byte pad2[0xf2c-0xc8];
    int sequence;
    byte pad3[4];
    float poses[1];
    byte pad4[0x10e0-0xf38];
    Studio* studio;
    byte pad5[0x14bc-0x10e8];
    int layerSequence[54];
    float layerCycle[1];
};
struct CVar { byte pad[0x6c]; int value; };
extern "C"
{
    extern CVar* g_Enabled_1422C0998;
    void UpdateStudio_1407CA870(Animating*);
    float GetCycleRate_1401D6100(Studio*,int,const float*);
}
static FORCEINLINE float CycleRate(Animating* entity,int seq)
{
    if (!entity->studio && entity->renderable.table->GetModel(&entity->renderable))
        UpdateStudio_1407CA870(entity);
    auto* studio = entity->studio;
    if (studio)
    {
        const int count = !studio->model ? studio->header->sequences : studio->model->sequences;
        if (seq < count && seq >= 0)
            return GetCycleRate_1401D6100(studio,seq,entity->poses);
    }
    return 0.1f;
}
}

// @decomp va=0x1405f3520 symbol=CalculateAnimationDelta_1405F3520 status=cleaned name=CalculateAnimationDelta subsys=client_entities
extern "C" float CalculateAnimationDelta_1405F3520(Animating* self,const float* previous,const int* layer)
{
    if (!previous || !layer || !g_Enabled_1422C0998->value)
        return 0.0f;
    float cycle = 0.0f;
    float rate = 0.0f;
    if (*layer == 0)
    {
        rate = CycleRate(self,self->sequence);
        cycle = self->cycle;
    }
    else if (auto* source = self->table->GetSource(self))
    {
        const auto slot = *layer;
        rate = CycleRate(source,source->layerSequence[slot]);
        cycle = source->layerCycle[slot];
    }
    float delta = cycle - *previous;
    if (delta < 0.0f)
        delta += 1.0f;
    delta *= rate;
    if (0.2f >= delta)
        return 0.0f;
    return delta;
}
} // namespace src_m3

// --- Merged from zqsclient_mover_velocity.cpp ---
namespace src_m4 {
namespace
{
struct Vec { float x, y, z; };
struct Mover
{
    struct Table {
        void* reserved[9];
        const Vec* (*GetOrigin)(Mover*);
    }* table;
    byte pad0[0x128-8];
    Vec relativeOrigin;
    byte pad1[0x164-0x134];
    Vec origin;
    byte pad2[0x1440-0x170];
    bool local;
    byte pad3[0x14f4-0x1441];
    int moveMode;
    bool directOrigin;
    byte pad4[3];
    Vec moveStart;
    byte pad5[0x1514-0x1508];
    int moveStartTime;
    byte pad6[12];
    Vec velocity;
    float duration;
    bool physicsMovement;
};
struct Globals { byte pad[0x10]; int time; };
extern "C"
{
    extern Globals* g_Globals_14171F448;
    extern const Vec g_ZeroOrigin_167215070;
    void Warning_1408DDB70(const char*);
    void RefreshEntityMode_14088E9C0(Mover*);
}
static FORCEINLINE __m128 Abs(float value)
{
    return _mm_set_ss(static_cast<float>(fabs(static_cast<double>(value))));
}
static FORCEINLINE void CopyVec(Vec& dest, const Vec& src)
{
    reinterpret_cast<u32&>(dest.x) = reinterpret_cast<const u32&>(src.x);
    reinterpret_cast<u32&>(dest.y) = reinterpret_cast<const u32&>(src.y);
    reinterpret_cast<u32&>(dest.z) = reinterpret_cast<const u32&>(src.z);
}
}

// @decomp va=0x140890770 symbol=SetScriptMoverVelocity_140890770 status=cleaned name=SetScriptMoverVelocity subsys=client_entities
extern "C" void SetScriptMoverVelocity_140890770(Mover* self, const Vec* velocity, float duration)
{
    if (self->physicsMovement)
        return Warning_1408DDB70("This function is not valid with physics-movement scriptmovers.\n");
    if (!self->local)
        return Warning_1408DDB70("Client script can only call this on client-created script movers.\n");

    const __m128 x = Abs(velocity->x);
    const __m128 y = Abs(velocity->y);
    const __m128 z = Abs(velocity->z);
    const __m128 xy = _mm_max_ss(x,y);
    const float maxXY = _mm_cvtss_f32(xy);
    const __m128 maxXYScalar = _mm_set_ss(maxXY);
    const float magnitude = _mm_cvtss_f32(_mm_max_ss(maxXYScalar,z));
    if (!(magnitude <= 0.01f) && duration != 0.0f)
    {
        const auto direct = self->directOrigin;
        self->moveMode = 2;
        float z;
        if (direct)
        {
            reinterpret_cast<u32&>(self->moveStart.x) = reinterpret_cast<const u32&>(self->origin.x);
            reinterpret_cast<u32&>(self->moveStart.y) = reinterpret_cast<const u32&>(self->origin.y);
            _ReadWriteBarrier();
            z = self->origin.z;
        }
        else
        {
            const auto* origin = self->table->GetOrigin(self);
            reinterpret_cast<u32&>(self->moveStart.x) = reinterpret_cast<const u32&>(origin->x);
            reinterpret_cast<u32&>(self->moveStart.y) = reinterpret_cast<const u32&>(origin->y);
            z = origin->z;
        }
        static_cast<volatile Vec&>(self->moveStart).z = z;
        self->moveStartTime = g_Globals_14171F448->time;
        CopyVec(self->velocity,*velocity);
        self->duration = duration;
    }
    else
    {
        self->moveMode = 0;
        const float x = g_ZeroOrigin_167215070.x;
        if (x != self->relativeOrigin.x ||
            g_ZeroOrigin_167215070.y != self->relativeOrigin.y ||
            g_ZeroOrigin_167215070.z != self->relativeOrigin.z)
        {
            auto& relative = static_cast<volatile Vec&>(self->relativeOrigin);
            relative.x = x;
            relative.y = g_ZeroOrigin_167215070.y;
            relative.z = g_ZeroOrigin_167215070.z;
        }
    }
    RefreshEntityMode_14088E9C0(self);
}
} // namespace src_m4

// --- Merged from zqsclient_rotate_script_mover.cpp ---
namespace src_m5 {
namespace
{
struct Vec { float x,y,z; };
struct Mover
{
    struct Table
    {
        void* reserved[9];
        const Vec* (*GetAngles)(Mover*);
    }* table;
    byte pad0[0x164-8];
    Vec angles;
    byte pad1[0x1440-0x170];
    bool local;
    byte pad2[0x14f4-0x1441];
    int mode;
    bool directAngles;
    byte pad3[3];
    Vec startAngles, endAngles;
    float startTime,endTime,lead,tail;
    byte pad4[0x1534-0x1524];
    bool physicsMovement;
};
struct Globals { byte pad[0x10]; float time; };
extern "C"
{
    extern Globals* g_Globals_14171F448;
    bool ValidTimes_14088FDD0(float,float,float);
    void Warning_1408DDB70(const char*,...);
    void RefreshEntityMode_14088E9C0(Mover*);
}
static FORCEINLINE bool Finite(float value)
{
    volatile float check = value;
    return (reinterpret_cast<const volatile unsigned&>(check)&0x7f800000u) != 0x7f800000u;
}
}

// @decomp va=0x1408904c0 symbol=RotateScriptMover_1408904C0 status=cleaned name=RotateScriptMover subsys=client_entities
extern "C" void RotateScriptMover_1408904C0(Mover* self,const Vec* angles,float duration,float lead,float tail)
{
    if (self->physicsMovement)
    {
        Warning_1408DDB70("This function is not valid with physics-movement scriptmovers.\n");
        return;
    }
    if (!self->local)
    {
        Warning_1408DDB70("Client script can only call this on client-created script movers.\n");
        return;
    }
    if (!ValidTimes_14088FDD0(duration,lead,tail))
        return;
    const auto* values = reinterpret_cast<const float*>(angles);
    for (int axis=0;axis<3;++axis)
    {
        const float angle = values[axis];
        if (-360.0f > angle || angle > 360.0f)
        {
            const char* component = axis == 0 ? "pitch" : axis == 1 ? "yaw" : "roll";
            Warning_1408DDB70("Angle values must be between -360.0 and 360.0. (%s is %f)\n",component,static_cast<double>(angle));
            return;
        }
    }
    const float y = angles->y;
    const float z = angles->z;
    const float x = angles->x;
    if (!Finite(x) || !Finite(y) || !Finite(z))
    {
        Warning_1408DDB70("Invalid QAngle created from input! QAngle: < %f, %f, %f >. Input: < %f, %f, %f >\n",
                         static_cast<double>(x),static_cast<double>(y),static_cast<double>(z),
                         static_cast<double>(x),static_cast<double>(y),static_cast<double>(z));
        return;
    }
    const bool direct = self->directAngles;
    self->mode = 1;
    float initialZ;
    if (direct)
    {
        reinterpret_cast<u32&>(self->startAngles.x) = reinterpret_cast<const u32&>(self->angles.x);
        reinterpret_cast<u32&>(self->startAngles.y) = reinterpret_cast<const u32&>(self->angles.y);
        _ReadWriteBarrier();
        initialZ = self->angles.z;
    }
    else
    {
        const auto* current = self->table->GetAngles(self);
        reinterpret_cast<u32&>(self->startAngles.x) = reinterpret_cast<const u32&>(current->x);
        reinterpret_cast<u32&>(self->startAngles.y) = reinterpret_cast<const u32&>(current->y);
        initialZ = current->z;
    }
    static_cast<volatile Vec&>(self->startAngles).z = initialZ;
    Globals* globals = g_Globals_14171F448;
    self->endAngles.x = x;
    self->endAngles.y = y;
    self->endAngles.z = z;
    reinterpret_cast<u32&>(self->startTime) = reinterpret_cast<const u32&>(globals->time);
    self->endTime = duration + globals->time;
    self->lead = lead;
    self->tail = tail;
    RefreshEntityMode_14088E9C0(self);
}
} // namespace src_m5
