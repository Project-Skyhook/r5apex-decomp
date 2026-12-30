// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <math.h>
#include <string.h>
#include <windows.h>

// --- Merged from engine_ops_fpprecise_4.cpp ---
namespace ag_u0 {
// Source Engine: Engine core helpers compiled with /fp:precise (range check, overlay free, bandwidth, studio weights, model info, file/dir IO, view angles).
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

struct Vec3
{
    f32 x, y, z;
};

struct CmdArgs
{
    u8 pad00[0x04];
    s32 argc;            // +0x04
    u8 pad08[0x408];
    const char* argv[1]; // +0x410
};

struct OverlayBase
{
    s32 type; // +0x00
};

struct BwSample
{
    f64 time;        // +0x00
    u32 sizeAndFlag; // +0x08 (bit 16 = valid, low 16 = size)
    u32 pad0c;
};

struct StudioWeightHdr
{
    u8 pad00[0xc0];
    u32 numEntries; // +0xc0
    s32 entryOff;   // +0xc4
};

struct StudioWeightAlt
{
    void* pad00;
    void** ptrs; // +0x08
};

struct StudioWeightCtx
{
    void* pad00;
    StudioWeightHdr* hdr; // +0x08
    StudioWeightAlt* alt; // +0x10
};

struct WeightItem
{
    u8 pad00[0x10];
    s32 value; // +0x10
};

struct ModelRef
{
    u8 pad00[0x110];
    s32 type;   // +0x110
    u8 pad114[0x2c];
    u16 handle; // +0x140
};

struct StudioHdrInfo
{
    u8 pad00[0x140];
    s32 nameOff;        // +0x140
    s32 nameLen;        // +0x144
    u8 pad148[0x10];
    s32 isCombined;     // +0x158
    u8 pad15c[0x04];
    u16 combinedHandle; // +0x160
};

struct CombinedSub
{
    u16 modelHandle; // +0x00
    u8 pad02[0xee];
};

struct CombinedData
{
    u8 pad00[0x68];
    CombinedSub* subs; // +0x68
    u8 pad70[0x10];
    s32 numSubs;       // +0x80
};

struct MDLCacheVtbl
{
    void* pad00[0x68 / 8];
    StudioHdrInfo* (__fastcall* GetStudioHdr)(void* self, u16 h, s32 zero); // +0x68
    void* pad70[(0x130 - 0x70) / 8];
    CombinedData* (__fastcall* GetCombined)(void* self, StudioHdrInfo* hdr, u16 h); // +0x130
};

struct MDLCache
{
    MDLCacheVtbl* vtbl;
};

struct LumpDirEntry
{
    u32 tag;     // +0x00
    u32 pad04;
    s32 offset;  // +0x08
    s32 size;    // +0x0c
};

struct IFileSystemBaseVtbl
{
    void* pad00[0xa0 / 8];
    void (__fastcall* RemoveFile)(void* self, const char* path, const char* pathId);         // +0xa0
    void* padA8;
    void (__fastcall* CreateDirHierarchy)(void* self, const char* path, const char* pathId); // +0xb0
    bool (__fastcall* IsDirectory)(void* self, const char* path, const char* pathId);        // +0xb8
    void* padC0[(0x1d8 - 0xc0) / 8];
    void* (__fastcall* OpenEx)(void* self, const char* path, const char* mode, s32 flags, void* p, void* q); // +0x1d8
};

struct IFileSystemSubVtbl
{
    s64   (__fastcall* Read)(void* self, void* dst, s64 size, void* fh);                                     // +0x00
    s64   (__fastcall* Write)(void* self, const void* src, s64 size, void* fh);                              // +0x08
    void* (__fastcall* Open)(void* self, const char* path, const char* mode, const char* pathId, s32 flags); // +0x10
    void  (__fastcall* Close)(void* self, void* fh);                                                         // +0x18
    void  (__fastcall* Seek)(void* self, void* fh, s64 pos, s32 mode);                                       // +0x20
    void* pad28[2];
    s64   (__fastcall* Size)(void* self, void* fh);                                                          // +0x38
    void* pad40[2];
    bool  (__fastcall* FileExists)(void* self, const char* path, const char* pathId);                        // +0x50
};

struct IFileSystem
{
    IFileSystemBaseVtbl* baseVtbl; // +0x00
    IFileSystemSubVtbl* subVtbl;   // +0x08
};

struct EngineSlotMgrVtbl
{
    void* pad00[5];
    s32 (__fastcall* GetActiveSlot)(void* self); // +0x28
};

struct EngineSlotMgr
{
    EngineSlotMgrVtbl* vtbl;
};

extern s32 g_State_231a10;              // 0x16073ae08
extern CRITICAL_SECTION g_OverlayLock;  // 0x160676d40
extern MDLCache* g_pMDLCache;           // 0x14d40b328
extern IFileSystem* g_pFileSystem;      // 0x14171a598
extern s32 g_LumpCount_252b60;          // 0x160697cc0
extern LumpDirEntry* g_pLumps_252b60;   // 0x160697ca8
extern char g_LumpPath_252b60[0x104];   // 0x1666ed030
extern EngineSlotMgr g_SlotMgr_2040c0;  // 0x14180a080
extern u8 g_ViewAngles_2040c0[];        // 0x141822da0
extern Vec3 g_DefaultAngle_2040c0;      // 0x167215070

extern "C" {
    f64 Crt_atof(const char* s);                                                                              // 0x1411b2f0c
    void sub_14022ab50();                                                                                     // 0x14022ab50
    void Crt_delete_sized(void* p, size_t sz);                                                                // 0x14117fcf0
    f64 Plat_FloatTime();                                                                                     // 0x140466c00
    void sub_1401d5d00(StudioWeightCtx* ctx, const void* item, s32 idx, void* p, WeightItem** items, f32* weights); // 0x1401d5d00
    void sub_14047ed80(void* outList, const char* name);                                                      // 0x14047ed80
    void sub_140210910(const char* path);                                                                     // 0x140210910
    bool sub_1401f9060(const Vec3* v);                                                                        // 0x1401f9060
    f32 Crt_fmodf(f32 x, f32 y);                                                                              // 0x141201d94
}

// @decomp va=0x140231a10 symbol=Engine_CmdTriggerRange900 status=cleaned name=sub_140231a10 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_CmdTriggerRange900(const CmdArgs* args)
{
    if (args->argc == 2 && g_State_231a10 >= 2)
    {
        f32 v = (f32)Crt_atof(args->argv[1]);
        if (v <= 0.0f || v > 900.0f)
            return;
        sub_14022ab50();
        sub_14022ab50();
    }
}

// @decomp va=0x140208230 symbol=DebugOverlay_FreeItem status=cleaned name=sub_140208230 subsys=engine_core
extern "C" DECOMP_NOINLINE void DebugOverlay_FreeItem(OverlayBase* item)
{
    EnterCriticalSection(&g_OverlayLock);
    switch (item->type)
    {
    case 2:
        item->type = 8;
        Crt_delete_sized(item, 0x50);
        break;
    case 3:
        item->type = 8;
        Crt_delete_sized(item, 0x1838);
        break;
    case 4:
        item->type = 8;
        LeaveCriticalSection(&g_OverlayLock);
        return;
    case 0:
        item->type = 8;
        Crt_delete_sized(item, 0x80);
        break;
    case 1:
        item->type = 8;
        Crt_delete_sized(item, 0x48);
        break;
    case 6:
        item->type = 8;
        Crt_delete_sized(item, 0x70);
        break;
    case 5:
    case 7:
        item->type = 8;
        Crt_delete_sized(item, 0x58);
        break;
    default:
        break;
    }
    LeaveCriticalSection(&g_OverlayLock);
}

// @decomp va=0x140264610 symbol=Net_CalcBandwidthKbps status=cleaned name=sub_140264610 subsys=engine_core
extern "C" DECOMP_NOINLINE f32 Net_CalcBandwidthKbps(const BwSample* samples, f32 window)
{
    u64 total = 0;
    f64 now = Plat_FloatTime();
    for (s32 i = 0; i < 256; ++i)
    {
        u32 sf = samples[i].sizeAndFlag;
        if ((sf & 0x10000u) && (f64)window + samples[i].time >= now)
            total += (u16)sf;
    }
    return (f32)((f64)((f32)total / window) * 8.0 / 1000.0);
}

// @decomp va=0x1401d5ee0 symbol=Studio_ComputeWeightedInt status=cleaned name=sub_1401d5ee0 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 Studio_ComputeWeightedInt(StudioWeightCtx* ctx, s32 idx, void* p)
{
    const void* item;
    if (!ctx->alt)
    {
        StudioWeightHdr* hdr = ctx->hdr;
        u32 clamped = ((u32)idx < hdr->numEntries) ? (u32)idx : 0;
        item = (const u8*)hdr + (s64)(s32)clamped * 0xd0 + hdr->entryOff;
    }
    else
    {
        item = ctx->alt->ptrs[(s64)idx * 3 + 1];
    }
    WeightItem* items[4];
    f32 weights[4];
    sub_1401d5d00(ctx, item, idx, p, items, weights);
    f32 total = 0.0f;
    for (s32 i = 0; i < 4; ++i)
    {
        if (weights[i] > 0.0f)
            total += (f32)items[i]->value * weights[i];
    }
    if (total > 1.0f)
        total += -1.0f;
    total += 0.01f;
    return (s32)total;
}

// @decomp va=0x140258a60 symbol=CModelInfoClient_vfunc_23 status=cleaned name=CModelInfoClient__vfunc_23 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CModelInfoClient_vfunc_23(void* self, const ModelRef* model, void* outList)
{
    (void)self;
    if (!model || model->type != 3)
        return false;
    StudioHdrInfo* hdr = g_pMDLCache->vtbl->GetStudioHdr(g_pMDLCache, model->handle, 0);
    if (!hdr)
        return false;
    if (!hdr->isCombined)
    {
        const char* name = hdr->nameLen ? ((const char*)hdr + hdr->nameOff) : 0;
        sub_14047ed80(outList, name);
        return true;
    }
    CombinedData* comb = g_pMDLCache->vtbl->GetCombined(g_pMDLCache, hdr, hdr->combinedHandle);
    if (comb)
    {
        for (s32 i = 0; i < comb->numSubs; ++i)
        {
            u16 h = *(u16*)((u8*)comb->subs + (s64)i * 0xf0);
            StudioHdrInfo* subHdr = g_pMDLCache->vtbl->GetStudioHdr(g_pMDLCache, h, 0);
            if (subHdr && subHdr->nameLen)
            {
                const char* name = (const char*)subHdr + subHdr->nameOff;
                if (name)
                    sub_14047ed80(outList, name);
            }
        }
    }
    return true;
}

// @decomp va=0x140210a80 symbol=Engine_CopyFile status=cleaned name=sub_140210a80 subsys=engine_core
extern "C" DECOMP_NOINLINE bool Engine_CopyFile(const char* srcPath, const char* dstPath)
{
    void* src = g_pFileSystem->subVtbl->Open((u8*)g_pFileSystem + 8, srcPath, "rb", 0, 0);
    if (!src)
        return false;
    sub_140210910(dstPath);
    void* dst = g_pFileSystem->subVtbl->Open((u8*)g_pFileSystem + 8, dstPath, "wb", "MOD", 0);
    if (!dst)
    {
        g_pFileSystem->subVtbl->Close((u8*)g_pFileSystem + 8, src);
        return false;
    }
    s64 rem = g_pFileSystem->subVtbl->Size((u8*)g_pFileSystem + 8, src);
    u8 buf[0x1000];
    while (rem > 0)
    {
        s64 chunk = (rem < 0x1000) ? rem : 0x1000;
        g_pFileSystem->subVtbl->Read((u8*)g_pFileSystem + 8, buf, chunk, src);
        g_pFileSystem->subVtbl->Write((u8*)g_pFileSystem + 8, buf, chunk, dst);
        rem -= chunk;
    }
    g_pFileSystem->subVtbl->Close((u8*)g_pFileSystem + 8, src);
    g_pFileSystem->subVtbl->Close((u8*)g_pFileSystem + 8, dst);
    return true;
}

// @decomp va=0x140252b60 symbol=Engine_ReadPrpsLump status=cleaned name=sub_140252b60 subsys=engine_core
extern "C" DECOMP_NOINLINE bool Engine_ReadPrpsLump(void* unused, void* dst, s32 dstSize)
{
    (void)unused;
    s32 idx;
    for (idx = g_LumpCount_252b60 - 1; idx >= 0; --idx)
    {
        if (g_pLumps_252b60[idx].tag == 0x73707270u)
            break;
    }
    if (idx < 0)
        return false;
    s64 size = g_pLumps_252b60[idx].size;
    if (dstSize < (s32)size)
        return false;
    char path[0x104];
    strncpy(path, g_LumpPath_252b60, 0x104);
    path[0x103] = '\0';
    void* fh = g_pFileSystem->baseVtbl->OpenEx(g_pFileSystem, path, "rb", 0, 0, 0);
    if (!fh)
        return false;
    g_pFileSystem->subVtbl->Seek((u8*)g_pFileSystem + 8, fh, (s64)g_pLumps_252b60[idx].offset, 0);
    s64 n = g_pFileSystem->subVtbl->Read((u8*)g_pFileSystem + 8, dst, size, fh);
    bool ok = n > 0;
    g_pFileSystem->subVtbl->Close((u8*)g_pFileSystem + 8, fh);
    return ok;
}

static DECOMP_FORCEINLINE f32 NormalizeAngle(f32 a)
{
    a = Crt_fmodf(a, 360.0f);
    if (a > 180.0f)
        a += -360.0f;
    else if (a < -180.0f)
        a += 360.0f;
    return a;
}

// @decomp va=0x1402040c0 symbol=CEngineClient_vfunc_59 status=cleaned name=CEngineClient__vfunc_59 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_vfunc_59(void* self, const Vec3* angles)
{
    (void)self;
    s32 slot = g_SlotMgr_2040c0.vtbl->GetActiveSlot(&g_SlotMgr_2040c0);
    Vec3* dst = (Vec3*)(g_ViewAngles_2040c0 + (s64)slot * 0x34a28);
    if (!sub_1401f9060(angles))
    {
        dst->x = g_DefaultAngle_2040c0.x;
        dst->y = g_DefaultAngle_2040c0.y;
        dst->z = g_DefaultAngle_2040c0.z;
        return;
    }
    f32 ax = NormalizeAngle(angles->x);
    f32 ay = NormalizeAngle(angles->y);
    f32 az = NormalizeAngle(angles->z);
    if (ax != dst->x || ay != dst->y || az != dst->z)
    {
        dst->x = ax;
        dst->y = ay;
        dst->z = az;
    }
}

// @decomp va=0x140210910 symbol=Engine_CreateDirHierarchy status=cleaned name=sub_140210910 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_CreateDirHierarchy(const char* path)
{
    char full[0x200];
    strncpy(full, path, 0x200);
    full[0x1ff] = '\0';
    for (char* p = full + 1; *p; ++p)
    {
        char ch = *p;
        if (ch == '/' || ch == '\\')
        {
            *p = '\0';
            char dir[0x104];
            strncpy(dir, full, 0x104);
            dir[0x103] = '\0';
            s32 len = (s32)strlen(dir);
            if (len > 0 && (dir[len - 1] == '\\' || dir[len - 1] == '/'))
                dir[len - 1] = '\0';
            const char* pathId = "MOD";
            if ((dir[0] == '\\' || dir[0] == '/') && (dir[1] == '\\' || dir[1] == '/'))
                pathId = 0;
            if (g_pFileSystem->subVtbl->FileExists((u8*)g_pFileSystem + 8, dir, pathId) &&
                !g_pFileSystem->baseVtbl->IsDirectory(g_pFileSystem, dir, pathId))
            {
                g_pFileSystem->baseVtbl->RemoveFile(g_pFileSystem, dir, pathId);
            }
            g_pFileSystem->baseVtbl->CreateDirHierarchy(g_pFileSystem, full, pathId);
            *p = ch;
        }
    }
}
} // namespace ag_u0

