// Server set target value.
// @decomp-flags /volatile:iso /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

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
