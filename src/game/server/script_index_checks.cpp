// @decomp-flags /fp:precise
// Server script bindings for indexed strings, highlight context flags, and tether validation.
#include "tier0/platform.h"
#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include <intrin.h>

namespace ScriptIndexedFields
{
struct Value
{
    u32 type, extra;
    union { int integer; float number; void* object; };
};

struct SharedState
{
    u8 pad[0x4428];
    void* errorHandler;
    u8 reserved[8];
    int hasError;
};

struct VM
{
    u8 pad[0x58];
    Value* args;
    SharedState* shared;
};

extern "C" bool SQ_GetNetEntity_1410586E0(VM*, u8**);
extern "C" void SQ_ReportNetError_141055B50(void*, VM*);

static FORCEINLINE int Finish(VM* vm, int result)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return result;
    SQ_ReportNetError_141055B50(shared->errorHandler, vm);
    return -1;
}
extern "C" void ScriptWarning_1408DDB70(const char*, ...);
extern "C" void PushBool_141061CD0(VM*, int);
extern "C" void SQ_PushAsset(VM*, const char*, int);
extern "C" void PushString_141061A50(VM*, const char*, int);

struct Tether
{
    u8 pad[0x14];
    float amount;
    u8 reserved[8];
    int id;
    int extra;
};
}
using namespace ScriptIndexedFields;

// @decomp va=0x140c8a8c0 symbol=SQ_IndexedAsset_140C8A8C0 status=cleaned name=SQ_IndexedAsset subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_IndexedAsset_140C8A8C0(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    Value* args = vm->args;
    int index = args[1].type == 0x5000002 ? args[1].integer : static_cast<int>(args[1].number);
    const char* text = nullptr;
    if (IndexOps::ThroughCarry(unsigned(index)) <= 1)
        text = reinterpret_cast<const char*>(index != 1
            ? PointerOps::ThroughSimd(receiver) + 0xcc0
            : PointerOps::ThroughSimd(receiver) + 0xd40);
    if (!text)
    {
        ScriptWarning_1408DDB70(PointerOps::ThroughCarry("Given index %d not in range [0,%d).\n"),
            index, IndexOps::ThroughCarry(2));
        text = "";
    }
    SQ_PushAsset(vm, text, -1);
    return Finish(vm, 1);
}

// @decomp va=0x140c8a990 symbol=SQ_IndexedString_140C8A990 status=cleaned name=SQ_IndexedString subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_IndexedString_140C8A990(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    Value* args = vm->args;
    int index = args[1].type == 0x5000002 ? args[1].integer : static_cast<int>(args[1].number);
    const char* text = nullptr;
    if (unsigned(index) <= 1)
        text = reinterpret_cast<const char*>(index != 1 ? receiver + 0xc40 : receiver + 0xc80);
    if (!text)
    {
        ScriptWarning_1408DDB70("Given index %d not in range [0,%d).\n", index, 2);
        text = "";
    }
    PushString_141061A50(vm, text, -1);
    return Finish(vm, 1);
}

// @decomp va=0x140d15d80 symbol=SQ_HighlightContextFlag_140D15D80 status=cleaned name=SQ_HighlightContextFlag_140D15D80 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_HighlightContextFlag_140D15D80(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    Value* args = vm->args;
    int index = args[1].type == 0x5000002 ? args[1].integer : static_cast<int>(args[1].number);
    u8 value;
    if (unsigned(index) <= 7)
    {
        u32 flags = reinterpret_cast<volatile u32*>(receiver + 0x1e0)[index];
        value = (u8(flags >> 24) >> 7) & 1;
    }
    else
    {
        ScriptWarning_1408DDB70("Highlight: context ID should be >= 0 and < %d. Actual value is %d.\n", 8, index);
        value = 0;
    }
    PushBool_141061CD0(vm, value);
    return Finish(vm, 1);
}

// @decomp va=0x140d15e20 symbol=SQ_HighlightContextFlag_140D15E20 status=cleaned name=SQ_HighlightContextFlag_140D15E20 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_HighlightContextFlag_140D15E20(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    Value* args = vm->args;
    int index = args[1].type == 0x5000002 ? args[1].integer : static_cast<int>(args[1].number);
    u8 value;
    if (unsigned(index) <= 7)
    {
        u32 flags = reinterpret_cast<volatile u32*>(receiver + 0x1e0)[index];
        value = (u8(flags >> 24) >> 6) & 1;
    }
    else
    {
        ScriptWarning_1408DDB70("Highlight: context ID should be >= 0 and < %d. Actual value is %d.\n", 8, index);
        value = 0;
    }
    PushBool_141061CD0(vm, value);
    return Finish(vm, 1);
}

// @decomp va=0x140d1e150 symbol=SQ_IsTetherValid_140D1E150 status=cleaned name=SQ_IsTetherValid subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_IsTetherValid_140D1E150(VM* vm)
{
    u8* receiver;
    if (!SQ_GetNetEntity_1410586E0(vm, &receiver))
        return -1;
    Value* args = vm->args;
    int index = args[1].type == 0x5000002 ? args[1].integer : static_cast<int>(args[1].number);
    int slot = index & 15;
    bool valid = false;
    if (slot < 2)
    {
        Tether& tether = reinterpret_cast<Tether*>(receiver + 0x1720)[slot];
        valid = tether.id == index && tether.amount > 0.0f;
    }
    else
        ScriptWarning_1408DDB70("Tether ID %d can never be valid", index);
    PushBool_141061CD0(vm, valid);
    return Finish(vm, 1);
}
