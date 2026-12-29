#include "vscript/script_numeric.h"

// ---------------------------------------------------------------------------
// Source Engine client status effect callbacks: effect enabled and disabled handlers.
// ---------------------------------------------------------------------------

namespace ClientEffectCallbacks
{
using ScriptNumeric::VM;
using ScriptNumeric::Value;

struct Callback
{
    Value value;
    u8 reserved[24];
};

struct ScriptContext
{
    void* reserved;
    VM* vm;
};

struct Reference
{
    Value value;
    u32 refs;
};

extern "C" int EffectCount_14D4D96B4;
extern "C" const char InvalidEffect_14145FEB0[];
extern "C" const char EffectEnum_14131A388[];
extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" const char AlreadyEnabled_1414608A0[];
extern "C" const char AlreadyDisabled_1414602E0[];
extern "C" Callback Enabled_1685ACBE8[];
extern "C" Callback Disabled_1685ACBF8[];
extern "C" ScriptContext* Context_14D4D9700;
extern "C" Reference* GetReference_140B34650(void*, Value*, u64*, Reference**, bool);

static FORCEINLINE void Register(int type, const Value* callback, Callback* table, const char* duplicate)
{
    if (type < 0 || type >= EffectCount_14D4D96B4)
        return ReportError_1408DDB70(InvalidEffect_14145FEB0, type, EffectEnum_14131A388);
    Value& slot = table[type].value;
    if (slot.type != 0x1000001)
        return ReportError_1408DDB70(duplicate);

    slot = *callback;
    if (slot.type & 0x08000000)
    {
        u64 index;
        Reference* previous;
        auto* refs = reinterpret_cast<u8*>(Context_14D4D9700->vm->shared) + 0x4050;
        ++GetReference_140B34650(refs, &slot, &index, &previous, true)->refs;
    }
}
}

using namespace ClientEffectCallbacks;

// @decomp va=0x14089e100 symbol=Client_OnEffectEnabled status=cleaned name=Client_OnEffectEnabled subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_OnEffectEnabled(int type, const Value* callback)
{
    Register(type, callback, Enabled_1685ACBE8, AlreadyEnabled_1414608A0);
}

// @decomp va=0x14089e1a0 symbol=Client_OnEffectDisabled status=cleaned name=Client_OnEffectDisabled subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_OnEffectDisabled(int type, const Value* callback)
{
    Register(type, callback, Disabled_1685ACBF8, AlreadyDisabled_1414602E0);
}
