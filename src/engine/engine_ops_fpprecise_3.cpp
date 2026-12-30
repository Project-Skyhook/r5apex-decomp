// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Source Engine: Engine core panel traversal, active-panel lookup, video playback sync, heap sift-down, memory stats printing, CThread destructor, and Ebisu language helpers (/fp:precise).

#include "tier0/platform.h"

extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* lock);
extern "C" __declspec(dllimport) unsigned char __stdcall TryAcquireSRWLockExclusive(void* lock);

#include <intrin.h>

extern "C"
{
    // VGui panel traversal (0x1402854b0)
    struct IPanelVtbl_S2J
    {
        u8 pad00[0xf8];
        bool (__fastcall *IsVisible)(void* self, void* panel);                          // +0xf8
        u8 pad100[0x08];
        s32 (__fastcall *GetChildCount)(void* self, void* panel);                       // +0x108
        void* (__fastcall *GetChild)(void* self, void* panel, s32 idx);                 // +0x110
        u8 pad118[0xf8];
        void* (__fastcall *HitTest)(void* self, void* panel, s32 x, s32 y, bool flag);  // +0x210
    };
    struct IPanel_S2J
    {
        IPanelVtbl_S2J* vtbl;
    };
    struct PanelVec_S2J
    {
        void** m_pMemory;       // +0x00
        s32 m_nAllocCount;      // +0x08
        s32 m_nGrowSize;        // +0x0c
        u8 pad10[0x08];
        s32 m_nSize;            // +0x18
    };
    extern IPanel_S2J* g_pVGuiPanel_S2J;                                                // 0x14d40b358
    extern void __fastcall PanelVec_Grow_S2J(PanelVec_S2J* vec);                        // 0x14029f440

    // Active panel lookup (0x140287fd0)
    struct MemAllocVtbl_S2J
    {
        u8 pad00[0x28];
        void (__fastcall *Free)(void* self, void* p);                                   // +0x28
    };
    struct IMemAlloc_S2J
    {
        MemAllocVtbl_S2J* vtbl;
    };
    struct PanelMgrVtbl_S2J
    {
        u8 pad00[0x7a0];
        void* (__fastcall *GetPanelKV)(void* self, s32 id);                             // +0x7a0
        u8 pad7a8[0x68];
        s32 (__fastcall *GetState)(void* self);                                         // +0x810
        u8 pad818[0x10];
        void (__fastcall *GetIds)(void* self, void* outVec);                            // +0x828
    };
    struct PanelMgr_S2J
    {
        PanelMgrVtbl_S2J* vtbl;
    };
    struct VGuiVtbl_S2J
    {
        u8 pad00[0x90];
        s64 (__fastcall *LookupPanel)(void* self, void* ptr);                           // +0x90
    };
    struct VGui_S2J
    {
        VGuiVtbl_S2J* vtbl;
    };
    struct KeyValues_S2J
    {
        u8 pad00[0x18];
        void* m_pData;          // +0x18
        u8 pad20[0x08];
        u8 m_iDataType;         // +0x28
    };
    struct ActiveState_S2J
    {
        u8 pad00[0x6c];
        s32 m_nActive;          // +0x6c
    };
    struct PanelTool_S2J
    {
        u8 pad00[0x3b8];
        PanelMgr_S2J* m_pMgr;   // +0x3b8
    };
    struct UtlVecInt_S2J
    {
        s32* m_pMemory;         // +0x00
        s64 m_nAllocCount;      // +0x08
        s64 m_nGrowSize;        // +0x10
        s32 m_nSize;            // +0x18
    };
    extern ActiveState_S2J* g_pActiveState_S2J;                                         // 0x141745278
    extern VGui_S2J* g_pVGui_S2J;                                                       // 0x14d40b3c0
    extern IMemAlloc_S2J* g_pMemAlloc_S2J;                                              // 0x14d40b538
    extern s64 g_nActivePanel_S2J;                                                      // 0x141731f08
    extern IMemAlloc_S2J* __fastcall MemAlloc_Init_S2J(void);                           // 0x140462930
    extern KeyValues_S2J* __fastcall KV_FindKey_S2J(void* kv, const char* name, bool create); // 0x1404744e0

    // Video playback tick (0x1402afde0)
    struct IBikVtbl_S2J
    {
        u8 pad00[0xf0];
        bool (__fastcall *IsPlaying)(void* self, u16 handle);                           // +0xf0
        u8 padf8[0xd8];
        void (__fastcall *Pause)(void* self, u16 handle);                               // +0x1d0
        void (__fastcall *Stop)(void* self, u16 handle);                                // +0x1d8
        bool (__fastcall *IsPaused)(void* self, u16 handle);                            // +0x1e0
        u8 pade8[0x10];
        bool (__fastcall *ShouldPause)(void* self);                                     // +0x1f8
    };
    struct IBik_S2J
    {
        IBikVtbl_S2J* vtbl;
    };
    struct BikPlayer_S2J
    {
        u8 pad00[0x108];
        u16 m_hMaterial;        // +0x108
        u8 pad10a;
        u8 m_bClosed;           // +0x10b
        f32 m_flDuration;       // +0x10c
        f64 m_flStartTime;      // +0x110
        f64 m_flPauseStart;     // +0x118
        u8 pad120[0x1c];
        u8 m_bFinished;         // +0x13c
        u8 m_bShouldReset;      // +0x13d
        u8 m_bLooping;          // +0x13e
        u8 pad13f[0x5e1];
        u8 m_cs[0x28];          // +0x720
    };
    extern IBik_S2J* g_pBik_S2J;                                                        // 0x14d40b2f0
    extern f64 __fastcall Sys_FloatTime_S2J(void);                                      // 0x140466c00
    __declspec(dllimport) bool __stdcall TryEnterCriticalSection(void* cs);             // 0x141296868
    __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);                // 0x141296968
    __declspec(dllimport) void __stdcall DeleteCriticalSection(void* cs);               // 0x1412969a0
    __declspec(dllimport) s32 __stdcall GetExitCodeThread(void* h, u32* code);          // 0x141296570
    __declspec(dllimport) void* __stdcall TlsGetValue(u32 idx);                         // 0x1412964e8
    __declspec(dllimport) s32 __stdcall TlsSetValue(u32 idx, void* val);                // 0x141296588
    __declspec(dllimport) s32 __stdcall CloseHandle(void* h);                           // 0x141296928

    // Guarded exit wrapper (0x14044d3b0)
    extern void __fastcall Startup_InitGuard(void);                                     // 0x14044d2b0
    extern s32 __fastcall Startup_RunEntry(void* a, void* b, void* c, s32 d);           // 0x14044c240
    __declspec(noreturn) extern void __fastcall Startup_Exit(s32 code);                 // 0x1411bf478

    // Heap sift-down element (0x140454b40)
    struct HeapElem_S2J
    {
        u8 data[0x38];
    };
    typedef bool (__fastcall *HeapCmpFn_S2J)(const HeapElem_S2J* a, const HeapElem_S2J* b);

    // Memory stats descriptor (0x14045e830)
    struct MemFieldDesc_S2J
    {
        s32 type;               // +0x00
        s32 size;               // +0x04
        const char* name;       // +0x08
        size_t offset;          // +0x10
    };
    extern void __cdecl MemStats_Printf_S2J(void* out, const char* fmt, ...);           // 0x14045e9a0

    // CThread destructor (0x140463630)
    struct CThreadObj_S2J
    {
        void* vtbl;
        u8 m_cs[0x28];          // +0x08
        u8 pad30[0x08];
        void* m_hEvent38;       // +0x38
        u8 m_bOwns38;           // +0x40
        u8 pad41[0x07];
        void* m_hThread;        // +0x48
        u8 pad50[0x04];
        s32 m_nStatus;          // +0x54
        u8 pad58[0x28];
        u32 m_nFlags80;         // +0x80
        u8 pad84[0x04];
        void* m_hEvent88;       // +0x88
        u8 m_bOwns88;           // +0x90
    };
    extern u8 g_CThreadVtbl_S2J;                                                        // 0x14136a9f8
    extern u8 g_CThreadAssertMsg_S2J;                                                   // 0x14170b5d8
    extern u32 g_nTlsThreadObj_S2J;                                                     // 0x1641e4478
    __declspec(noreturn) extern void __fastcall CThread_Abort_S2J(void* pObj, void* pInfo); // 0x14119fe08

    // EbisuSDK_GetLanguage (0x140465100)
    struct EbisuResp_S2J
    {
        void* pHandle;          // +0x00
        u8 pad08[0x40];
        const char* pLang;      // +0x48
        u8 pad50[0x20];
    };
    extern u8 g_bEbisuLangInit_S2J;                                                     // 0x14d40bad7
    extern u8 g_bEbisuOnline_S2J;                                                       // 0x14d40b3fa
    extern s32 g_nEbisuAltLang_S2J;                                                     // 0x14171bce8
    extern const char* g_szEbisuLangA_S2J;                                              // 0x14171bc98
    extern const char* g_szEbisuLangB_S2J;                                              // 0x14171bcc8
    extern char g_szEbisuLangFull_S2J[0x100];                                           // 0x16a289a90
    extern char g_szEbisuLangShort_S2J[0x40];                                           // 0x167f4f4d0
    extern const char g_szEbisuErrFmt_S2J[];                                            // 0x14136afc0
    extern s32 __fastcall Ebisu_QueryLanguage_S2J(EbisuResp_S2J* resp, u64* outVal);    // 0x1410a2c60
    extern void __fastcall Ebisu_DestroyResponse_S2J(void* handle);                     // 0x1410a2be0
    extern const char* __cdecl strstr(const char* h, const char* n);                    // 0x14119e548
    extern void __cdecl Error(const char* fmt, ...);                                    // 0x140464c60
    extern void __cdecl strncpy(char* dst, const char* src, size_t n);                  // 0x1411bd6d0
    extern const char* __fastcall Ebisu_MapLanguage_S2J(const char* lang);              // 0x140464df0
}

