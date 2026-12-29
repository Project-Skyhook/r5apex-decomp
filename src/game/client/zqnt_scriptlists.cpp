#include <intrin.h>
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

namespace {
struct TextPair { const char* key; const char* value; };
struct NumericGroup { uint16 items[4]; };
template<class T>
struct InputVector {
    T* data;
    byte pad08[0x10];
    int count;
    byte pad1c[4];
};
struct ScriptStructureInput {
    InputVector<TextPair> text;
    InputVector<NumericGroup> groups;
    InputVector<uint16> indices;
};

extern "C" int g_StructType_142394F58;
extern "C" int g_IndicesField_142394F28;
extern "C" int g_GroupsField_142394EE8;
extern "C" int g_TextField_142394F08;
extern "C" void SQ_NewStruct_141063280(VM*, int);
extern "C" void SQ_SetField_1410633B0(VM*, int);
extern "C" void SQ_NewArray_141062040(VM*, int);
extern "C" void SQ_AppendArray_1410621F0(VM*, int);
extern "C" RefCounted* SQ_CreateArray_140B1D460(SharedState*, int);
extern "C" void SQ_NewTable_141061FB0(VM*);
extern "C" void SQ_PushString_141061A50(VM*, const char*, int);
extern "C" void SQ_NewSlot_141064250(VM*, int);

static FORCEINLINE void PushElement(VM* vm, Value& value, uint16 input, uint64 zero) {
    std::memcpy(&value.object, &zero, sizeof(value.object));
    value.integer = input;
    const uint32 index = vm->top++;
    ReplaceSlot(vm->stack[index], value);
    SQ_AppendArray_1410621F0(vm, -2);
}
}

// @decomp va=0x1408cb280 symbol=PushStructuredScriptLists status=cleaned name=PushStructuredScriptLists subsys=client_entities
extern "C" void PushStructuredScriptLists(VM* vm, const ScriptStructureInput* input) {
    SQ_NewStruct_141063280(vm, g_StructType_142394F58);
    SQ_NewArray_141062040(vm, 0);
    Value value;
    int64 entry = 0;
    int i = 0;
    if (input->indices.count > _mm_cvtsi128_si32(_mm_cvtsi32_si128(int(entry)))) {
        static_cast<volatile Value&>(value).tag = 0x5000002;
        do {
            PushElement(vm, value, input->indices.data[i], _mm_cvtsi128_si64(_mm_cvtsi64_si128(entry)));
        } while (++i < input->indices.count);
    }
    SQ_SetField_1410633B0(vm, g_IndicesField_142394F28);

    SQ_NewArray_141062040(vm, 0);
    int64 groupIndex = entry;
    if (input->groups.count > 0) {
        Value array;
        static_cast<volatile Value&>(array).tag = 0x8000040;
        static_cast<volatile Value&>(value).tag = 0x5000002;
        do {
            const uint16* item = input->groups.data[static_cast<int>(groupIndex)].items;
            array.object = SQ_CreateArray_140B1D460(vm->shared, 0);
            RefCounted* object = array.object;
            ++object->refs;
            const uint32 index = vm->top++;
            Value& slot = vm->stack[index];
            ++object->refs;
            ReplaceSlot(slot, array);
            if (!(object->refs += -1))
                object->Release();
            for (uint64 n = 4; n > 0; --n)
                PushElement(vm, value, *item++, entry);
            SQ_AppendArray_1410621F0(vm, -2);
        } while (++groupIndex < input->groups.count);
    }
    SQ_SetField_1410633B0(vm, g_GroupsField_142394EE8);

    SQ_NewTable_141061FB0(vm);
    for (; entry < input->text.count; ++entry) {
        const int64 index = static_cast<int>(entry);
        SQ_PushString_141061A50(vm, input->text.data[index].key, -1);
        SQ_PushString_141061A50(vm, input->text.data[index].value, -1);
        SQ_NewSlot_141064250(vm, -3);
    }
    SQ_SetField_1410633B0(vm, g_TextField_142394F08);
}
