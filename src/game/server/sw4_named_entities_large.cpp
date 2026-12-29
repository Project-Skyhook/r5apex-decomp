// Server get ent array by name.
#include "vscript/script_instance.h"

namespace NamedEntities
{
using namespace ScriptBinding;
extern byte names_1657893A8[];
extern const char* Intern_14047BD30(void*, const char*);
struct Entry
{
    u8* entity;
    unsigned serial;
    u8 pad[12];
    Entry* next;
    const char* name;
    const char* className;
};

extern "C" Entry g_entities_14241F1A8[65536];
extern "C" Entry* g_first_14271F1A8;
static FORCEINLINE Entry* Next(u8* previous)
{
    if (previous)
    {
        int handle = *reinterpret_cast<int*>(previous + 8);
        return g_entities_14241F1A8[handle == -1 ? 0xffff : handle & 0xffff].next;
    }
    return g_first_14271F1A8;
}

static FORCEINLINE u8* Find(u8* current, const char* name)
{
    if (name && *name)
    {
        for (Entry* entry = Next(current); entry; entry = entry->next)
            if (entry->entity && entry->name && entry->name == name)
                return entry->entity;
    }
    return nullptr;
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
}
using namespace NamedEntities;

// @decomp va=0x140e463e0 symbol=GetEntArrayByName_140E463E0 status=cleaned name=GetEntArrayByName subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetEntArrayByName_140E463E0(VM* vm)
{
    const char* name = Name(vm, 1);
    if (!name || !*name)
    {
        Error_1408DDB70("GetEntArrayByName: Empty or null string given.\n");
        return 0;
    }
    NewArray_141062040(vm, 0);
    auto key = Intern_14047BD30(names_1657893A8, name);
    u8* entity = Find(nullptr, key);
    while (entity)
    {
        if (!(u8(*reinterpret_cast<u32*>(entity + 0xd8) >> 6) & 1))
        {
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
        entity = Find(entity, key);
    }
    return 1;
}
