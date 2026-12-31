#include "tier0/platform.h"
#include <intrin.h>

extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" bool CanModify_14089CB30(const char*, void*);
extern "C" bool RemoveEffect_14089D220(void*, s32);
extern "C" const char g_StatusEffectStop_1414606F8[];
extern "C" const char g_NullEffectEntity_14145FE98[];

// @decomp va=0x14089d1b0 symbol=StatusEffect_Stop_14089D1B0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE bool StatusEffect_Stop_14089D1B0(void* entity, s32 handle)
{
    if (!entity)
    {
        ReportError_1408DDB70(g_NullEffectEntity_14145FE98, g_StatusEffectStop_1414606F8);
        return false;
    }
    if (handle == -1)
    {
        _ReadBarrier();
        return false;
    }
    if (!CanModify_14089CB30(g_StatusEffectStop_1414606F8, entity))
    {
        _ReadBarrier();
        return false;
    }
    return RemoveEffect_14089D220(entity, handle);
}
