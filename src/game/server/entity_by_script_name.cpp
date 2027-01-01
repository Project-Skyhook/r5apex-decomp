#include "tier0/pointer_bits.h"
#include <intrin.h>
// @decomp-ltcg
#include "vscript/script_instance.h"

namespace GetEntByScriptNameImpl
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
extern "C" void Error_1408DDB70(const char*, ...);
static FORCEINLINE int Index(const u8* entity)
{
    short id = *reinterpret_cast<const short*>(entity + 0x58);
    return id != -1 ? id : 0;
}
static __forceinline bool StrEq260(const char* a, const char* b) {
    s64 n = 0x104;
    while (n > 0) {
        u8 c = *a;
        --n;
        if (c != (u8)*b)
            return false;
        if (c == 0)
            break;
        ++a;
        ++b;
    }
    return true;
}

static __forceinline u8* FindNext(const char* name, int* pIdx) {
    EnterCriticalSection(lock_14271F1C8);
    s64 count = count_14279F1F0;
    int idx = *pIdx + 1;
    while ((s64)idx < count) {
        u8* ent = entities_14271F1F0[idx];
        if (StrEq260(name, reinterpret_cast<const char*>(ent + 0x248))) {
            LeaveCriticalSection(lock_14271F1C8);
            *pIdx = idx;
            return ent;
        }
        ++idx;
    }
    LeaveCriticalSection(lock_14271F1C8);
    return 0;
}


}
using namespace GetEntByScriptNameImpl;

// @decomp va=0x140e469d0 symbol=GetEntByScriptName_140E469D0 status=cleaned name=GetEntByScriptName subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* GetEntByScriptName_140E469D0(const char* name)
{
    if (!name || !*name)
    {
        Error_1408DDB70("GetEntByScriptName(): entity name is null or empty");
        return nullptr;
    }
    int index = -1;
    u8* entity = FindByScriptName_140B87050(entities_14271F1F0, name, &index);
    while (entity)
    {
        if (!static_cast<u8>((*reinterpret_cast<unsigned*>(entity + 0xd8) >> 6) & 1))
        {
            entity = PointerOps::ThroughSimd(entity);
            break;
        }
        entity = FindByScriptName_140B87050(entities_14271F1F0, name, &index);
    }
    if (!entity)
        Error_1408DDB70("GetEntByScriptName(): No entity with the script_name '%s' found\n", name);
    else
    {
        auto next = FindByScriptName_140B87050(entities_14271F1F0, name, &index);
        while (next)
        {
            if (!(u8(*reinterpret_cast<unsigned*>(next + 0xd8) >> 6) & 1))
            {
                Error_1408DDB70("GetEntByScriptName(): Multiple entities with the same script_name '%s' found (first found entity index = %d, second found entity index = %d\n", name, Index(entity), Index(next));
                break;
            }
            next = FindNext(name, &index);
        }
    }
    return entity;
}

static FORCEINLINE bool MatchesInstance(const u8* ent, const char* instanceName)
{
    u32 flags = *reinterpret_cast<const u32*>(ent + 216);
    if (static_cast<u8>(flags >> 6) & 1)
        return false;
    return strcmp(reinterpret_cast<const char*>(ent + 648), instanceName) == 0;
}

// @decomp va=0x140e46b90 symbol=ServerGetEntByScriptNameInInstance_Impl status=cleaned name=ServerGetEntByScriptNameInInstance_Impl subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* ServerGetEntByScriptNameInInstance_Impl(const char* scriptName, const char* instanceName)
{
    if (!scriptName || !*scriptName)
    {
        Error_1408DDB70("GetEntByScriptNameInInstance(): entity name is null or empty");
        return nullptr;
    }
    if (!instanceName)
    {
        Error_1408DDB70("Instance name is null");
        return nullptr;
    }

    int cursor = -1;
    u8* first = FindByScriptName_140B87050(entities_14271F1F0, scriptName, &cursor);
    while (first)
    {
        if (MatchesInstance(first, instanceName))
        {
            first = PointerOps::ThroughCarry(first);
            break;
        }
        first = FindByScriptName_140B87050(entities_14271F1F0, scriptName, &cursor);
    }
    if (!first)
    {
        Error_1408DDB70(
            "GetEntByScriptNameInInstance(): No entity with the script_name '%s' and instance_name '%s' found\n",
            scriptName,
            instanceName);
        return first;
    }

    u8* second = FindByScriptName_140B87050(entities_14271F1F0, scriptName, &cursor);
    while (second && !MatchesInstance(second, instanceName))
        second = FindByScriptName_140B87050(entities_14271F1F0, scriptName, &cursor);

    if (second)
    {
        Error_1408DDB70(
            "GetEntByScriptNameInInstance(): Multiple entities with the same script_name '%s' and instance_name '%s' found (first found entity index = %d, second found entity index = %d\n",
            scriptName,
            instanceName,
            Index(first),
            Index(second));
    }
    return first;
}
