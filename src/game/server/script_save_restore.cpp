#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;

struct Script
{
    void* methods;
    VM* vm;
};

struct Instance
{
    byte pad[0x50];
    u64 userPointer;
    u64 releaseHook;
};

struct ScriptEntry
{
    Value value;
    int refs;
    bool marked;
    ScriptEntry* next;
};

struct ScriptTable
{
    byte pad[0x4050];
    u32 count;
    byte gap[0x4068 - 0x4054];
    ScriptEntry** buckets;
    byte gap2[0x42a0 - 0x4070];
    VM* vm;
};

struct RestoreHandler
{
    void* methods;
    int enabled;
};

extern "C"
{
    extern Script* g_pSquirrelVM_14D4EA680;
    extern ScriptTable* g_pScriptGC_1660AB2E8;
    extern u64 g_ScriptGCState_1660AB2F0;
    extern Value* g_pPostSaveFn_141729768;

    void SQVM_FreeCompileBuffer(VM* vm);
    void ReleaseObject_140B34440(void* pool, Value* object);
    void GC_Post_140B334A0(SharedState* shared);
    int ScriptCall_141055BF0(Script*, Value*, void* args, int count, void* output, Value* receiver);
}
}

// @decomp va=0x140e52510 size=332 symbol=VScript_PreEntitySaveRestore_140E52510 status=cleaned name=CVScriptPreEntitySaveRestoreBlockHandler::vfunc_8 subsys=server_and_world
extern "C" DECOMP_NOINLINE void VScript_PreEntitySaveRestore_140E52510(RestoreHandler* self)
{
    if (!self->enabled)
        return;

    SQVM_FreeCompileBuffer(g_pSquirrelVM_14D4EA680->vm);
    g_ScriptGCState_1660AB2F0 = 0;
    for (u32 i = 0; i < g_pScriptGC_1660AB2E8->count; ++i)
    {
        ScriptEntry* entry = g_pScriptGC_1660AB2E8->buckets[i];
        while (entry)
        {
            ScriptEntry* next = entry->next;
            if (entry->marked)
            {
                u32 type = entry->value.type;
                entry->marked = false;
                if (type == 0x0a400000)
                {
                    auto instance = reinterpret_cast<Instance*>(entry->value.object);
                    constexpr u64 invalid = 0xffffffff00000000ull;
                    if ((instance->userPointer & invalid) == invalid)
                    {
                        instance->userPointer = 0;
                        reinterpret_cast<Instance*>(entry->value.object)->releaseHook = 0;
                        type = entry->value.type;
                    }
                }
                if (type & 0x08000000)
                {
                    VM* vm = g_pScriptGC_1660AB2E8->vm;
                    ReleaseObject_140B34440(reinterpret_cast<byte*>(vm->shared) + 0x4050, &entry->value);
                }
            }
            entry = next;
        }
    }
    GC_Post_140B334A0(g_pSquirrelVM_14D4EA680->vm->shared);
    if (g_pPostSaveFn_141729768)
        ScriptCall_141055BF0(g_pSquirrelVM_14D4EA680, g_pPostSaveFn_141729768, nullptr, 0, nullptr, nullptr);
}
