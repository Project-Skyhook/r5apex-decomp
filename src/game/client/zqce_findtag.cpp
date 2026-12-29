// Client entities: script query that locates an entity by name and tag.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Entity
{
    byte pad[8];
    int handle;
    byte reserved[0x394 - 12];
    unsigned flags;
    byte reserved2[0x518 - 0x398];
    const char* name;
    byte reserved3;
    char tag[1];
};
struct Handle
{
    struct Table { void* slots[6]; Entity* (*GetEntity)(Handle*); }* methods;
};
struct Slot
{
    Handle* handle;
    byte pad[16];
    Slot* next;
};
extern "C" Slot* g_First_142133F58;
extern "C" Slot g_Slots_141F33F58[];
extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" void SQ_TypeName_14109AED0(VM*, Value*, Value*);
extern "C" void SQ_ThrowError_1410833A0(VM*, const char*, ...);
extern "C" byte g_Names_1647CCF48[];
extern "C" const char* Lookup_14047BD30(void*, const char*);
extern "C" void NewArray_141062040(VM*, int);
extern "C" const Value* GetScriptObject_1407D9330(Entity*);
extern "C" void PushValue_141065150(VM*, Value*);
extern "C" void Append_1410621F0(VM*, int);

static FORCEINLINE bool StringAt(VM* vm, int index, const char*& out, Value& type)
{
    Value* arg = vm->args + index;
    if (arg->type != 0x08000010)
    {
        type.tag = 0x01000001;
        type.object = nullptr;
        SQ_TypeName_14109AED0(vm, arg, &type);
        SQ_ThrowError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", type.stringObject + 0x40);
        if ((type.type & 0x08000000) && --type.object->refs == 0)
            type.object->Release();
        return false;
    }
    out = arg->stringObject + 0x40;
    return true;
}


static FORCEINLINE Entity* Find(Slot* slot)
{
    while (slot)
    {
        if (auto* handle = slot->handle)
            if (auto* entity = handle->methods->GetEntity(handle))
                return entity;
        slot = slot->next;
    }
    return nullptr;
}

static FORCEINLINE Entity* Next(Entity* entity)
{
    int handle = entity->handle;
    int index = handle == -1 ? 0xffff : (handle & 0xffff);
    auto* slot = &g_Slots_141F33F58[index];
    if (!slot)
        return nullptr;
    slot = slot->next;
    while (slot)
    {
        if (auto* h = slot->handle)
            if (auto* e = h->methods->GetEntity(h))
                return e;
        slot = slot->next;
    }
    return nullptr;
}
}

// @decomp va=0x1408b3120 symbol=ScriptFindByNameAndTag_1408B3120 status=cleaned name=ScriptFindByNameAndTag subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptFindByNameAndTag_1408B3120(VM* vm)
{
    if (vm->top - *reinterpret_cast<u32*>(vm->pad + 0x54) != 3)
    {
        ReportError_1408DDB70("Function takes 2 parameter");
        return -1;
    }
    alignas(16) Value value;
    const char* name = nullptr;
    StringAt(vm, 1, name, value);
    const char* key = Lookup_14047BD30(g_Names_1647CCF48, name);
    const char* tag = nullptr;
    StringAt(vm, 2, tag, value);
    NewArray_141062040(vm, 0);
    for (auto* entity = Find(g_First_142133F58); entity; entity = Next(entity))
    {
        if (key != entity->name || strcmp(tag, entity->tag) || (u8(entity->flags >> 6) & 1))
            continue;
        if (auto* obj = GetScriptObject_1407D9330(entity))
        {
            value = *obj;
            PushValue_141065150(vm, &value);
            Append_1410621F0(vm, -2);
        }
    }
    return 1;
}
