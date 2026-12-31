// @decomp-flags /fp:precise
#include "tier0/pointer_bits.h"

namespace
{
struct Networkable
{
    struct Methods
    {
        void* pad[15];
        void (*Refresh)(Networkable*);
    }* methods;
    byte pad[0x20 - 8];
    int index;
    byte gap[0xe44 - 0x24];
    int value, previous;
    byte pad2[0xf14 - 0xe4c];
    int state;
    byte pad3[0xfd0 - 0xf18];
    int oldState;
};
struct Entity
{
    struct Methods
    {
        void* reservedCalls[56];
        void (*SetTime)(Entity*, float);
        void* reservedCall;
        void (*Update)(Entity*, bool);
    }* methods;
    byte pad[0x520 - 8];
    bool clientOnly;
};
struct Engine
{
    struct Methods
    {
        void* pad[0xa70 / 8];
        int (*GetTick)(Engine*);
    }* methods;
};
struct Globals
{
    byte pad[0x44];
    float interval;
};
extern "C" Engine* g_Engine_14D415040;
extern "C" Globals* g_Globals_14171F448;
extern "C" void Warning_1408DDB70(const char*, ...);

FORCEINLINE void RefreshNetworkState(Networkable* self, int type)
{
    if (self->index < 0)
        return;
    auto* entity = reinterpret_cast<Entity*>(reinterpret_cast<u64>(self) - 0x18);
    const auto* updateMethods = *reinterpret_cast<const Entity::Methods* const*>(reinterpret_cast<u64>(self) - 0x18);
    updateMethods->Update(entity, type == 1);
    if (!entity)
        Warning_1408DDB70("IsClientOnly called on a null entity.\n");
    else if (entity->clientOnly)
        return;

    auto* engine = g_Engine_14D415040;
    const auto* methods = entity->methods;
    const int tick = engine->methods->GetTick(engine);
    const auto interval = _mm_load_ss(&g_Globals_14171F448->interval);
    auto ticks = _mm_castsi128_ps(_mm_cvtsi32_si128(tick));
    ticks = _mm_cvtepi32_ps(_mm_castps_si128(ticks));
    const float time = _mm_cvtss_f32(_mm_mul_ss(ticks, interval));
    methods->SetTime(entity, time);
    self->methods->Refresh(self);
}
}

// @decomp va=0x14061a9a0 symbol=UpdateEarlyNetworkState_14061A9A0 status=cleaned name=RefreshNetworkState subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateEarlyNetworkState_14061A9A0(Networkable* self, int type)
{
    RefreshNetworkState(self, type);
}

// @decomp va=0x1405f5f00 symbol=UpdateNetworkState_1405F5F00 status=cleaned name=UpdateNetworkState subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateNetworkState_1405F5F00(Networkable* self, int type)
{
    RefreshNetworkState(self, type);

    if (type == 0)
    {
        self->previous = self->value;
        self->oldState = self->state;
    }
}
