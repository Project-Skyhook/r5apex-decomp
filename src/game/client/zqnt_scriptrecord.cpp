#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;

struct Record
{
    u8 field0, pad1, field2, field3, field4;
    int field8;
    int entries[4];
    byte reserved[0x264];
    int field280;
    int pad284;
    u8 field288;
};

extern "C"
{
    extern int g_Class_142394E68, g_Field0_142394DD8, g_Field2_142394DB8;
    extern int g_Field3_142394E88, g_Field4_142394EA8, g_Field8_142394EC8;
    extern int g_Entries_142394E38, g_Field280_142394DF8, g_Field288_142394E18;

    void CreateScriptObject_141063280(VM*, int);
    void SetField_1410633B0(VM*, int);
    void SQ_NewArray_141062040(VM*, int);
    void SQ_ArrayAppend_1410621F0(VM*, int);
}

static FORCEINLINE void PushInt(VM* vm, int integer)
{
    Value value;
    value.object = nullptr;
    value.integer = integer;
    value.tag = 0x5000002;
    PushValue(vm, value);
}
}

// @decomp va=0x1408cad90 symbol=WriteScriptRecord_1408CAD90 status=cleaned name=WriteScriptRecord subsys=client_entities
extern "C" DECOMP_NOINLINE void WriteScriptRecord_1408CAD90(VM* vm, const Record* record)
{
    CreateScriptObject_141063280(vm, g_Class_142394E68);
    PushInt(vm, static_cast<volatile const Record*>(record)->field0);
    SetField_1410633B0(vm, g_Field0_142394DD8);
    PushInt(vm, record->field2);
    SetField_1410633B0(vm, g_Field2_142394DB8);
    PushInt(vm, record->field3);
    SetField_1410633B0(vm, g_Field3_142394E88);
    PushInt(vm, record->field4);
    SetField_1410633B0(vm, g_Field4_142394EA8);
    PushInt(vm, record->field8);
    SetField_1410633B0(vm, g_Field8_142394EC8);

    SQ_NewArray_141062040(vm, 0);
    Value element;
    element.tag = 0x5000002;
    const int* entry = record->entries;
    for (size_t remaining = 4; remaining != 0; --remaining)
    {
        element.object = nullptr;
        element.integer = *entry;
        PushValue(vm, element);
        SQ_ArrayAppend_1410621F0(vm, -2);
        entry = reinterpret_cast<const int*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(entry + 1))));
    }
    SetField_1410633B0(vm, g_Entries_142394E38);

    PushInt(vm, record->field280);
    SetField_1410633B0(vm, g_Field280_142394DF8);
    const auto top = vm->top;
    Value flag;
    flag.object = nullptr;
    flag.tag = 0x1000008;
    flag.integer = record->field288 != 0;
    vm->top = top + 1;
    ReplaceSlot(vm->stack[top], flag);
    SetField_1410633B0(vm, g_Field288_142394E18);
}
