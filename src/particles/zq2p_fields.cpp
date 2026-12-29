#include "vscript/script_numeric.h"
using namespace ScriptNumeric;

namespace
{
struct Entry { byte a, b; };
struct Player
{
    byte reserved[0x5fac];
    Entry entries[32];
};
extern "C" int g_Record_14239D668;
extern "C" int g_Index_142394BC8;
extern "C" int g_First_142394B88;
extern "C" int g_Second_142394BA8;
extern "C" void SQ_NewArray(VM*, int);
extern "C" void Append_1410621F0(VM*, int);
extern "C" void Miles_PushStruct_141063280(VM*, int);
extern "C" void Miles_SetFrameMember_1410633B0(VM*, int);

static FORCEINLINE void PushInt(VM* vm, int n)
{
    Value result{};
    result.object = nullptr;
    result.tag = 0x05000002;
    static_cast<volatile Value&>(result).integer = n;
    const u32 index = vm->top++;
    Value& slot = vm->stack[index];
    ReplaceSlot(slot, result);
}

static FORCEINLINE void PushInt(VM* vm, byte n)
{
    Value result;
    result.tag = 0x05000002;
    result.object = nullptr;
    static_cast<volatile Value&>(result).integer = n;
    const u32 index = vm->top++;
    Value& slot = vm->stack[index];
    ReplaceSlot(slot, result);
}
}

// @decomp va=0x140be87f0 symbol=PushPlayerEntries_140BE87F0 status=cleaned name=PushPlayerEntries subsys=particles
extern "C" DECOMP_NOINLINE int PushPlayerEntries_140BE87F0(Player* self, VM* vm)
{
    SQ_NewArray(vm, 0);
    for (s64 i = 0; i < 32; ++i)
    {
        Entry entry = self->entries[int(i)];
        if (!entry.b)
            continue;
        Miles_PushStruct_141063280(vm, g_Record_14239D668);
        PushInt(vm, int(i));
        Miles_SetFrameMember_1410633B0(vm, g_Index_142394BC8);
        PushInt(vm, entry.a);
        Miles_SetFrameMember_1410633B0(vm, g_First_142394B88);
        PushInt(vm, entry.b);
        Miles_SetFrameMember_1410633B0(vm, g_Second_142394BA8);
        Append_1410621F0(vm, -2);
    }
    return 1;
}
