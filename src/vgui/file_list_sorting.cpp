// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct KeyValues
{
    u8 pad_00[0x08];
    char* m_sValue;
    wchar_t* m_wsValue;
    union {
        s32 m_iValue;
        float m_flValue;
        void* m_pValue;
    };
    u8 pad_20[0x08];
    s8 m_iDataType;
};

struct ListItemRef
{
    KeyValues* kv;
};

extern "C" {
s32 CRT_atoi_1411ADD80(const char* s);
s32 CRT_wtoi_1411ADD54(const wchar_t* s);
KeyValues* FindKey_1404744E0(KeyValues* kv, const char* key, bool create);
s64 KeyValues_GetUint64_140474960(KeyValues* kv, const char* key);
const char* GetString_140474AE0(KeyValues*, const char*, const char*);
int Compare_140466D30(const char*, const char*);
}

static inline s32 KVGetInt(KeyValues* kv, const char* key)
{
    KeyValues* dat = FindKey_1404744E0(kv, key, false);
    if (dat)
    {
        switch (dat->m_iDataType)
        {
        case 1: return CRT_atoi_1411ADD80(dat->m_sValue);
        case 3: return static_cast<s32>(dat->m_flValue);
        case 5: return CRT_wtoi_1411ADD54(dat->m_wsValue);
        case 7: return 0;
        default: return dat->m_iValue;
        }
    }
    return 0;
}
}

static DECOMP_NOINLINE s64 V_atoi64_14047C560(const char* text)
{
    s64 sign;
    if (*text == '-')
    {
        sign = -1;
        ++text;
    }
    else
        sign = 1;
    s64 value = 0;
    if (text[0] == '0' && (text[1] == 'x' || text[1] == 'X'))
    {
        text += 2;
        for (;;)
        {
            s64 c = *text++;
            if (c >= '0' && c <= '9')
                value = (value << 4) + c - '0';
            else if (c >= 'a' && c <= 'f')
                value = (value << 4) + c - 'a' + 10;
            else if (c >= 'A' && c <= 'F')
                value = (value << 4) + c - 'A' + 10;
            else
                return sign * value;
        }
    }
    if (text[0] == 39)
        return sign * text[1];
    for (;;)
    {
        s64 c = *text++;
        if (c < '0' || c > '9')
            return sign * value;
        value = value * 10 + c - '0';
    }
}

// @decomp va=0x1404a0900 symbol=FileList_SortFallback_1404A0900 status=cleaned name=FileList_SortByName subsys=vgui_and_input
extern "C" DECOMP_NOINLINE s32 FileList_SortFallback_1404A0900(void* self, ListItemRef* a, ListItemRef* b)
{
    s32 dirA = KVGetInt(a->kv, "directory");
    bool isDirA = dirA == 1;
    s32 dirB = KVGetInt(b->kv, "directory");
    bool isDirB = dirB == 1;
    if (isDirA != isDirB)
        return dirA == 1 ? -1 : 1;
    const char* sa = GetString_140474AE0(a->kv, "text", "");
    const char* sb = GetString_140474AE0(b->kv, "text", "");
    s32 na = static_cast<s32>(V_atoi64_14047C560(sa));
    s32 nb = static_cast<s32>(V_atoi64_14047C560(sb));
    if (na && nb)
    {
        if (na < nb)
            return -1;
        if (na > nb)
            return 1;
    }
    if (na)
        return -1;
    if (nb)
        return 1;
    return Compare_140466D30(sa, sb);
}

// @decomp va=0x1404a0bd0 symbol=FileList_SortByUint64Key_1404A0BD0 status=cleaned name=FileList_SortByUint64Key subsys=vgui_and_input
extern "C" DECOMP_NOINLINE s32 FileList_SortByUint64Key_1404A0BD0(void* self, ListItemRef* a, ListItemRef* b, const char* key)
{
    s32 dirA = KVGetInt(a->kv, "directory");
    bool isDirA = dirA == 1;
    s32 dirB = KVGetInt(b->kv, "directory");
    bool isDirB = dirB == 1;
    if (isDirA != isDirB)
        return dirA == 1 ? -1 : 1;
    s64 va = KeyValues_GetUint64_140474960(a->kv, key);
    s64 vb = KeyValues_GetUint64_140474960(b->kv, key);
    if (va == vb)
        return FileList_SortFallback_1404A0900(self, a, b);
    return va < vb ? -1 : 1;
}
