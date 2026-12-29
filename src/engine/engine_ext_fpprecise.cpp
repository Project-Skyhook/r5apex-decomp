// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <math.h>
#include <algorithm>
#include <functional>
#include <malloc.h>
#include <xmmintrin.h>
#include <string.h>
#include <intrin.h>
#include "vscript/script_numeric.h"

// --- Merged from ec1_adjust_range_large.cpp ---
namespace src_u0 {
// Source Engine engine: AdjustRange implementation.

// @decomp va=0x1401b8880 symbol=AdjustRange_1401B8880 status=cleaned name=AdjustRange subsys=engine_core
extern "C" DECOMP_NOINLINE void AdjustRange_1401B8880(float* low, float* high, float steps)
{
    float zero = -(*low / (*high - *low));
    float grid = floorf(zero * steps + 0.5f) / steps;
    float quantized = floorf(grid * 255.0f + 0.5f) / 255.0f;
    if (quantized > zero)
        *low = *high * quantized / (quantized - 1.0f);
    else
        *high = (quantized - 1.0f) * *low / quantized;
}
} // namespace src_u0

// --- Merged from ec1_clear_expired_text_overlays.cpp ---
namespace src_u1 {
// Source Engine engine: CIVDebugOverlay::ClearExpiredTextOverlays implementation.

namespace
{
struct TextOverlay
{
    byte reserved[0x40];
    char* text;
    float endTime;
    int endTick, endFrame;
    byte pad[0x14];
    TextOverlay* next;
};
struct RenderState
{
    void** methods;
};
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};

extern "C" byte g_OverlayLock_160676D40[];
extern "C" TextOverlay* g_TextOverlays_14B37BE58;
extern "C" int g_OverlayTick_14B37C504, g_OverlayFrame_14B37BCC4;
extern "C" bool g_SkipLocalOverlay_14180A1F0, g_DebugOutput_14B37D969, g_OverlayEnabled_16073AEE8;
extern "C" RenderState g_RenderState_141741310;
extern "C" bool g_UseOverlayTicks_141822D48;
extern "C" float g_OverlayTickInterval_141740D60;
extern "C" int g_OverlayTick_14180A1D4;
extern "C" float g_OverlayTime_14180A140;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void SizedDelete_14117FCF0(void*, size_t);
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);

static FORCEINLINE bool IsExpired(const TextOverlay* overlay)
{
    if (overlay->endTick != -1)
        return overlay->endTick < g_OverlayTick_14B37C504;
    if (overlay->endFrame != -1)
        return overlay->endFrame < g_OverlayFrame_14B37BCC4;
    if (overlay->endTime == 0.01023f)
        return false;
    if (g_SkipLocalOverlay_14180A1F0 || !g_DebugOutput_14B37D969 ||
        reinterpret_cast<bool (*)(RenderState*)>(g_RenderState_141741310.methods[0x128 / sizeof(void*)])(&g_RenderState_141741310))
    {
        if (!g_OverlayEnabled_16073AEE8)
            return false;
    }
    const float current = g_UseOverlayTicks_141822D48
        ? float(g_OverlayTick_14180A1D4) * g_OverlayTickInterval_141740D60
        : g_OverlayTime_14180A140;
    return current >= overlay->endTime;
}
}

// @decomp va=0x140209230 symbol=ClearExpiredTextOverlays_140209230 status=cleaned name=CIVDebugOverlay::ClearExpiredTextOverlays subsys=engine_core
extern "C" DECOMP_NOINLINE void ClearExpiredTextOverlays_140209230(void*)
{
    EnterCriticalSection(g_OverlayLock_160676D40);
    TextOverlay* previous = nullptr;
    auto* overlay = g_TextOverlays_14B37BE58;
    while (overlay)
    {
        if (IsExpired(overlay))
        {
            auto* next = overlay->next;
            if (previous)
            {
                previous->next = next;
                next = overlay->next;
            }
            else
                g_TextOverlays_14B37BE58 = next;
            if (auto* text = overlay->text)
            {
                auto* allocator = g_Allocator_14D40B538;
                if (!allocator)
                {
                    allocator = CreateAllocator_140462930();
                    g_Allocator_14D40B538 = allocator;
                }
                allocator->Free(text);
                overlay->text = nullptr;
            }
            SizedDelete_14117FCF0(overlay, sizeof(TextOverlay));
            overlay = next;
        }
        else
        {
            previous = overlay;
            overlay = overlay->next;
        }
    }
    LeaveCriticalSection(g_OverlayLock_160676D40);
}
} // namespace src_u1

