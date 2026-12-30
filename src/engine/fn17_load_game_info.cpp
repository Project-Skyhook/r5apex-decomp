// Engine: Parses gameinfo.txt mod metadata into global buffers and loads server128.dll.

#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"
#include <string.h>

struct KeyValues
{
    u32 m_iKeyName : 24;
    u32 m_iKeyNameCaseSensitive1 : 8;
    u32 pad4;
    const char* m_sValue;
    const wchar_t* m_wsValue;
    union
    {
        int m_iValue;
        float m_flValue;
        u64 m_u64Value;
    };
    u8 pad20[0x8];
    s8 m_iDataType;
    u8 m_bHasEscapeSequences;
    u16 m_iKeyNameCaseSensitive2;
    u8 pad2C[0x24];
};
static_assert(sizeof(KeyValues) == 0x50, "KeyValues size");

struct KVSystemVtbl
{
    void* slot0;
    void* (*AllocKeyValuesMemory)(void* self, int size);
    void (*FreeKeyValuesMemory)(void* self, void* mem);
    void* slots[7];
    int (*GetSymbolForStringCaseSensitive)(void* self, int* outCaseInsensitive, const char* name, bool bCreate);
};

struct IKeyValuesSystem
{
    KVSystemVtbl* vtable;
};

extern "C" IKeyValuesSystem g_Global_141F105C0;
extern "C" char g_Global_141324120[];
extern "C" u8* g_Global_14171A598;
extern "C" void* g_Global_14B383120;
extern "C" char g_Global_14B383140[];
extern "C" char g_Global_14B38323F;
extern "C" char g_Global_14B383240[];
extern "C" char g_Global_14B38333F;
extern "C" char g_Global_14B383340[];
extern "C" char g_Global_14B38335F;
extern "C" int g_Global_14B383360;
extern "C" int g_Global_14B383364;
extern "C" bool g_Global_14B383368;
extern "C" bool g_Global_14B383369;

extern "C" __declspec(noalias) int sub_1402961E0(const char* dllName);
extern "C" void sub_140473210(KeyValues* kv);
extern "C" bool sub_140473670(KeyValues* kv, void* fs, const char* file, const char* pathId, void* pfn);
extern "C" KeyValues* sub_1404744E0(KeyValues* kv, const char* keyName, bool bCreate);
extern "C" const char* sub_140474AE0(KeyValues* kv, const char* keyName, const char* defVal);
extern "C" int sub_1411ADD54(const wchar_t* s);
extern "C" int sub_1411ADD80(const char* s);
extern "C" char* sub_1411BD6D0(char* dst, const char* src, int n);

static __forceinline void Q_strncpy(char* dst, const char* src, int maxLen)
{
    sub_1411BD6D0(dst, src, maxLen);
    dst[maxLen - 1] = '\0';
}

static __forceinline int GetKVInt(KeyValues* kv, const char* keyName, int defaultValue)
{
    KeyValues* dat = sub_1404744E0(kv, keyName, false);
    if (dat)
    {
        switch (dat->m_iDataType)
        {
        case 1: return sub_1411ADD80(dat->m_sValue);
        case 3: return static_cast<int>(dat->m_flValue);
        case 5: return sub_1411ADD54(dat->m_wsValue);
        case 7: return 0;
        default: return dat->m_iValue;
        }
    }
    return defaultValue;
}

// @decomp va=0x140296350 symbol=Func_140296350 status=cleaned name=LoadGameInfo subsys=engine_core
extern "C" DECOMP_NOINLINE int Func_140296350(void* arg0)
{
    memset(g_Global_14B383140, 0, 0x22C);
    g_Global_14B383360 = 1;
    g_Global_14B383368 = true;
    g_Global_14B383120 = nullptr;

    KeyValues* kv = static_cast<KeyValues*>(g_Global_141F105C0.vtable->AllocKeyValuesMemory(&g_Global_141F105C0, sizeof(KeyValues)));
    if (kv)
    {
        kv->m_iKeyName = 0;
        kv->m_iKeyNameCaseSensitive1 = 0;
        kv->m_iDataType = 0;
        kv->m_bHasEscapeSequences = 0;
        kv->m_iKeyNameCaseSensitive2 = 0;
        *reinterpret_cast<u64*>(reinterpret_cast<u8*>(kv) + 0x38) = 0;
        *reinterpret_cast<u64*>(reinterpret_cast<u8*>(kv) + 0x30) = 0;
        *reinterpret_cast<u64*>(reinterpret_cast<u8*>(kv) + 0x40) = 0;
        kv->m_sValue = nullptr;
        kv->m_wsValue = nullptr;
        kv->m_u64Value = 0;
        *reinterpret_cast<int*>(&arg0) = -1;
        int sym = g_Global_141F105C0.vtable->GetSymbolForStringCaseSensitive(&g_Global_141F105C0, reinterpret_cast<int*>(&arg0), "modinfo", true);
        kv->m_iKeyName = 0;
        kv->m_iKeyName = *reinterpret_cast<int*>(&arg0);
        kv->m_iKeyNameCaseSensitive1 = static_cast<u8>(sym);
        kv->m_iKeyNameCaseSensitive2 = static_cast<u16>(sym >> 8);
    }
    else
    {
        kv = nullptr;
    }

    void* fs = g_Global_14171A598 ? (g_Global_14171A598 + 8) : nullptr;
    if (sub_140473670(kv, fs, "gameinfo.txt", nullptr, nullptr))
    {
        Q_strncpy(g_Global_14B383140, sub_140474AE0(kv, "url_info", g_Global_141324120), 0x100);
        Q_strncpy(g_Global_14B383240, sub_140474AE0(kv, "url_dl", g_Global_141324120), 0x100);
        g_Global_14B383360 = GetKVInt(kv, "version", 0);
        g_Global_14B383364 = GetKVInt(kv, "size", 0);
        g_Global_14B383368 = (GetKVInt(kv, "svonly", 0) != 0);
        g_Global_14B383369 = (GetKVInt(kv, "cldll", 0) != 0);
        Q_strncpy(g_Global_14B383340, sub_140474AE0(kv, "hlversion", g_Global_141324120), 0x20);
    }

    if (kv)
    {
        sub_140473210(kv);
        g_Global_141F105C0.vtable->FreeKeyValuesMemory(&g_Global_141F105C0, kv);
    }

    return sub_1402961E0("server128.dll");
}
