#include "tier0/platform.h"

namespace
{
struct ArcEvalTarget
{
    byte reserved[0x1a24];
    float m_flMin;
    float m_flMax;
};
extern "C" ArcEvalTarget* Ent_GetTarget_1407D0870(void*);
extern "C" float GetValue_140865D90(void*);
extern "C" float Ent_EvalRange_140857880(float, float, float, float, float, float*);
}

// @decomp va=0x140857900 symbol=EvaluateFloat_140857900 status=cleaned name=EvaluateFloat subsys=client_entities
extern "C" DECOMP_NOINLINE float EvaluateFloat_140857900(void* self, float fallback, float param, float* out)
{
    ArcEvalTarget* target = Ent_GetTarget_1407D0870(self);
    if (!target)
        return fallback;
    float value = GetValue_140865D90(self);
    return Ent_EvalRange_140857880(value, target->m_flMin, target->m_flMax, fallback, param, out);
}
