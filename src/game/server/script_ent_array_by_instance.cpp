#include "tier0/pointer_bits.h"
// @decomp-ltcg
#include "vscript/script_instance.h"

namespace ScriptNames
{
using namespace ScriptBinding;
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern byte lock_14271F1C8[];
struct Entity
{
    u8 reserved[0xd8];
    u32 flags;
    u8 reserved2[0x248 - 0xdc];
    char scriptName[64];
    char instanceName[64];
};
static_assert(offsetof(Entity, instanceName) == 0x288, "Entity instance name");
extern Entity* entities_14271F1F0[];
extern s64 count_14279F1F0;

static DECOMP_NOINLINE Entity* FindByScriptName_140B87050(void*, const char* name, int* index)
{
    EnterCriticalSection(lock_14271F1C8);
    Entity* result = nullptr;
    for (int i = *index + 1; i < count_14279F1F0; ++i)
    {
        Entity* entity = entities_14271F1F0[i];
        if (!strncmp(name, entity->scriptName, 260))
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
extern "C" Value* GetInstance_140B5EB70(Entity*);
extern "C" void Append_1410621F0(VM*, int);

extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int ScriptError_1410833A0(VM*, const char*, ...);

template<int index>
static FORCEINLINE const char* Name(VM* vm)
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
extern "C" void Push_141065150(VM*, Value);
}
using namespace ScriptNames;

// @decomp va=0x140e467c0 symbol=GetEntArrayByScriptNameInInstance_140E467C0 status=cleaned name=GetEntArrayByScriptNameInInstance subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetEntArrayByScriptNameInInstance_140E467C0(VM* vm)
{
    auto name = Name<1>(vm);
    if (!name || !*name)
    {
        Error_1408DDB70("GetEntArrayByScriptNameInInstance: Empty or null script name given.\n");
        return 0;
    }
    vm = PointerOps::ThroughCarry(vm);
    auto instance = Name<2>(vm);
    if (!instance || !*instance)
    {
        Error_1408DDB70("GetEntArrayByScriptNameInInstance: Empty or null instance name given.\n");
        return 0;
    }
    NewArray_141062040(vm, 0);
    int index = -1;
    while (auto entity = FindByScriptName_140B87050(entities_14271F1F0, name, &index))
    {
        auto value = entity ? GetInstance_140B5EB70(entity) : nullptr;
        if (value && !(u8(entity->flags >> 6) & 1)
            && !strcmp(entity->instanceName, instance))
        {
            Push_141065150(vm, *value);
            Append_1410621F0(vm, -2);
        }
    }
    return 1;
}
