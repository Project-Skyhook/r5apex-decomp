#include "tier0/platform.h"
#include <xmmintrin.h>

struct PlayerCVarManager
{
    struct Methods
    {
        void* reserved[0x180 / 8];
        const char* (*ReadPlayerVariable)(PlayerCVarManager*, s32, const char*);
    }* methods;
};

extern "C" PlayerCVarManager* g_pCVarMgr_14D4EC388;
extern "C" float String_ToFloat_14047c650(const char*);

// @decomp va=0x140be8ea0 symbol=Player_GetFOVScale_140BE8EA0 status=cleaned name=sub_140be8ea0 subsys=particles
extern "C" DECOMP_NOINLINE float Player_GetFOVScale_140BE8EA0(u8* self)
{
    const s16 index = *reinterpret_cast<const s16*>(self + 0x58);
    const s32 client = index != -1 ? index : 0;
    PlayerCVarManager* manager = g_pCVarMgr_14D4EC388;
    const char* text = manager->methods->ReadPlayerVariable(manager, client, "cl_fovScale");
    const float value = String_ToFloat_14047c650(text);
    const float low = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(value), _mm_set_ss(1.0f)));
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(low), _mm_set_ss(1.7f)));
}