// --- Merged from ec1_collect_resource_budget.cpp ---
namespace src_u2 {
// Source Engine engine: CollectResourceRequestsWithinBudget implementation.

namespace
{
struct ConsoleValue
{
    byte reserved[0x68];
    float real;
    int integer;
};
struct HeapOutput
{
    u64** end;
    u64** limit;
    u64** begin;
};

extern "C" ConsoleValue* g_JobScale_14172E938;
extern "C" ConsoleValue* g_MinJobScale_14172E618;
extern "C" ConsoleValue* g_BudgetOverride_14172E898;
extern "C" ConsoleValue* g_DefaultBudget_14172E758;
extern "C" int g_QueueMode_14C1DF3A4;
extern "C" u64 g_RequestPoolAvailable_1660AD140;
extern "C" byte g_RequestLock_15FA44BC0[];
extern "C" float QuantizeBudget_1411BB900(float);
extern "C" void GatherReadyRequests_1401EC170(u64*, HeapOutput*);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
}

// @decomp va=0x1401eb9e0 symbol=CollectResourceRequestsWithinBudget_1401EB9E0 status=cleaned name=CollectResourceRequestsWithinBudget subsys=engine_core
extern "C" DECOMP_NOINLINE ptrdiff_t CollectResourceRequestsWithinBudget_1401EB9E0(u16* requests, u64* begin)
{
    AcquireSRWLockExclusive(g_RequestLock_15FA44BC0);
    int megs;
    if (g_QueueMode_14C1DF3A4 > 0 && g_BudgetOverride_14172E898->integer >= 0)
        megs = g_BudgetOverride_14172E898->integer;
    else
        megs = g_DefaultBudget_14172E758->integer;

    const float scale = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(g_JobScale_14172E938->real),
        _mm_set_ss(g_MinJobScale_14172E618->real)));
    const u64 budget = static_cast<u64>(QuantizeBudget_1411BB900(static_cast<float>(static_cast<u64>(megs) << 20) * scale));
    begin = static_cast<u64*>(_alloca(32 * sizeof(u64)));
    u64* end = begin;
    u64* limit = begin + 32;
    HeapOutput view{&end, &limit, &begin};
    GatherReadyRequests_1401EC170(begin, &view);
    std::sort_heap(begin, end, std::greater<u64>{});

    u16* output = requests;
    u64 bytes = 0;
    for (u64* item = begin; item != end; ++item)
    {
        const u64 request = *item;
        if (static_cast<s64>(request) >= 0 && g_RequestPoolAvailable_1660AD140 <= bytes + budget)
            break;
        *output++ = static_cast<u16>(request);
        bytes += static_cast<u32>(request >> 16);
    }
    ReleaseSRWLockExclusive(g_RequestLock_15FA44BC0);
    return output - requests;
}
} // namespace src_u2

// --- Merged from ec1_line_ray.cpp ---
namespace src_u3 {
// Source Engine engine: InitLineRay implementation.

namespace
{
struct Vector
{
    float x, y, z;
};

#pragma pack(push, 4)
struct Ray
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
    void* user;
};
#pragma pack(pop)
}

// @decomp va=0x1401d1eb0 symbol=InitLineRay_1401D1EB0 status=cleaned name=InitLineRay subsys=engine_core
extern "C" DECOMP_NOINLINE void InitLineRay_1401D1EB0(Ray* ray, const Vector* start, const Vector* end)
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
} // namespace src_u3