static __forceinline void UtlVecInt_Purge_S2J(UtlVecInt_S2J* vec)
{
    if (vec->m_nGrowSize >= 0)
    {
        if (vec->m_pMemory)
        {
            if (!g_pMemAlloc_S2J)
                g_pMemAlloc_S2J = MemAlloc_Init_S2J();
            g_pMemAlloc_S2J->vtbl->Free(g_pMemAlloc_S2J, vec->m_pMemory);
            vec->m_pMemory = nullptr;
        }
        vec->m_nAllocCount = 0;
    }
}

static __forceinline bool CThread_IsAliveAndSelf_S2J(CThreadObj_S2J* self)
{
    if (!self->m_hThread)
        return false;
    u32 exitCode;
    if (!GetExitCodeThread(self->m_hThread, &exitCode) || exitCode != 0x103)
        return false;
    CThreadObj_S2J* cur = (g_nTlsThreadObj_S2J != (u32)-1) ? (CThreadObj_S2J*)TlsGetValue(g_nTlsThreadObj_S2J) : nullptr;
    return cur == self;
}

// @decomp va=0x1402854b0 symbol=VGui_CollectPanelsAtPoint status=cleaned name=sub_1402854b0 subsys=engine_core
extern "C" DECOMP_NOINLINE void VGui_CollectPanelsAtPoint(PanelVec_S2J* out, s32 x, s32 y, void* panel, bool ignoreVis)
{
    if (!ignoreVis && !g_pVGuiPanel_S2J->vtbl->IsVisible(g_pVGuiPanel_S2J, panel))
        return;
    if (g_pVGuiPanel_S2J->vtbl->HitTest(g_pVGuiPanel_S2J, panel, x, y, false))
    {
        s32 count = out->m_nSize;
        s32 found = -1;
        for (s32 i = 0; i < count; ++i)
        {
            if (out->m_pMemory[i] == panel)
            {
                found = i;
                break;
            }
        }
        if (found == -1)
        {
            PanelVec_Grow_S2J(out);
            out->m_pMemory[count] = panel;
        }
    }
    s32 childCount = g_pVGuiPanel_S2J->vtbl->GetChildCount(g_pVGuiPanel_S2J, panel);
    for (s32 i = 0; i < childCount; ++i)
    {
        void* child = g_pVGuiPanel_S2J->vtbl->GetChild(g_pVGuiPanel_S2J, panel, i);
        VGui_CollectPanelsAtPoint(out, x, y, child, ignoreVis);
    }
}

