// Resolves inferred element/return types for native Squirrel array methods.
#include "tier0/platform.h"

namespace
{
struct VM;
using Native = int (*)(VM*);
struct Type
{
    byte pad[12];
    int element;
};
struct Shared
{
    byte pad[0x4008];
    Type* integer;
    byte pad4010[0x1f8];
    byte* arena;
};
extern "C" int ArrayPop_140B1FCD0(VM*);
extern "C" int SQStack_ArrayTop(VM*);
extern "C" int RemoveScriptArrayEntry_140B1FF10(VM*);
extern "C" int ArrayRandom_140B20E30(VM*);
extern "C" int SQ_ArrayAppendNeg2GV(VM*);
extern "C" int ArrayContains_140B20EF0(VM*);
extern "C" int ArrayFind_140B20FD0(VM*);
extern "C" int ArrayExtend_140B1FB50(VM*);
extern "C" int SQVM_CheckArgTypeNX1(VM*);
extern "C" int SQVM_ArrayResizeGN2(VM*);
extern "C" int ArraySlice_140B209D0(VM*);
extern "C" int ArraySort_140B208F0(VM*);
extern "C" Type* MakeClosureType_140B354A0(Shared*, void*, Type**, int, int, bool);
}

// @decomp va=0x140b21560 symbol=ArrayNativeType_140B21560 status=cleaned name=ArrayNativeType subsys=particles
extern "C" DECOMP_NOINLINE Type* ArrayNativeType_140B21560(Shared* shared, Native function, void*,
    Type* __restrict array, Type** args, int* count, void*, bool* __restrict matched)
{
    *matched = true;
    Type* element = array + array->element;
    args[0] = array;
    *count = 1;
    if (function == ArrayPop_140B1FCD0 || function == SQStack_ArrayTop ||
        function == RemoveScriptArrayEntry_140B1FF10 || function == ArrayRandom_140B20E30)
        return element;
    if (function == SQ_ArrayAppendNeg2GV || function == ArrayContains_140B20EF0 ||
        function == ArrayFind_140B20FD0)
    {
        args[1] = element;
        *count = 2;
    }
    else if (function == ArrayExtend_140B1FB50)
    {
        args[1] = array;
        *count = 2;
    }
    else if (function == SQVM_CheckArgTypeNX1 || function == SQVM_ArrayResizeGN2)
    {
        args[1] = nullptr;
        args[2] = element;
        *count = 3;
    }
    else if (function == ArraySlice_140B209D0)
        return array;
    else if (function == ArraySort_140B208F0)
    {
        Type* comparator[3];
        comparator[0] = shared->integer;
        comparator[2] = element;
        comparator[1] = element;
        args[1] = MakeClosureType_140B354A0(shared, shared->arena + 0x3d3a0, comparator, 3, 0, false);
        *count = 2;
    }
    return nullptr;
}
