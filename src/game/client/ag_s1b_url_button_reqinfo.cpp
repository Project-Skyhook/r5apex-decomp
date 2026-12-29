// vgui::URLButton::RequestInfo handling for GetState and GetCommand.
#include "tier0/platform.h"

namespace URLButtonReqInfo
{
struct KeyValues
{
    u8 m_pad00[0x03];
    u8 m_nSymbolLow;   // +0x03
    u8 m_pad04[0x14];
    s32 m_iValue;      // +0x18
    u8 m_pad1C[0x0C];
    u8 m_nDataType;    // +0x28
    u8 m_pad29;
    u16 m_nSymbolHigh; // +0x2A
};

struct IKeyValuesSystemVtbl
{
    u8 m_pad00[0x20];
    const char* (*GetStringForSymbol)(void* self, s32 symbol);
};

struct IKeyValuesSystem
{
    IKeyValuesSystemVtbl* vtbl;
};

struct URLButtonVtbl
{
    u8 m_pad00[0x8F8];
    u8 (*GetState)(void* self);
};

struct URLButton
{
    URLButtonVtbl* vtbl;
    u8 m_pad08[0x320];
    KeyValues* m_pCommand; // +0x328
};

extern "C" IKeyValuesSystem g_KeyValuesSystem_141F105C0;
extern "C" char g_EmptyString_141324120;

extern "C" s32 V_stricmp_140466D30(const char* a, const char* b);
extern "C" KeyValues* KV_FindKey_1404744E0(KeyValues* kv, const char* name, bool create);
extern "C" const char* KV_GetString_140474AE0(KeyValues* kv, const char* key, const char* defVal);
extern "C" void KV_SetStringValue_140474FD0(KeyValues* kv, const char* val);
extern "C" bool ButtonBase_RequestInfo_1404AC490(URLButton* self, KeyValues* out);

static DECOMP_FORCEINLINE const char* GetKVName(KeyValues* kv)
{
    if (kv)
    {
        s32 sym = (static_cast<s32>(kv->m_nSymbolHigh) << 8) | kv->m_nSymbolLow;
        return g_KeyValuesSystem_141F105C0.vtbl->GetStringForSymbol(&g_KeyValuesSystem_141F105C0, sym);
    }
    return &g_EmptyString_141324120;
}
} // namespace URLButtonReqInfo

using namespace URLButtonReqInfo;

// @decomp va=0x140925e20 symbol=URLButton_RequestInfo_140925E20 status=cleaned name=vgui::URLButton::vfunc_14 subsys=client_entities
extern "C" DECOMP_NOINLINE bool URLButton_RequestInfo_140925E20(URLButton* self, KeyValues* outData)
{
    if (V_stricmp_140466D30(GetKVName(outData), "GetState") == 0)
    {
        s32 state = self->vtbl->GetState(self);
        KeyValues* key = KV_FindKey_1404744E0(outData, "state", true);
        if (key)
        {
            key->m_iValue = state;
            key->m_nDataType = 2;
        }
        return true;
    }

    if (V_stricmp_140466D30(GetKVName(outData), "GetCommand") == 0)
    {
        if (self->m_pCommand)
        {
            const char* cmd = KV_GetString_140474AE0(self->m_pCommand, "command", &g_EmptyString_141324120);
            KeyValues* key = KV_FindKey_1404744E0(outData, "command", true);
            if (key)
                KV_SetStringValue_140474FD0(key, cmd);
        }
        else
        {
            KeyValues* key = KV_FindKey_1404744E0(outData, "command", true);
            if (key)
                KV_SetStringValue_140474FD0(key, &g_EmptyString_141324120);
        }
        return true;
    }

    return ButtonBase_RequestInfo_1404AC490(self, outData);
}