// @decomp va=0x140287fd0 symbol=VGui_UpdateActivePanelPtr status=cleaned name=sub_140287fd0 subsys=engine_core
extern "C" DECOMP_NOINLINE void VGui_UpdateActivePanelPtr(PanelTool_S2J* self)
{
    if (!g_pActiveState_S2J->m_nActive || self->m_pMgr->vtbl->GetState(self->m_pMgr) != 1)
    {
        g_nActivePanel_S2J = -1;
        return;
    }
    UtlVecInt_S2J ids;
    ids.m_pMemory = nullptr;
    ids.m_nAllocCount = 0;
    ids.m_nGrowSize = 0;
    ids.m_nSize = 0;
    self->m_pMgr->vtbl->GetIds(self->m_pMgr, &ids);
    void* kv = self->m_pMgr->vtbl->GetPanelKV(self->m_pMgr, ids.m_pMemory[0]);
    if (kv)
    {
        KeyValues_S2J* ptrKey = KV_FindKey_S2J(kv, "PanelPtr", false);
        if (ptrKey && ptrKey->m_iDataType == 4 && ptrKey->m_pData)
        {
            g_nActivePanel_S2J = g_pVGui_S2J->vtbl->LookupPanel(g_pVGui_S2J, ptrKey->m_pData);
        }
        else
        {
            g_nActivePanel_S2J = -1;
        }
    }
    else
    {
        g_nActivePanel_S2J = -1;
    }
    ids.m_nSize = 0;
    UtlVecInt_Purge_S2J(&ids);
    UtlVecInt_Purge_S2J(&ids);
}

