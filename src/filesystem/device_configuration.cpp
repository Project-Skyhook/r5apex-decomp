// @decomp-ltcg
// Filesystem / config: merge platform device configuration (.ekv) into a KeyValues tree.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct KeyValues {
    u8 pad00[0x03];
    u8 m_iKeyNameLow;     // 0x03
    u8 pad04[0x26];
    u16 m_iKeyNameHigh;   // 0x2A
    u8 pad2C[0x04];
    KeyValues* m_pPeer;   // 0x30
    KeyValues* m_pSub;    // 0x38
};

struct ConfigRule {
    const char* pszName;  // 0x00
    bool bLessIsBetter;   // 0x08
    u8 pad09[7];
};

struct IKeyValuesSystemVtbl {
    void* pad00[2];
    void (*FreeKeyValuesMemory)(void* self, void* pMem); // 0x10
    void* pad18[1];
    const char* (*GetStringForSymbol)(void* self, int symbol); // 0x20
};

struct IKeyValuesSystem {
    IKeyValuesSystemVtbl* vtbl;
};

extern "C"
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

    KeyValues* LoadDeviceConfig_1403678A0(const char* pszFile);
    void DestroyKeyValues_140473210(KeyValues* kv);
    KeyValues* FindKey_1404744E0(KeyValues* kv, const char* keyName, bool bCreate);
    float KeyValues_GetFloat_140474A20(KeyValues* kv, const char* keyName, float defaultVal);
    const char* GetString_140474AE0(KeyValues* kv, const char* keyName, const char* defaultVal);
    void SetString_140474FD0(KeyValues* kv, const char* value);
    int Format_14047CBE0(char* dst, size_t size, const char* fmt, ...);
    char* Append_1411C1A80(char* dst, const char* src, size_t count);

    extern ConfigRule g_DeviceRules_14171A800[0x1B];
    extern IKeyValuesSystem g_KeyValuesSystem_141F105C0;
}

static DECOMP_FORCEINLINE void AppendCapped(char* dst, const char* src, size_t maxLen, size_t srcLen)
{
    size_t curLen = strlen(dst);
    size_t toCopy = srcLen;
    if (curLen + toCopy >= maxLen)
        toCopy = maxLen - 1 - curLen;
    if (toCopy > 0) {
        Append_1411C1A80(dst, src, toCopy)[maxLen - 1] = '\0';
    }
}

}

// @decomp va=0x140367a70 symbol=PerformSystemConfiguration_140367A70 status=cleaned name=PerformSystemConfiguration subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void PerformSystemConfiguration_140367A70(KeyValues* pTarget, u32 deviceId, const char* pszBase)
{
    char path[0x104];
    if (deviceId == 0x16A) {
        Format_14047CBE0(path, sizeof(path), "cfg\\%s_durango", pszBase);
    } else if (deviceId == 0x16B) {
        Format_14047CBE0(path, sizeof(path), "cfg\\%s_durango_retail", pszBase);
    } else if (deviceId == 0x16C) {
        Format_14047CBE0(path, sizeof(path), "cfg\\%s_ps4", pszBase);
    } else if (deviceId == 0x16D) {
        Format_14047CBE0(path, sizeof(path), "cfg\\%s_ps4_retail", pszBase);
    } else {
        Format_14047CBE0(path, sizeof(path), "cfg\\%s_%d", pszBase, deviceId);
    }

    AppendCapped(path, "_pc", sizeof(path), 3);
    AppendCapped(path, ".ekv", sizeof(path), 4);

    KeyValues* pLoaded = LoadDeviceConfig_1403678A0(path);
    if (!pLoaded)
        return;

    for (KeyValues* pSub = pLoaded->m_pSub; pSub != nullptr; pSub = pSub->m_pPeer) {
        int sym = (static_cast<int>(pSub->m_iKeyNameHigh) << 8) | pSub->m_iKeyNameLow;
        const char* pszKey = g_KeyValuesSystem_141F105C0.vtbl->GetStringForSymbol(&g_KeyValuesSystem_141F105C0, sym);

        for (u32 idx = 0; idx < 0x1Bu; ++idx) {
            if (Compare_140466D30(g_DeviceRules_14171A800[idx].pszName, pszKey) == 0) {
                if (FindKey_1404744E0(pTarget, pszKey, false)) {
                    float curVal = KeyValues_GetFloat_140474A20(pTarget, pszKey, 0.0f);
                    float newVal = KeyValues_GetFloat_140474A20(pSub, nullptr, 0.0f);
                    if (g_DeviceRules_14171A800[idx].bLessIsBetter) {
                        if (newVal >= curVal)
                            break;
                    } else {
                        if (curVal >= newVal)
                            break;
                    }
                }

                const char* pszVal = GetString_140474AE0(pSub, nullptr, "");
                KeyValues* pDst = FindKey_1404744E0(pTarget, pszKey, true);
                if (pDst)
                    SetString_140474FD0(pDst, pszVal);
                break;
            }
        }
    }

    DestroyKeyValues_140473210(pLoaded);
    g_KeyValuesSystem_141F105C0.vtbl->FreeKeyValuesMemory(&g_KeyValuesSystem_141F105C0, pLoaded);
}
