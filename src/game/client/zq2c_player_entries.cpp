#include "vscript/script_numeric.h"
using namespace ScriptNumeric;

namespace
{
struct Entry { byte a, b; };
struct Player
{
    byte reserved[0x22e4];
    Entry entries[32];
};
extern "C" int g_Record_14239D668;
extern "C" int g_Index_142394BC8;
extern "C" int g_First_142394B88;
extern "C" int g_Second_142394BA8;
extern "C" void NewArray_141062040(VM*, int);
extern "C" void Append_1410621F0(VM*, int);
extern "C" void PushStruct_141063280(VM*, int);
extern "C" void SetFrameMember_1410633B0(VM*, int);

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

// @decomp va=0x14085f780 symbol=PushPlayerEntries_14085F780 status=cleaned name=PushPlayerEntries subsys=client_entities
extern "C" DECOMP_NOINLINE int PushPlayerEntries_14085F780(Player* object, VM* script)
{
    Player*& self = object;
    VM*& vm = script;
    NewArray_141062040(vm, 0);
    Entry* cursor = self->entries;
    for (s64 i = 0; i < 32; ++i, ++cursor)
    {
        Entry entry = *cursor;
        if (!entry.b)
            continue;
        PushStruct_141063280(vm, g_Record_14239D668);
        PushInt(vm, int(i));
        SetFrameMember_1410633B0(vm, g_Index_142394BC8);
        PushInt(vm, entry.a);
        SetFrameMember_1410633B0(vm, g_First_142394B88);
        PushInt(vm, entry.b);
        SetFrameMember_1410633B0(vm, g_Second_142394BA8);
        Append_1410621F0(vm, -2);
    }
    return 1;
}