// @decomp va=0x1402afde0 symbol=Bik_UpdatePlaybackState status=cleaned name=sub_1402afde0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Bik_UpdatePlaybackState(BikPlayer_S2J* self)
{
    if (!self)
        return;
    if (!TryAcquireSRWLockExclusive(self->m_cs))
        return;
    if (self->m_hMaterial != 0xffff && !self->m_bClosed)
    {
        if (g_pBik_S2J->vtbl->ShouldPause(g_pBik_S2J))
        {
            if (self->m_flPauseStart < 0.0)
            {
                g_pBik_S2J->vtbl->Pause(g_pBik_S2J, self->m_hMaterial);
                self->m_flPauseStart = Sys_FloatTime_S2J();
            }
            ReleaseSRWLockExclusive(self->m_cs);
            return;
        }
        if (self->m_flPauseStart >= 0.0)
        {
            f64 now = Sys_FloatTime_S2J();
            f64 paused = now - self->m_flPauseStart;
            self->m_flPauseStart = -1.0;
            self->m_flStartTime += paused;
        }
        if (g_pBik_S2J->vtbl->IsPaused(g_pBik_S2J, self->m_hMaterial))
        {
            if (self->m_bLooping)
            {
                ReleaseSRWLockExclusive(self->m_cs);
                return;
            }
            if (Sys_FloatTime_S2J() - self->m_flStartTime >= (f64)self->m_flDuration)
            {
                g_pBik_S2J->vtbl->Stop(g_pBik_S2J, self->m_hMaterial);
                goto check_playing;
            }
        }
        else
        {
        check_playing:
            if (!g_pBik_S2J->vtbl->IsPlaying(g_pBik_S2J, self->m_hMaterial) && !self->m_bFinished)
            {
                self->m_bFinished = 1;
                self->m_bShouldReset = 1;
            }
        }
    }
    ReleaseSRWLockExclusive(self->m_cs);
}

// @decomp va=0x14044d3b0 symbol=Startup_RunWithGuardAndExit status=cleaned name=sub_14044d3b0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Startup_RunWithGuardAndExit(void* a, void* b, void* c, s32 d)
{
    _ReadWriteBarrier();
    __nop();
    __nop();
    __nop();
    __nop();
    __nop();
    _ReadWriteBarrier();
    Startup_InitGuard();
    Startup_Exit(Startup_RunEntry(a, b, c, d));
}

// @decomp va=0x140454b40 symbol=Heap_Adjust56 status=cleaned name=sub_140454b40 subsys=engine_core
extern "C" DECOMP_NOINLINE void Heap_Adjust56(HeapElem_S2J* first, s64 hole, s64 bottom, const HeapElem_S2J* val, HeapCmpFn_S2J pred)
{
    const s64 top = hole;
    s64 idx = hole;
    const s64 maxSeqNonLeaf = (bottom - 1) >> 1;
    while (idx < maxSeqNonLeaf)
    {
        idx = 2 * idx + 2;
        if (pred(&first[idx], &first[idx - 1]))
            --idx;
        first[hole] = first[idx];
        hole = idx;
    }
    if (idx == maxSeqNonLeaf && (bottom & 1) == 0)
    {
        first[hole] = first[bottom - 1];
        hole = bottom - 1;
    }
    for (s64 parent = (hole - 1) >> 1; top < hole && pred(&first[parent], val); parent = (hole - 1) >> 1)
    {
        first[hole] = first[parent];
        hole = parent;
    }
    first[hole] = *val;
}