// --- Merged from ec1_overlay_expiry.cpp ---
namespace src_u4 {
// Source Engine engine: UpdateOverlayEndTimes implementation.

namespace
{
struct Overlay
{
    byte reserved[8];
    float endTime;
    Overlay* next;
};
struct TextOverlay
{
    byte reserved[0x48];
    float endTime;
    byte padding[0x1c];
    TextOverlay* next;
};

extern "C" byte g_OverlayLock_160676D40[];
extern "C" Overlay* g_Overlays_14B37BE50;
extern "C" TextOverlay* g_TextOverlays_14B37BE58;
extern "C" bool g_UseOverlayTicks_141822D48;
extern "C" float g_OverlayTickInterval_141740D60;
extern "C" int g_OverlayTick_14180A1D4;
extern "C" float g_OverlayTime_14180A140;
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);

FORCEINLINE float GetNextOverlayTime()
{
    const float current = g_UseOverlayTicks_141822D48
        ? float(g_OverlayTick_14180A1D4) * g_OverlayTickInterval_141740D60
        : g_OverlayTime_14180A140;
    return g_OverlayTickInterval_141740D60 + current;
}
}

// @decomp va=0x140208510 symbol=UpdateOverlayEndTimes_140208510 status=cleaned name=UpdateOverlayEndTimes subsys=engine_core
extern "C" DECOMP_NOINLINE void UpdateOverlayEndTimes_140208510()
{
    EnterCriticalSection(g_OverlayLock_160676D40);
    constexpr float nextFrame = 0.01023f;
    for (auto* item = g_Overlays_14B37BE50; item; item = item->next)
    {
        if (item->endTime == nextFrame)
            item->endTime = GetNextOverlayTime();
    }
    for (auto* item = g_TextOverlays_14B37BE58; item; item = item->next)
    {
        if (item->endTime == nextFrame)
            item->endTime = GetNextOverlayTime();
    }
    LeaveCriticalSection(g_OverlayLock_160676D40);
}
} // namespace src_u4

// --- Merged from ec2_model_bounds_large.cpp ---
namespace src_u5 {
// Source Engine engine: CModelInfoClient::GetModelBounds implementation.

namespace
{
struct Vec
{
    float x, y, z;
};
struct Model
{
    byte reserved[0x110];
    int type;
    unsigned flags;
    Vec mins;
    Vec maxs;
};
struct StudioHeader
{
    byte reserved[0x6c];
    Vec hullMin, hullMax;
    Vec viewMin, viewMax;
};
struct ModelInfo
{
    struct Methods
    {
        void* reserved[6];
        const StudioHeader* (*GetStudioHeader)(ModelInfo*, const Model*);
    }* methods;
};
extern "C" ModelInfo g_ModelInfo_14173B210;
extern "C" Vec g_ZeroVector_167215060;
}

// @decomp va=0x140257f20 symbol=GetModelBounds_140257F20 status=cleaned name=CModelInfoClient::GetModelBounds subsys=engine_core
extern "C" DECOMP_NOINLINE void GetModelBounds_140257F20(ModelInfo*, const Model* model, Vec* mins, Vec* maxs)
{
    if (!model)
    {
        memset(mins, 0, sizeof(*mins));
        memset(maxs, 0, sizeof(*maxs));
        return;
    }
    switch (model->type)
    {
    case 1:
        mins->x = model->mins.x;
        mins->y = model->mins.y;
        mins->z = model->mins.z;
        maxs->x = model->maxs.x;
        maxs->y = model->maxs.y;
        maxs->z = model->maxs.z;
        return;
    case 3:
    {
        const StudioHeader* header = g_ModelInfo_14173B210.methods->GetStudioHeader(&g_ModelInfo_14173B210, model);
        if (header->viewMin.x == g_ZeroVector_167215060.x && header->viewMin.y == g_ZeroVector_167215060.y &&
            header->viewMin.z == g_ZeroVector_167215060.z && header->viewMax.x == g_ZeroVector_167215060.x &&
            header->viewMax.y == g_ZeroVector_167215060.y && header->viewMax.z == g_ZeroVector_167215060.z)
        {
            *mins = header->hullMin;
            *maxs = header->hullMax;
        }
        else
        {
            *mins = header->viewMin;
            *maxs = header->viewMax;
        }
        return;
    }
    }
    memset(mins, 0, sizeof(*mins));
    memset(maxs, 0, sizeof(*maxs));
}
} // namespace src_u5

