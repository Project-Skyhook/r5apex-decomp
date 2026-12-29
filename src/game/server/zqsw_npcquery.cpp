// Filter the entity array by class, team relationship, and radius.
#include "vscript/script_instance.h"

namespace NpcQuery
{
using namespace ScriptBinding;
extern "C" byte names_1657893A8[];
extern "C" const char* Intern_14047BD30(void*, const char*);
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_140B5EB70(u8*);
extern "C" void Append_1410621F0(VM*, int);

extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int ScriptError_1410833A0(VM*, const char*, ...);

static FORCEINLINE void Name(VM* vm, int index, const char*& result)
{
    auto& arg = vm->args[index];
    if (arg.type != 0x08000010)
    {
        Value name;
        name.tag = 0x1000001;
        name.object = nullptr;
        TypeName_14109AED0(vm, &arg, &name);
        ScriptError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", name.stringObject + 0x40);
        if ((name.type & 0x08000000) && !--name.object->refs)
            name.object->Release();
        return;
    }
    result = arg.stringObject + 0x40;
}
extern "C" bool Hostile_140BB6920(int, int);
extern "C" void CalcAbsPosition_140D00790(byte*);
extern "C" byte** npcs_1427D1440;
extern "C" int count_1427D1458;

// The binding signature requires numeric arguments for team filters and radius.
static FORCEINLINE int ReadInt(const Value& arg)
{
    int result;
    if (arg.type & 0x04000000)
        result = arg.type == 0x05000004 ? int(arg.number) : arg.integer;
    return result;
}

static FORCEINLINE float ReadFloat(const Value& arg)
{
    float result;
    if (arg.type & 0x04000000)
        result = arg.type == 0x05000002 ? float(arg.integer) : arg.number;
    return result;
}
}
using namespace NpcQuery;

// @decomp va=0x140c5d3e0 symbol=NpcQuery_140C5D3E0 status=matched name=sub_140c5d3e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int NpcQuery_140C5D3E0(VM* vm)
{
    const char* name = nullptr;
    Name(vm, 1, name);
    int team = ReadInt(vm->args[2]);
    int hostile = ReadInt(vm->args[3]);
    const float* center = vm->args[4].type == 0x40000 ? &vm->args[4].tagLane + 1 : nullptr;
    float radius = ReadFloat(vm->args[5]);
    float limit = radius * radius;
    NewArray_141062040(vm, 0);
    byte** cursor = count_1427D1458 != 0 ? npcs_1427D1440 : nullptr;
    int match = strcmp(name, "any");
    auto key = Intern_14047BD30(names_1657893A8, name);
    if (!key || !*key)
        return 1;
    for (int i = 0; i < count_1427D1458; ++i, ++cursor)
    {
        byte* entity = *cursor;

        int current = *reinterpret_cast<int*>(entity + 0x594);
        if (team > -1 && team != current)
            continue;
        if (hostile > -1 && !Hostile_140BB6920(hostile, current))
            continue;
        if (match && key != *reinterpret_cast<const char**>(entity + 0x78))
            continue;
        if (radius > 0.f)
        {
            if (u8(*reinterpret_cast<u32*>(entity + 0x230) >> 11) & 1)
                CalcAbsPosition_140D00790(entity);
            const float* origin = reinterpret_cast<float*>(entity + 0x450);
            float x = origin[0] - center[0];
            float y = origin[1] - center[1];
            float z = origin[2] - center[2];
            if (x*x + y*y + z*z > limit)
                continue;
        }
        Value* instance = GetInstance_140B5EB70(entity);
        if (!instance)
            continue;
        Value value = *instance;
        RefCounted* object = value.object;
        u32 refs = value.type & 0x08000000;
        if (refs)
            ++object->refs;
        const u32 index = vm->top++;
        Value* slot = vm->stack + index;
        if (refs)
            ++object->refs;
        ReplaceSlot(*slot, value);
        if (refs && !--object->refs)
            object->Release();
        Append_1410621F0(vm, -2);
    }
    return 1;
}
