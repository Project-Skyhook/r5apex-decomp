// @decomp-flags /fp:precise
// Weapon script binding: returns whether the weapon cooldown has elapsed.
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace Sc3WeaponReady
{
struct SharedState
{
    u8 reserved[0x4428];
    void* errorHandler;
    u8 gap[8];
    int hasError;
};

struct VM
{
    u8 reserved[0x60];
    SharedState* shared;
};

struct Globals
{
    u8 pad[0x28];
    float curtime;
};

extern "C" Globals* g_pGlobals_14D4EC368;
extern "C" bool GetEntity_1410586E0(VM* vm, u8** out);
extern "C" void PushBool_141061CD0(VM* vm, u32 val);
extern "C" bool PopPendingError_141055B50(void* handler, VM* vm);
}
using namespace Sc3WeaponReady;

// @decomp va=0x141025550 symbol=SQ_IsWeaponReady_141025550 status=cleaned name=sub_141025550 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_IsWeaponReady_141025550(VM* vm)
{
    u8* ent;
    if (!GetEntity_1410586E0(vm, &ent))
        return -1;
    float a = *reinterpret_cast<float*>(ent + 0x11f8);
    float b = *reinterpret_cast<float*>(ent + 0x11fc);
    float readyTime = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
    PushBool_141061CD0(vm, g_pGlobals_14D4EC368->curtime >= readyTime ? 1u : 0u);
    SharedState* ss = vm->shared;
    if (!ss->hasError)
        return 1;
    PopPendingError_141055B50(ss->errorHandler, vm);
    return -1;
}
