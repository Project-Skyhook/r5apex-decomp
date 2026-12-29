// Server get spawner array by class name.
#include "vscript/script_instance.h"

namespace SpawnerSearch
{
using namespace ScriptBinding;
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_140B5EB70(u8*);
extern "C" void Append_1410621F0(VM*, int);

extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int ScriptError_1410833A0(VM*, const char*, ...);

static FORCEINLINE void Name(VM* vm, int index, const char*& out, Value& name)
{
    auto& arg = vm->args[index];
    if (arg.type != 0x08000010)
    {
        name.tag = 0x1000001;
        name.object = nullptr;
        TypeName_14109AED0(vm, &arg, &name);
        ScriptError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", name.stringObject + 0x40);
        if ((name.type & 0x08000000) && !--name.object->refs)
            name.object->Release();
        return;
    }
    out = arg.stringObject + 0x40;
}
extern "C" void Push_141065150(VM*, Value);
extern u8* spawners_165D2D670[];
extern s64 count_165DAD670;
}
using namespace SpawnerSearch;

// @decomp va=0x140e5d0e0 symbol=GetSpawnerArrayByClassName_140E5D0E0 status=cleaned name=GetSpawnerArrayByClassName subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetSpawnerArrayByClassName_140E5D0E0(VM* vm)
{
    const char* name = nullptr;
    Value typeName;
    Name(vm, 1, name, typeName);
    NewArray_141062040(vm, 0);
    if (name && *name)
    {
        for (int i = 0; i < count_165DAD670; ++i)
        {
            auto entity = spawners_165D2D670[i];
            if (byte(*reinterpret_cast<unsigned*>(entity + 0xd8) >> 6) & 1)
                continue;
            if (!*reinterpret_cast<void**>(entity + 0xb38))
                continue;
            const char* type = *reinterpret_cast<const char**>(entity + 0xb20);
            if (!*type || strcmp(type, name))
                continue;
            if (auto object = GetInstance_140B5EB70(entity))
            {
                Push_141065150(vm, *object);
                Append_1410621F0(vm, -2);
            }
        }
    }
    else
        Error_1408DDB70("GetSpawnerArrayByClassName(): No class name given.\n");
    return Finish(vm, 1);
}