// --- Merged from engine_ops_fpprecise_5.cpp ---
namespace ag_u1 {
// Source Engine: Engine core jump-table dispatchers for VGui panels and region rating lookup (/fp:precise).


extern "C"
{
    struct CEngineVGui
    {
        u8 pad00[0x48];
        void* m_pDefault;       // +0x48
        void* m_pPanel1;        // +0x50
        void* m_pPanel5;        // +0x58
        void* m_pPanel2;        // +0x60
        void* m_pPanel6;        // +0x68
        void* m_pPanel4;        // +0x70
        void* m_pPanel3;        // +0x78
        void* m_pPanel8;        // +0x80
        void* m_pUnused88;      // +0x88
        void* m_pPanel7;        // +0x90
    };

    struct PanelVtbl
    {
        void (__fastcall *fn0)(void* self);
    };

    struct IPanel
    {
        PanelVtbl* vtbl;
    };

    extern u8 g_bVGuiDisabled_162C61208;  // 0x162c61208
}

// @decomp va=0x140282db0 symbol=CEngineVGui_vfunc_2 status=cleaned name=CEngineVGui__vfunc_2 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEngineVGui_vfunc_2(CEngineVGui* self, s32 id)
{
    if (g_bVGuiDisabled_162C61208)
        return nullptr;
    switch (id)
    {
    case 2: return self->m_pPanel1;
    case 1: return self->m_pPanel2;
    case 3: return self->m_pPanel3;
    case 5: return self->m_pPanel4;
    case 6: return self->m_pPanel5;
    case 7: return self->m_pPanel6;
    case 8: return self->m_pPanel7;
    case 9: return self->m_pPanel8;
    default: return self->m_pDefault;
    }
}

static inline void* CEngineVGui_GetPanel(CEngineVGui* self, s32 id)
{
    if (g_bVGuiDisabled_162C61208)
        return nullptr;
    switch (id)
    {
    case 2: return self->m_pPanel1;
    case 1: return self->m_pPanel2;
    case 3: return self->m_pPanel3;
    case 5: return self->m_pPanel4;
    case 6: return self->m_pPanel5;
    case 7: return self->m_pPanel6;
    case 8: return self->m_pPanel7;
    case 9: return self->m_pPanel8;
    default: return self->m_pDefault;
    }
}

// @decomp va=0x140282e40 symbol=CEngineVGui_vfunc_1 status=cleaned name=CEngineVGui__vfunc_1 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineVGui_vfunc_1(CEngineVGui* self, s32 id)
{
    IPanel* p = (IPanel*)CEngineVGui_GetPanel(self, id);
    p->vtbl->fn0(p);
}

// @decomp va=0x1402979b0 symbol=GetRatingBoardForRegion status=cleaned name=sub_1402979b0 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* GetRatingBoardForRegion(s32 regionId)
{
    switch (regionId)
    {
    case 0x27:
    case 0xf4: return "ESRB";
    case 0x0e:
    case 0x15:
    case 0x3d:
    case 0x44:
    case 0x4b:
    case 0x4d:
    case 0x54:
    case 0x62:
    case 0x76:
    case 0x8f:
    case 0xb0:
    case 0xb1:
    case 0xbf:
    case 0xc1:
    case 0xd9:
    case 0xdd:
    case 0xdf:
    case 0xf2: return "PEGI";
    case 0x5e: return "USK";
    case 0x7a: return "CERO";
    case 0x86: return "GRAC";
    case 0x0c: return "ACB";
    case 0xb7: return "OFLC";
    case 0x20:
    case 0x2d:
    case 0x2e:
    case 0x33:
    case 0x68:
    case 0x6d:
    case 0x71:
    case 0xa6:
    case 0xd1:
    case 0xd7:
    case 0xed: return "";
    default: return nullptr;
    }
}
} // namespace ag_u1
