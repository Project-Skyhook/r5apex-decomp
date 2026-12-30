#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

namespace
{
struct ColorCorrection
{
    struct Slot
    {
        byte reserved[8];
        float weight;
        bool exclusive;
        bool inUse;
        byte padding[2];
    };
    byte reserved[8];
    Slot slots[32];
};
extern "C" ColorCorrection g_ColorCorrection_141F11FD0;
extern "C" void Warning_1408DDB70(const char*, ...);

static FORCEINLINE ColorCorrection::Slot* Find(int index)
{
    auto* slot = &g_ColorCorrection_141F11FD0.slots[index];
    return g_ColorCorrection_141F11FD0.slots[index].inUse ? slot : nullptr;
}

static FORCEINLINE int Finish(VM* vm)
{
    auto* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}
}

// @decomp va=0x1406b2910 symbol=ScriptColorCorrection_SetWeight_1406B2910 status=cleaned name=ScriptColorCorrection_SetWeight subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptColorCorrection_SetWeight_1406B2910(VM* vm)
{
    auto* args = vm->args;
    const float value = args[2].type == 0x05000004 ? args[2].number : static_cast<float>(args[2].integer);
    const int index = args[1].type == 0x05000002 ? args[1].integer : static_cast<int>(args[1].number);
    if (static_cast<u32>(index) <= 31)
    {
        auto* slot = Find(index);
        if (!slot)
            Warning_1408DDB70("ScriptColorCorrection_SetWeight: Invalid colorcorrection index (not in use): %d\n", index);
        else
            slot->weight = value;
    }
    else
        Warning_1408DDB70("ScriptColorCorrection_SetWeight: Invalid colorcorrection index: %d\n", index);
    return Finish(vm);
}

// @decomp va=0x1406b29c0 symbol=ScriptColorCorrection_SetExclusive_1406B29C0 status=cleaned name=ScriptColorCorrection_SetExclusive subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptColorCorrection_SetExclusive_1406B29C0(VM* vm)
{
    auto* args = vm->args;
    const int value = args[2].integer;
    const int index = args[1].type == 0x05000002 ? args[1].integer : static_cast<int>(args[1].number);
    if (static_cast<u32>(index) <= 31)
    {
        auto* slot = Find(index);
        if (!slot)
            Warning_1408DDB70("ScriptColorCorrection_SetExclusive: Invalid colorcorrection index (not in use): %d\n", index);
        else
            slot->exclusive = value != 0;
    }
    else
        Warning_1408DDB70("ScriptColorCorrection_SetExclusive: Invalid colorcorrection index: %d\n", index);
    return Finish(vm);
}
