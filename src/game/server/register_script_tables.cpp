// @decomp-ltcg
#include "tier0/memalloc.h"

namespace ScriptTables
{
struct SharedState
{
    byte reserved[0x4428];
    void* errorHandler;
    byte pad[8];
    int error;
};
struct VM
{
    byte reserved[0x60];
    SharedState* shared;
};
struct ScriptVM
{
    void* methods;
    VM* vm;
    byte reserved[0x28];
    int context;
};
struct Object
{
    u32 type;
    u32 flags;
    u64 value;
};
struct Reference
{
    Object object;
    int count;
};
struct Table
{
    const char* name;
    const char* scope;
    bool enabled;
    Reference* ref;
};
static_assert(sizeof(Table) == 32, "Script table stride");

extern "C" ScriptVM* g_ScriptVM_14D4EA680;
extern "C" bool g_FilterTables_14D4EBF1A;
extern "C" Table g_TablesA_141725BC0[];
extern "C" Table g_TablesB_141729030[];
extern "C" Object g_Null_142348B20;
extern "C" void Unlink_140B34440(void*, Object*);
extern "C" void Free_14117FCF0(void*, size_t);
extern "C" int Lookup_141063F90(VM*, const char*, Object*, const char*);
extern "C" Object* Create_14105AAD0(Object*, VM*, const char*, int);
extern "C" void RaiseError_141055B50(void*, VM*);

static FORCEINLINE void Release(VM* vm, Object* obj)
{
    if (obj->type & 0x8000000)
        Unlink_140B34440(reinterpret_cast<byte*>(vm->shared) + 0x4050, obj);
}

static DECOMP_NOINLINE void ClearTables_140C6FE00(VM*, Table* tables, int count)
{
    ScriptVM* script = g_ScriptVM_14D4EA680;
    if (!script)
        return;
    for (int i = 0; i < count; ++i)
    {
        Reference* ref = tables[i].ref;
        if (ref)
        {
            Release(script->vm, &ref->object);
            Free_14117FCF0(ref, 16);
        }
        tables[i].ref = nullptr;
    }
}

static DECOMP_NOINLINE void BindTables_140C6FC90(VM*, Table* tables, int count)
{
    ScriptVM* script = g_ScriptVM_14D4EA680;
    bool filter = g_FilterTables_14D4EBF1A && script->context != 2;
    for (int i = 0; i < count; ++i)
    {
        Table& table = tables[i];
        Reference* ref = nullptr;
        if (!filter || table.enabled)
        {
            VM* vm = script->vm;
            Object obj;
            if (Lookup_141063F90(vm, table.name, &obj, table.scope) < 0)
            {
                Object temp;
                obj = *Create_14105AAD0(&temp, vm, table.name, 0);
                if (obj.type != 0x8000100)
                {
                    Release(vm, &obj);
                    obj = g_Null_142348B20;
                }
            }
            if (obj.type != 0x1000001)
            {
                ref = static_cast<Reference*>(MemAlloc_Get()->AllocImpl(sizeof(Reference)));
                ref->count = 0;
                ref->object = obj;
            }
        }
        table.ref = ref;
    }
}

// @decomp va=0x140c84750 symbol=Sq_RegisterScriptTables_140C84750 status=cleaned name=Sq_RegisterScriptTables subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Sq_RegisterScriptTables_140C84750(VM* vm)
{
    ClearTables_140C6FE00(vm, g_TablesA_141725BC0, 0x36);
    BindTables_140C6FC90(vm, g_TablesA_141725BC0, 0x36);
    ClearTables_140C6FE00(vm, g_TablesB_141729030, 0x52);
    BindTables_140C6FC90(vm, g_TablesB_141729030, 0x52);
    SharedState* state = vm->shared;
    if (!state->error)
        return 0;
    RaiseError_141055B50(state->errorHandler, vm);
    return -1;
}
}
