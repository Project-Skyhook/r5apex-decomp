// Squirrel binding collecting client entities matching a script name within a named instance.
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
struct Registry
{
    byte pad[0x200050];
    Entity* entries[65536];
    s64 count;
};
extern "C" Registry g_Registry_141F33F50;
extern "C" byte g_Lock_142133F78[];
extern "C" s64 g_Count_1421B3FA0;
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" Entity* FindFirst_140801EB0(Registry*, const char*, int*);
extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" void SQ_TypeName_14109AED0(VM*, Value*, Value*);
extern "C" void SQ_ThrowError_1410833A0(VM*, const char*, ...);
extern "C" void NewArray_141062040(VM*, int);
extern "C" const Value* GetScriptObject_1407D9330(Entity*);
extern "C" void PushValue_141065150(VM*, Value*);
extern "C" void Append_1410621F0(VM*, int);

static FORCEINLINE bool StringAt(VM* vm, int index, const char*& out, Value& type)
{
    Value* arg = reinterpret_cast<Value*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(vm->args + index))));
    if (arg->type != 0x08000010)
    {
        type.tag = 0x01000001;
        type.object = reinterpret_cast<decltype(type.object)>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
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

static FORCEINLINE Entity* Next(Registry* list, const char* name, int& index)
{
    EnterCriticalSection(g_Lock_142133F78);
    if (++index < g_Count_1421B3FA0)
    {
        Entity** it = list->entries + index;
        do
        {
            Entity* entity = *it;
            if (Match(name, entity->scriptName))
            {
                LeaveCriticalSection(g_Lock_142133F78);
                return entity;
            }
            ++it;
        } while (++index < g_Count_1421B3FA0);
    }
    LeaveCriticalSection(g_Lock_142133F78);
    return nullptr;
}
}

// @decomp va=0x140773120 symbol=GetEntArrayByScriptNameInInstance_140773120 status=cleaned name=GetEntArrayByScriptNameInInstance subsys=client_entities
extern "C" DECOMP_NOINLINE int GetEntArrayByScriptNameInInstance_140773120(VM* vm)
{
    alignas(16) Value type;
    const char* name = nullptr;
    StringAt(vm, 1, name, type);
    if (!name || !*name)
    {
        ReportError_1408DDB70("GetEntArrayByScriptNameInInstance: Empty or null script name given.\n");
        return 0;
    }
    const char* instance = nullptr;
    StringAt(vm, 2, instance, type);
    if (!instance || !*instance)
    {
        ReportError_1408DDB70("GetEntArrayByScriptNameInInstance: Empty or null instance name given.\n");
        return 0;
    }
    NewArray_141062040(vm, 0);
    int first = -1;
    Registry* list = &g_Registry_141F33F50;
    Entity* entity = FindFirst_140801EB0(list, name, &first);
    if (entity)
    {
        for (int index = first; entity; entity = Next(list, name, index))
        {
            if (const Value* obj = entity ? GetScriptObject_1407D9330(entity) : nullptr)
            {
                if (!(u8(entity->flags >> 6) & 1) && !strcmp(entity->instance, instance))
                {
                    type = *obj;
                    PushValue_141065150(vm, &type);
                    Append_1410621F0(vm, -2);
                }
            }
        }
    }
    return 1;
}
