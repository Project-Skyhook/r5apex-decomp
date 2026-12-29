// Squirrel binding collecting client entities matching a script name into a script array.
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
    byte reserved2[0x630 - 0x398];
    char scriptName[64];
    char instance[64];
};
extern "C" Entity* g_Entities_142133FA0[];
extern "C" byte g_Lock_142133F78[];
extern "C" s64 g_Count_1421B3FA0;
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" void SQ_TypeName_14109AED0(VM*, Value*, Value*);
extern "C" void SQ_ThrowError_1410833A0(VM*, const char*, ...);
extern "C" void NewArray_141062040(VM*, int);
extern "C" const Value* GetScriptObject_1407D9330(Entity*);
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

static FORCEINLINE bool Match(const char* name, const char* script)
{
    s64 count = 260;
    while (count-- > 0)
    {
        if (*name != *script)
            return false;
        if (!*name)
            return true;
        ++name;
        ++script;
    }
    return true;
}

static FORCEINLINE Entity* Next(const char* name, int& index)
{
    EnterCriticalSection(g_Lock_142133F78);
    for (int i = index + 1; i < g_Count_1421B3FA0; ++i)
    {
        Entity* e = g_Entities_142133FA0[i];
        if (Match(name, e->scriptName))
        {
            index = i;
            LeaveCriticalSection(g_Lock_142133F78);
            return e;
        }
    }
    LeaveCriticalSection(g_Lock_142133F78);
    return nullptr;
}
}

// @decomp va=0x140772e70 symbol=GetEntArrayByScriptName_140772E70 status=cleaned name=GetEntArrayByScriptName subsys=client_entities
extern "C" DECOMP_NOINLINE int GetEntArrayByScriptName_140772E70(VM* vm)
{
    const char* name = nullptr;
    {
        Value type;
        StringAt(vm, 1, name, type);
    }
    if (!name || !*name)
    {
        ReportError_1408DDB70("GetEntArrayByScriptName: Empty or null string given.\n");
        return 0;
    }
    NewArray_141062040(vm, 0);
    int pos = -1;
    for (Entity* e = Next(name, pos); e; e = Next(name, pos))
    {
        if (u8(e->flags >> 6) & 1)
            continue;
        if (const Value* instance = GetScriptObject_1407D9330(e))
        {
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
    return 1;
}
