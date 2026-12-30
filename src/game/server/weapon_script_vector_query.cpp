#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

extern "C" void* WeaponVectorQuery_14101EFA0(void*, void*, float*, void*, void*);
extern "C" void SQVM_PushEntObjNullGS(VM*, void*);

// @decomp va=0x141022180 size=153 symbol=SQ_WeaponVectorQuery_141022180 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponVectorQuery_141022180(VM* vm)
{
    void* ent;
    if (SQ_GetReceiver_1410586E0(vm, &ent))
    {
        u8* s = reinterpret_cast<u8*>(vm->args);
        f32 v[3];
        f32 v0 = _mm_cvtss_f32(_mm_load_ss(reinterpret_cast<f32*>(s + 0x24)));
        f32 v1 = *reinterpret_cast<f32*>(s + 0x28);
        v[0] = v0;
        f32 v2 = *reinterpret_cast<f32*>(s + 0x2c);
        v[2] = v2;
        v[1] = v1;
        void* res = WeaponVectorQuery_14101EFA0(ent, s + 0x14, v, s + 0x34, s + 0x44);
        SQVM_PushEntObjNullGS(vm, res);
        if (vm->shared->hasError == 0)
            return 1;
        SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
    }
    return -1;
}
