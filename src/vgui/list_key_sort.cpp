#include <intrin.h>
#include "tier0/platform.h"

namespace
{
extern "C" int Compare_140466D30(const char*, const char*);

struct KeyValues
{
    u8 pad00[0x18];
    void* m_pValue;
    u8 pad20[8];
    s8 m_iDataType;
};
struct ListItemRef
{
    KeyValues* kv;
};
extern "C"
{
    extern const char* g_pszSortKey_14D410868;
    extern bool g_bSortByValue_14D410870;
    KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
    s32 KeyValues_GetInt(KeyValues*, const char*, s32);
    const char* GetString_140474AE0(KeyValues*, const char*, const char*);
}

// @decomp va=0x1404aeae0 size=312 status=cleaned symbol=ListPanel_DefaultSort_1404aeae0 name=ListPanel::DefaultSort subsys=vgui_and_input
extern "C" DECOMP_NOINLINE s32 ListPanel_DefaultSort_1404aeae0(void* ctx, ListItemRef* a, ListItemRef* b) {
    if (!a || !b)
        return 0;
    const char* key = g_pszSortKey_14D410868;
    if (g_bSortByValue_14D410870) {
        KeyValues* ka = FindKey_1404744E0(a->kv, key, true);
        s32 type = ka ? ka->m_iDataType : 0;
        if (type == 2) {
            s32 ia = KeyValues_GetInt(a->kv, key, 0);
            s32 ib = KeyValues_GetInt(b->kv, key, 0);
            if (ia < ib) return -1;
            return ia > ib ? 1 : 0;
        }
        const char* sa = GetString_140474AE0(a->kv, key, "");
        const char* sb = GetString_140474AE0(b->kv, key, "");
        return Compare_140466D30(sa, sb);
    }
    KeyValues* ka = FindKey_1404744E0(a->kv, key, false);
    u64 paBits;
    _addcarry_u64(0, reinterpret_cast<u64>((ka && ka->m_iDataType == 4) ? ka->m_pValue : nullptr), 0, &paBits);
    void* pa = reinterpret_cast<void*>(paBits);
    KeyValues* kb = FindKey_1404744E0(b->kv, key, false);
    void* pb = (kb && kb->m_iDataType == 4) ? kb->m_pValue : nullptr;
    if (pa < pb) return -1;
    return pa > pb ? 1 : 0;
}
}
