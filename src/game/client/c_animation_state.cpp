// @decomp-flags /fp:precise
#include <intrin.h>
#include "game/shared/entity_handle.h"

namespace
{
struct EntSlot
{
    u8* ent;
    u32 serial;
    u8 pad[0x14];
};
extern "C" EntSlot g_entList_141f33f58[];

template<bool PreserveHandle = false>
static FORCEINLINE u8* ResolveClientHandle(u32 h)
{
    if (PreserveHandle ? !EntityHandles::IsAssigned(h) : h == 0xffffffffu)
        return nullptr;
    EntSlot* e = &g_entList_141f33f58[static_cast<u16>(h)];
    return (e->serial == (h >> 16)) ? e->ent : nullptr;
}
}

namespace
{
struct Timing
{
    u8 reserved[0x20];
    float fraction;
    u8 gap[0x1c];
    int tick;
    float interval;
};
extern "C" Timing* g_Time_14171F448;
extern "C" u8 Query_1406184C0(u8*);

static FORCEINLINE float CurrentTime()
{
    return (float(g_Time_14171F448->tick) + g_Time_14171F448->fraction) * g_Time_14171F448->interval;
}
}

// @decomp va=0x1407d4c40 symbol=GetActiveParentValue_1407D4C40 status=cleaned name=GetActiveParentValue subsys=animation
extern "C" DECOMP_NOINLINE float GetActiveParentValue_1407D4C40(u8* self)
{
    while (!(*reinterpret_cast<float*>(self + 0x19c) > CurrentTime()))
    {
        u8* parent = ResolveClientHandle(*reinterpret_cast<u32*>(self + 0x118));
        if (parent)
            self = parent;
        else
        {
            using Get = u8* (*)(u8*);
            self = (*reinterpret_cast<Get**>(self))[0x1b0 / 8](self);
            if (!self)
                return 0.0f;
        }
    }
    return float(Query_1406184C0(self));
}

namespace
{
struct Weight { void* table; u8* owner; int index; };
extern "C" void SetWeight_1407BFCF0(Weight*, float);
extern "C" void Notify_1407D7E40(u8*, int);
}

// @decomp va=0x1407e3280 symbol=ClearAnimationWeights_1407E3280 status=cleaned name=ClearAnimationWeights subsys=animation
extern "C" DECOMP_NOINLINE void ClearAnimationWeights_1407E3280(u8* self)
{
    for (unsigned i = 0; i < 2; ++i)
    {
        s64 index = int(i);
        Weight& weight = reinterpret_cast<Weight*>(self + 0x1308)[index];
        if (reinterpret_cast<float*>(weight.owner + 0x14e4)[weight.index] != 0.0f)
            SetWeight_1407BFCF0(&weight, 0.0f);
        if (self[0x1424 + index])
        {
            self[0x1424 + index] = 0;
            if (!self[0xee8])
                Notify_1407D7E40(self, 8);
        }
    }
}

extern "C" float GetRate_1407C8930(u8*, int);
extern "C" void LoadHeader_1407CA870(u8*);
extern "C" int GetFlags_140B416E0(void*, int);
extern "C" float Floor_141201848(float);

// @decomp va=0x1407ca060 symbol=EvaluateAnimationCycle_1407CA060 status=cleaned name=EvaluateAnimationCycle subsys=animation
extern "C" DECOMP_NOINLINE float EvaluateAnimationCycle_1407CA060(u8* self, float time, float cycle, float start, float scale, int sequence, bool paused)
{
    float delta = time - start;
    float rate = GetRate_1407C8930(self, sequence);
    float value = delta * scale * rate * (paused ? 0.0f : 1.0f) + cycle;
    void*& header = *reinterpret_cast<void**>(self + 0x10e0);
    using Get = void* (*)(u8*);
    if (!header && (*reinterpret_cast<Get**>(self + 0x10))[0x58 / 8](self + 0x10))
        LoadHeader_1407CA870(self);
    if (GetFlags_140B416E0(header, sequence) & 1)
        return value - Floor_141201848(value);
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(value), _mm_setzero_ps()), _mm_set_ss(1.0f)));
}
