// @decomp-flags /volatile:iso
#include <intrin.h>
#include "tier0/platform.h"

struct ScriptCCSlot {
    void* pCC;
    u32 handle;
    u8 flags;
    u8 bUsed;
    u8 bUnk;
    u8 pad_0F;
};

struct ScriptCCManager {
    u8 pad_00[0x08];
    ScriptCCSlot slots[32];
};

extern "C" {
    s32 FormatName_14047CBE0(char* pDst, s32 nMaxLen, const char* pszFmt, ...);
    void* RegisterColorCorrection_1405AA830(void* pMgr, const char* pszName, const char* pszFile, u32 nFlags);
    void ReleaseSlot_1405AC010(void* pMgr, s32 slot);
    void DevWarning_1408DDB70(const char* pszFmt, ...);
    void* CopyBytes_14119E100(void* pDst, const void* pSrc, u64 nBytes);
    char* CopyText_1411BD6D0(char* pDst, const char* pSrc, u64 nBytes);
    extern ScriptCCManager g_Global_141F11FD0;
}

static inline void StripExtension(const char* in, char* out, s64 outSize)
{
    u64 len = ~0ULL;
    u64 address;
    do {
        ++len;
        _addcarry_u64(0, reinterpret_cast<u64>(in), len, &address);
    } while (*reinterpret_cast<const char*>(address));
    s64 end = static_cast<s64>(len) - 1;
    while (end > 0) {
        char c = in[end];
        if (c == '.' || c == '/') break;
        if (c == '\\') break;
        --end;
    }
    if (end > 0 && in[end] != '\\' && in[end] != '/' && end < outSize) {
        s64 n = (end < outSize - 1) ? end : (outSize - 1);
        if (out != in) CopyBytes_14119E100(out, in, static_cast<u64>(n));
        out[n] = '\0';
    } else if (out != in) {
        CopyText_1411BD6D0(out, in, static_cast<u64>(outSize));
        out[outSize - 1] = '\0';
    }
}

// @decomp va=0x1405abdd0 symbol=ScriptColorCorrection_LoadAsync_1405ABDD0 status=cleaned name=ScriptColorCorrection_LoadAsync subsys=physics
extern "C" DECOMP_NOINLINE s32 ScriptColorCorrection_LoadAsync_1405ABDD0(void* pUnused, const char* pszFilename, u32 nFlags)
{
    (void)pUnused;
    s32 slot = -1;
    for (s32 i = 0; i < 32; ++i) {
        if (!g_Global_141F11FD0.slots[i].bUsed) { slot = i; break; }
    }
    if (slot < 0) {
        DevWarning_1408DDB70("ScriptColorCorrection_LoadAsync: No free script colorcorrection slots available.\n");
        return -1;
    }
    ScriptCCSlot* pSlot = &g_Global_141F11FD0.slots[slot];
    pSlot->flags = 0;
    pSlot->bUsed = 1;
    pSlot->bUnk = 0;
    pSlot->handle = 0;
    // Preserve the flags across filename processing.
    u32 loadFlags;
    _addcarry_u32(0, nFlags, 0, &loadFlags);
    char szBase[260];
    StripExtension(pszFilename, szBase, 260);
    char szName[260];
    FormatName_14047CBE0(szName, 260, "%s_script_%d", szBase, slot);
    void* pCC = RegisterColorCorrection_1405AA830(&g_Global_141F11FD0, szName, pszFilename, loadFlags);
    pSlot->pCC = pCC;
    if (!pCC) {
        ReleaseSlot_1405AC010(&g_Global_141F11FD0, slot);
        DevWarning_1408DDB70("ScriptColorCorrection_LoadAsync: Failed to register color correction with filename '%s'.\n", pszFilename);
        return -1;
    }
    return slot;
}
