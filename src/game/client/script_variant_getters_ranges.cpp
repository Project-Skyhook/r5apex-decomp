// @decomp-flags /Os
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

extern "C" u64 ReadRange_1407224C0(VM*, u8, int, int);

static FORCEINLINE u64 ReadRange(VM* vm, u8 kind, int first, int end)
{
    u64 count = ReadRange_1407224C0(vm, kind, first, end);
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return count;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return static_cast<u32>(-1);
}

// @decomp va=0x1407a5370 symbol=SQ_ReadRange_1407A5370 status=cleaned name=sub_1407a5370 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 SQ_ReadRange_1407A5370(VM* vm)
{
    return ReadRange(vm, 8, 97, 98);
}

// @decomp va=0x1407a5410 symbol=SQ_ReadRange_1407A5410 status=cleaned name=sub_1407a5410 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 SQ_ReadRange_1407A5410(VM* vm)
{
    return ReadRange(vm, 6, 95, 97);
}

// @decomp va=0x1407a5460 symbol=SQ_ReadRange_1407A5460 status=cleaned name=sub_1407a5460 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 SQ_ReadRange_1407A5460(VM* vm)
{
    return ReadRange(vm, 5, 7, 47);
}

// @decomp va=0x1407a54b0 symbol=SQ_ReadRange_1407A54B0 status=cleaned name=sub_1407a54b0 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 SQ_ReadRange_1407A54B0(VM* vm)
{
    return ReadRange(vm, 4, 47, 65);
}

// @decomp va=0x1407a5500 symbol=SQ_ReadRange_1407A5500 status=cleaned name=sub_1407a5500 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 SQ_ReadRange_1407A5500(VM* vm)
{
    return ReadRange(vm, 3, 78, 95);
}

// @decomp va=0x1407a5550 symbol=SQ_ReadRange_1407A5550 status=cleaned name=sub_1407a5550 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 SQ_ReadRange_1407A5550(VM* vm)
{
    return ReadRange(vm, 9, 65, 70);
}

// @decomp va=0x1407a55a0 symbol=SQ_ReadRange_1407A55A0 status=cleaned name=sub_1407a55a0 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 SQ_ReadRange_1407A55A0(VM* vm)
{
    return ReadRange(vm, 12, 70, 73);
}

// @decomp va=0x1407a55f0 symbol=SQ_ReadRange_1407A55F0 status=cleaned name=sub_1407a55f0 subsys=client_entities
extern "C" DECOMP_NOINLINE u64 SQ_ReadRange_1407A55F0(VM* vm)
{
    return ReadRange(vm, 1, 73, 78);
}
