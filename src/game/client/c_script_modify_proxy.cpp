#include "tier0/platform.h"
#include <string.h>

namespace
{
struct KeyValues;

struct CScriptModifyProxy
{
    u8 m_pad00[0x20];
    char m_szScriptFunc[260]; // +0x20
};

extern "C" bool ProxyBase_Init_1406E7910(CScriptModifyProxy* self, void* mat, KeyValues* kv);
extern "C" const char* KV_GetString_140474AE0(KeyValues* kv, const char* key, const char* defVal);
}

// @decomp va=0x14073bab0 symbol=ScriptModifyProxy_Init_14073BAB0 status=cleaned name=CScriptModifyProxy::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool ScriptModifyProxy_Init_14073BAB0(CScriptModifyProxy* self, void* mat, KeyValues* kv)
{
    if (!ProxyBase_Init_1406E7910(self, mat, kv))
        return false;

    const char* funcName = KV_GetString_140474AE0(kv, "scriptFuncName", "");
    if (!funcName)
        return false;
    if (!strstr(funcName, "VMTCallback_"))
        return false;

    constexpr size_t capacity = sizeof(self->m_szScriptFunc);
    auto* destination = self->m_szScriptFunc;
    strncpy(destination, funcName, capacity);
    destination[capacity - 1] = 0;
    return true;
}