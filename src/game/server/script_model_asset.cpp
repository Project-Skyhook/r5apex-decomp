#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

extern "C" void PushAsset_141061B50(VM*, const char*, int);

static FORCEINLINE int Finish(VM* vm, int result)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return result;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

// @decomp va=0x140d1cbd0 size=141 symbol=SQ_GetModelAsset_140D1CBD0 status=cleaned name=CBaseEntity::ScriptGetModelName subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetModelAsset_140D1CBD0(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;

    u64 vmAddress;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(vm), &vmAddress);
    int length = _mm_cvtsi128_si32(_mm_cvtsi32_si128(-1));

    const char* text = *reinterpret_cast<const char**>(static_cast<u8*>(entity) + 0x68);

    const char* name = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(text))));
    PushAsset_141061B50(reinterpret_cast<VM*>(vmAddress), name ? name : "", length);
    return Finish(vm, 1);
}
