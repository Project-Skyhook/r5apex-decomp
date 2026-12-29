// Squirrel binding collecting client NPCs matching a class name and subclass array.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Npc
{
    byte fields[0x518];
    const char* name;
    byte pad[0x730 - 0x520];
    bool hidden;
    byte pad2[0x1a38 - 0x731];
    int subclass;
};
struct List
{
    Npc** entries;
    s64 capacity, grow;
    int count;
};
struct Variant
{
    union { s64 raw; int integer; };
    int reserved;
    int type;
};
extern "C" List g_Npcs_14231EB30;
extern "C" void* g_Script_14D4D9700;
extern "C" byte names_1647CCF48[];
extern "C" const char* Intern_14047BD30(void*, const char*);
extern "C" int ArrayCount_1410573F0(void*, Value*);
extern "C" void ArrayElement_141056E90(void*, Value*, int, Variant*);
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_1407D9330(Npc*);
extern "C" void Append_1410621F0(VM*, int);

extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int ScriptError_1410833A0(VM*, const char*, ...);

static FORCEINLINE bool StringAt(VM* vm, int index, const char*& out, Value& type)
{
    Value* arg = vm->args + index;
    if (arg->type != 0x08000010)
    {
        type.tag = 0x01000001;
        type.object = nullptr;
        TypeName_14109AED0(vm, arg, &type);
        ScriptError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", type.stringObject + 0x40);
        if ((type.type & 0x08000000) && --type.object->refs == 0)
            type.object->Release();
        return false;
    }
    out = arg->stringObject + 0x40;
    return true;
}


}

// @decomp va=0x1408cd2c0 symbol=GetNPCArrayByClassAndSubclass_1408CD2C0 status=cleaned name=GetNPCArrayByClassAndSubclass subsys=client_entities
extern "C" DECOMP_NOINLINE int GetNPCArrayByClassAndSubclass_1408CD2C0(VM* vm)
{
    const char* name = nullptr;
    {
        Value type;
        StringAt(vm, 1, name, type);
    }
    Value subclasses = vm->args[2];
    if (subclasses.type != 0x08000040)
        Error_1408DDB70("Argument #3 of GetNPCArrayByClassAndSubclass must be an array\n");
    int count = ArrayCount_1410573F0(g_Script_14D4D9700, &subclasses);
    NewArray_141062040(vm, 0);
    int available = g_Npcs_14231EB30.count;
    auto** cursor = available > _mm_cvtsi128_si32(_mm_cvtsi32_si128(0)) ? g_Npcs_14231EB30.entries : nullptr;
    auto key = Intern_14047BD30(names_1647CCF48, name);
    for (int i = 0; i < g_Npcs_14231EB30.count; ++i, ++cursor)
    {
        if ((*cursor)->hidden || key != (*cursor)->name)
            continue;
        for (int j = 0; j < count; ++j)
        {
            Variant item;
            item.type = 0;
            item.raw = 0;
            ArrayElement_141056E90(g_Script_14D4D9700, &subclasses, j, &item);
            auto* entity = *cursor;
            if (entity->subclass != item.integer)
                continue;
            if (!_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(entity))))
                break;
            Value* instance = GetInstance_1407D9330(entity);
            if (!instance)
                break;
            auto* active = reinterpret_cast<VM*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(vm))));
            Value value = *instance;
            RefCounted* object = value.object;
            u32 refs = value.type & 0x08000000;
            if (refs)
                ++object->refs;
            const u32 index = active->top++;
            Value* slot = active->stack + index;
            if (refs)
                ++object->refs;
            ReplaceSlot(*slot, value);
            if (refs && !--object->refs)
                object->Release();
            Append_1410621F0(vm, -2);
            break;
        }
    }
    return 1;
}
