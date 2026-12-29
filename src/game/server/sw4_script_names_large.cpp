// Server get ent array by script name.
// @decomp-ltcg
#include "vscript/script_instance.h"

namespace ScriptNames
{
using namespace ScriptBinding;
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern byte lock_14271F1C8[];
extern u8* entities_14271F1F0[];
extern s64 count_14279F1F0;
static DECOMP_NOINLINE u8* FindByScriptName_140B87050(void*, const char* name, int* index)
{
    EnterCriticalSection(lock_14271F1C8);
    u8* result = nullptr;
    for (int i = *index + 1; i < count_14279F1F0; ++i)
    {
        u8* entity = entities_14271F1F0[i];
        if (!strncmp(name, reinterpret_cast<const char*>(entity + 0x248), 260))
        {
            *index = i;
            result = entity;
            break;
        }
    }
    LeaveCriticalSection(lock_14271F1C8);
    return result;
}
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_140B5EB70(u8*);
extern "C" void Append_1410621F0(VM*, int);

extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int ScriptError_1410833A0(VM*, const char*, ...);

static FORCEINLINE const char* Name(VM* vm, int index)
{
    auto& arg = vm->args[index];
    if (arg.type != 0x08000010)
    {
        Value name{};
        name.tag = 0x1000001;
        TypeName_14109AED0(vm, &arg, &name);
        ScriptError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", name.stringObject + 0x40);
        if ((name.type & 0x08000000) && !--name.object->refs)
            name.object->Release();
        return nullptr;
    }
    return arg.stringObject + 0x40;
}
static FORCEINLINE void Append(VM* vm, u8* entity)
{
    Value* instance = GetInstance_140B5EB70(entity);
    if (!instance)
        return;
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
}
using namespace ScriptNames;

// @decomp va=0x140e46620 symbol=GetEntArrayByScriptName_140E46620 status=cleaned name=GetEntArrayByScriptName subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetEntArrayByScriptName_140E46620(VM* vm)
{
    auto name = Name(vm, 1);
    if (!name || !*name)
    {
        Error_1408DDB70("GetEntArrayByScriptName: Empty or null string given.\n");
        return 0;
    }
    NewArray_141062040(vm, 0);
    int index = -1;
    while (auto entity = FindByScriptName_140B87050(entities_14271F1F0, name, &index))
    {
        if (!(u8(*reinterpret_cast<u32*>(entity + 0xd8) >> 6) & 1))
            Append(vm, entity);
    }
    return 1;
}