// --- Merged from ec3_chroma_intensity_large.cpp ---
namespace src_u6 {
// Source Engine engine: RadialIntensity implementation.

extern "C" float Sqrt_141203A58(float);

// @decomp va=0x1402b3a10 symbol=RadialIntensity_1402B3A10 status=cleaned name=RadialIntensity subsys=engine_core
extern "C" DECOMP_NOINLINE float RadialIntensity_1402B3A10(const float* point, float time)
{
    const float x = point[0] - 10.f;
    const float y = point[1] - 1.f;
    const float distance = Sqrt_141203A58(y * y + x * x);
    const float intensity = time * 16.f - distance;
    return _mm_cvtss_f32(_mm_min_ss(
        _mm_max_ss(_mm_set_ss(intensity), _mm_setzero_ps()), _mm_set_ss(1.f)));
}
} // namespace src_u6

// --- Merged from ec3_chroma_sample_large.cpp ---
namespace src_u7 {
// Source Engine engine: Chroma_Sample implementation.

namespace
{
struct Point { float x, y; };
struct Layout
{
    const float *x, *y, *width, *height;
};
using Curve = float (*)(const Point&, float);
extern "C" const Point g_SampleOffsets_141300580[];
}

// @decomp va=0x1402b4c50 symbol=Chroma_Sample_1402B4C50 status=cleaned name=Chroma_Sample subsys=engine_core
extern "C" DECOMP_NOINLINE void Chroma_Sample_1402B4C50(float time, byte* out, const Layout* layout, int count, Curve curve)
{
    for (int i = 0; i < count; ++i)
    {
        float x = layout->x[i];
        float y = layout->y[i];
        float width = layout->width[i];
        float height = layout->height[i];
        float sum = 0;
        const float* offset = &g_SampleOffsets_141300580[0].y;
        for (int j = 0; j != 5; ++j, offset += 2)
        {
            Point p = { width * offset[-1] + x, height * offset[0] + y };
            sum += curve(p, time);
        }
        __m128 value = _mm_set_ss(sum / 5.0f);
        value = _mm_max_ss(value, _mm_setzero_ps());
        value = _mm_min_ss(value, _mm_set_ss(1.0f));
        out[i] = byte(int(_mm_cvtss_f32(value) * 255.0f + 0.5f));
    }
}
} // namespace src_u7

// --- Merged from ec3_chroma_transition_large.cpp ---
namespace src_u8 {
// Source Engine engine: Chroma_PlayTransition implementation.

namespace
{
using ScriptNumeric::Value;

struct State
{
    byte pad[0x54];
    int base;
    Value* args;
    byte gap[0x18];
    unsigned top;
    byte reserved[12];
    Value* stack;
};
struct Track
{
    int count;
    float length;
    byte data[16];
};
extern "C" Track g_Loops_16709DDE0[];
extern "C" Track g_Transitions_16709DF20[];
extern "C" Track g_Waves_1670A23F0[];
extern "C" bool ReadColors_1402B66A0(State*, void*);
extern "C" void QueueChromaEvent_1402B65B0(void*, void*, const void* __restrict, float, float);
extern "C" void QueueChromaEvent_1402B64C0(void*, void*, const void* __restrict, float, float);
extern "C" void ScriptError_1408DDB70(const char*, ...);

static FORCEINLINE int Integer(const Value& v)
{
    return v.type == 0x5000002 ? v.integer : int(v.number);
}
static FORCEINLINE float Number(const Value& v)
{
    return v.type == 0x5000004 ? v.number : float(v.integer);
}
static FORCEINLINE void PushColors(State* vm)
{
    Value& src = vm->args[3];
    Value& dst = vm->stack[vm->top++];
    if (src.type & 0x08000000)
        ++src.object->refs;
    ScriptNumeric::ReplaceSlot(dst, src);
}
}

// @decomp va=0x1402b6c50 symbol=Chroma_PlayTransition status=cleaned name=Chroma_PlayTransition subsys=engine_core
extern "C" DECOMP_NOINLINE int Chroma_PlayTransition(State* vm)
{
    int loop = Integer(vm->args[1]);
    if (loop < 0 || loop > 13)
    {
        ScriptError_1408DDB70("Invalid chroma anim index %i. Must be one of CHROMALOOP_* constants", loop);
        return -1;
    }
    int transition = Integer(vm->args[2]);
    if (transition < 0 || transition > 10)
    {
        ScriptError_1408DDB70("Invalid chroma transition anim index %i. Must be one of CHROMATRANS_* constants", transition);
        return -1;
    }
    float duration = Number(vm->args[4]);
    float speed = duration == 0 ? 1.0f : g_Transitions_16709DF20[transition].length / duration;
    float scale = int(vm->top - vm->base) >= 6 ? Number(vm->args[5]) : 1.0f;
    PushColors(vm);
    unsigned colors[256];
    if (!ReadColors_1402B66A0(vm, colors))
        return -1;
    QueueChromaEvent_1402B64C0(&g_Loops_16709DDE0[loop], duration == 0 ? nullptr : &g_Transitions_16709DF20[transition], colors, scale, speed);
    return 0;
}
} // namespace src_u8

