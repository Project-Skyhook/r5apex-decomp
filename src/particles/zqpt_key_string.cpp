// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <string.h>

extern "C"
{
    extern void Warning_1408DDB70(const char* fmt, ...);
    extern const char g_szEmpty_141324120[];
    extern s32 Strcmp_1411C3A50(const char* a, const char* b);
    extern char g_KeyValBuf_16A30BA30[0x100];
    extern const char* GetEntClassname_140B61E30(void* self);
}

// Reads a keyvalue string into a shared static buffer, rejecting protected keys (model, texture, effect_name).
// @decomp va=0x140b5c210 symbol=ServerEntity_GetKeyValueString_140B5C210 status=cleaned name=sub_140b5c210 subsys=particles
extern "C" const char* ServerEntity_GetKeyValueString_140B5C210(void* self, const char* key)
{
    if (strcmp(key, "model") == 0)
    {
        Warning_1408DDB70("Use \"= GetValueForModelKey()\" instead of \"= kv.model\"\n");
        return g_szEmpty_141324120;
    }
    if (strcmp(key, "texture") == 0)
    {
        Warning_1408DDB70("Use \"= GetValueForTextureKey()\" instead of \"= kv.texture\"\n");
        return g_szEmpty_141324120;
    }
    if (Strcmp_1411C3A50(key, "effect_name") == 0)
    {
        Warning_1408DDB70("Use \"= GetValueForEffectNameKey()\" instead of \"= kv.effect_name\"\n");
        return g_szEmpty_141324120;
    }
    using GetKVFn = bool (*)(void*, const char*, char*, s32);
    if ((*reinterpret_cast<GetKVFn**>(self))[0xE0 / 8](self, key, g_KeyValBuf_16A30BA30, 0x100))
        return g_KeyValBuf_16A30BA30;
    Warning_1408DDB70("Entity %s does not contain kv.%s\n", GetEntClassname_140B61E30(self), key);
    return g_szEmpty_141324120;
}
