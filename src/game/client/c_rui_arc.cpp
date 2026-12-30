// @decomp-flags /fp:precise
#include "tier0/platform.h"

#include <intrin.h>

extern "C" void Warning_1408DDB70(const char*, ...);

// @decomp va=0x140720cb0 symbol=ValidateRuiArc_140720CB0 status=cleaned name=ValidateRuiArc subsys=client_entities
extern "C" DECOMP_NOINLINE bool ValidateRuiArc_140720CB0(float horizontal, float vertical, float subdivision)
{
    if (2.0f >= subdivision)
    {
        Warning_1408DDB70("arcSubdivDeg must be at least %g; it was set to %g instead.\n", 2.0, subdivision);
        return false;
    }
    float least = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(horizontal), _mm_set_ss(vertical)));
    if (0.0f > least)
    {
        Warning_1408DDB70("arcHorzDeg and arcVertDeg must be at least 0; they were set to %g and %g.\n", horizontal, vertical);
        return false;
    }
    if (horizontal > 360.0f)
    {
        Warning_1408DDB70("arcHorzDeg can be no more than 360; it was set to %g instead.\n", horizontal);
        return false;
    }
    if (vertical > 180.0f)
    {
        Warning_1408DDB70("arcVertDeg can be no more than 180; it was set to %g instead.\n", vertical);
        return false;
    }
    return true;
}