// --- Merged from ec3_chroma_wave_abi_large.cpp ---
namespace src_u9 {
// Source Engine engine: Chroma_PlayWave implementation.

namespace
{
using ScriptNumeric::Value;

struct State
{
    byte pad[0x54];
    int base;
    Value* args;
    byte gap[0x18];
    unsigned top;
    byte reserved[12];
    Value* stack;
};
struct Track
{
    int count;
    float length;
    byte data[16];
};
extern "C" Track g_Loops_16709DDE0[];
extern "C" Track g_Transitions_16709DF20[];
extern "C" Track g_Waves_1670A23F0[];
extern "C" bool ReadColors_1402B66A0(State*, void*);
extern "C" void QueueChromaEvent_1402B65B0(void*, void*, const void* __restrict, float, float);
extern "C" void QueueChromaEvent_1402B64C0(void*, void*, const void* __restrict, float, float);
extern "C" void ScriptError_1408DDB70(const char*, ...);

static FORCEINLINE int Integer(const Value& v)
{
    return v.type == 0x5000002 ? v.integer : int(v.number);
}
static FORCEINLINE float Number(const Value& v)
{
    return v.type == 0x5000004 ? v.number : float(v.integer);
}
static FORCEINLINE void PushColors(State* vm)
{
    Value& src = vm->args[3];
    Value& dst = vm->stack[vm->top++];
    if (src.type & 0x08000000)
        ++src.object->refs;
    ScriptNumeric::ReplaceSlot(dst, src);
}
}

// @decomp va=0x1402b6e70 symbol=Chroma_PlayWave status=cleaned name=Chroma_PlayWave subsys=engine_core
extern "C" DECOMP_NOINLINE int Chroma_PlayWave(State* vm)
{
    const auto* args = vm->args;
    int loop;
    _addcarry_u32(0, Integer(args[1]), 0, reinterpret_cast<unsigned*>(&loop));
    if (loop < 0 || loop > 13)
    {
        ScriptError_1408DDB70("Invalid chroma anim index %i. Must be one of CHROMALOOP_* constants", loop);
        return -1;
    }
    int wave;
    _addcarry_u32(0, Integer(args[2]), 0, reinterpret_cast<unsigned*>(&wave));
    if (wave < 0 || wave > 8)
    {
        ScriptError_1408DDB70("Invalid chroma alpha anim index %i. Must be one of CHROMAWAVE_* constants", wave);
        return -1;
    }
    float duration = Number(args[4]);
    float speed = duration == 0 ? 1.0f : g_Waves_1670A23F0[wave].length / duration;
    float scale = int(vm->top - vm->base) >= 6 ? Number(args[5]) : 1.0f;
    PushColors(vm);
    unsigned colors[256];
    if (!ReadColors_1402B66A0(vm, colors))
        return -1;
    QueueChromaEvent_1402B65B0(&g_Loops_16709DDE0[loop], &g_Waves_1670A23F0[wave], colors, scale, speed);
    return 0;
}
} // namespace src_u9
