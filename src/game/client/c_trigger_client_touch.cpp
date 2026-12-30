#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct HandleList
{
    u32* entries;
    s64 capacity;
    s64 growSize;
    int count;
};

struct Entity
{
    void* methods;
    u32 handle;
};

struct Trigger
{
    struct Methods
    {
        void* reserved[116];
        void (*ScheduleThink)(Trigger*, float);
    }* methods;
    byte reserved[0xac0 - sizeof(void*)];
    HandleList touching;
};

struct ClientGlobals
{
    byte reserved[0x10];
    float time;
};

extern "C" ClientGlobals* g_ClientGlobals_14171F448;
extern "C" int FindHandle_1407095B0(HandleList*, const u32*);
extern "C" void GrowHandleList_1401E9C50(HandleList*, s64);
}

// @decomp va=0x1406d9170 symbol=StartTouchClientTrigger status=cleaned name=C_TriggerMultipleClientSide::StartTouch subsys=client_entities
extern "C" DECOMP_NOINLINE void StartTouchClientTrigger(Trigger* trigger, Entity* other)
{
    {
        u32 invalid;
        _addcarry_u32(0, 0xffffffffu, 0, &invalid);
        u32 lookup;
        _addcarry_u32(0, other ? other->handle : invalid, 0, &lookup);
        auto* touching = &trigger->touching;
        if (FindHandle_1407095B0(touching, &lookup) == -1)
        {
            const u32 handle = other ? other->handle : invalid;
            const int index = touching->count;
            const s64 grow = static_cast<s64>(index + 1) - touching->capacity;
            if (grow > 0)
                GrowHandleList_1401E9C50(touching, grow);
            ++touching->count;
            touching->entries[index] = handle;
        }
    }
    return trigger->methods->ScheduleThink(trigger, g_ClientGlobals_14171F448->time);
}

// @decomp va=0x1406d9220 symbol=EndTouchClientTrigger status=cleaned name=C_TriggerMultipleClientSide::EndTouch subsys=client_entities
extern "C" DECOMP_NOINLINE void EndTouchClientTrigger(Trigger* trigger, Entity* other)
{
    {
        u32 invalid = 0xffffffffu;
        u32 lookup;
        _addcarry_u32(0, other ? other->handle : invalid, 0, &lookup);
        auto* touching = &trigger->touching;
        if (FindHandle_1407095B0(touching, &lookup) != -1)
        {
            lookup = other ? other->handle : invalid;
            int index = FindHandle_1407095B0(touching, &lookup);
            if (index != -1)
            {
                s64 remaining = touching->count - index - 1;
                if (remaining > 0)
                    memmove(touching->entries + index, touching->entries + (index + 1), remaining * sizeof(u32));
                --touching->count;
            }
        }
    }
    return trigger->methods->ScheduleThink(trigger, g_ClientGlobals_14171F448->time);
}