// @decomp va=0x14045e830 symbol=MemStats_PrintFields status=cleaned name=sub_14045e830 subsys=engine_core
extern "C" DECOMP_NOINLINE void MemStats_PrintFields(void* out, const MemFieldDesc_S2J** pDesc, const u8* base, s32 indent)
{
    for (;;)
    {
        const MemFieldDesc_S2J* d = *pDesc;
        s32 type = d->type;
        const u8* ptr = base + d->offset;
        *pDesc = d + 1;
        if (type == 0)
            break;
        if (type == 4)
        {
            MemStats_Printf_S2J(out, "%*s%s:\n", indent, "", d->name);
            MemStats_PrintFields(out, pDesc, ptr, indent + 1);
        }
        else
        {
            u64 val = (d->size == 8) ? *(const u64*)ptr : (u64)*(const u32*)ptr;
            if (type == 2)
                val <<= 12;
            if (type == 3)
            {
                MemStats_Printf_S2J(out, "%*s%-24s = %I64u\n", indent, "", d->name, val);
            }
            else
            {
                f32 mib = (f32)val * (1.0f / 1048576.0f);
                MemStats_Printf_S2J(out, "%*s%-24s = %.2f MiB (%I64u B)\n", indent, "", d->name, (f64)mib, val);
            }
        }
    }
}

// @decomp va=0x140463630 symbol=CThread_Dtor status=cleaned name=sub_140463630 subsys=engine_core
extern "C" DECOMP_NOINLINE void CThread_Dtor(CThreadObj_S2J* self)
{
    self->vtbl = &g_CThreadVtbl_S2J;
    if (CThread_IsAliveAndSelf_S2J(self) && CThread_IsAliveAndSelf_S2J(self))
    {
        self->m_nStatus = 0;
        if (self->m_nFlags80 & 1)
        {
            s32 zero = 0;
            CThread_Abort_S2J(&zero, &g_CThreadAssertMsg_S2J);
        }
        if (g_nTlsThreadObj_S2J != (u32)-1)
            TlsSetValue(g_nTlsThreadObj_S2J, nullptr);
        CloseHandle(self->m_hThread);
        self->m_hThread = nullptr;
    }
    if (self->m_hEvent88 && self->m_bOwns88)
        CloseHandle(self->m_hEvent88);
    if (self->m_hEvent38 && self->m_bOwns38)
        CloseHandle(self->m_hEvent38);
    DeleteCriticalSection(self->m_cs);
}

// @decomp va=0x140465100 symbol=EbisuSDK_GetLanguage status=cleaned name=EbisuSDK_GetLanguage subsys=engine_core
extern "C" DECOMP_NOINLINE const char* EbisuSDK_GetLanguage(void)
{
    if (g_bEbisuLangInit_S2J)
        return g_szEbisuLangShort_S2J;
    const char* lang = (g_nEbisuAltLang_S2J == 0) ? g_szEbisuLangB_S2J : g_szEbisuLangA_S2J;
    g_szEbisuLangFull_S2J[0] = '\0';
    if (g_bEbisuOnline_S2J)
    {
        EbisuResp_S2J resp;
        u64 tmp;
        if (Ebisu_QueryLanguage_S2J(&resp, &tmp) == 0)
        {
            if (*resp.pLang != '\0' && !strstr((const char*)resp.pHandle, resp.pLang))
                Error(g_szEbisuErrFmt_S2J, resp.pLang, (const char*)resp.pHandle);
            char local[0x80];
            strncpy(local, resp.pLang, 0x80);
            Ebisu_DestroyResponse_S2J((void*)tmp);
            const char* mapped = Ebisu_MapLanguage_S2J(local);
            if (mapped && *mapped != '\0')
                lang = mapped;
        }
    }
    strncpy(g_szEbisuLangFull_S2J, lang, 0x100);
    g_szEbisuLangFull_S2J[0xff] = '\0';
    strncpy(g_szEbisuLangShort_S2J, g_szEbisuLangFull_S2J, 0x40);
    g_szEbisuLangShort_S2J[0x3f] = '\0';
    g_bEbisuLangInit_S2J = 1;
    return g_szEbisuLangShort_S2J;
}
