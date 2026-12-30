// @decomp-ltcg
// @decomp-remove-flags /GT /fp:fast
// @decomp-flags /GA /fp:precise
// Engine core job-system TLS helper functions.
#include <stddef.h>

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;

extern "C" __declspec(selectany) unsigned long _tls_index = 0;

struct JobEntry {
    u8 pad00[0x10];
    u8 m_shift;    // 0x10
    u8 pad11[0x27];
    u32 m_stride;  // 0x38
    u8 pad3c[0x04];
};
static_assert(sizeof(JobEntry) == 0x40, "JobEntry size");

struct TlsState {
    u8 m_slot;
    u8 pad01[0x3f];
};
static_assert(sizeof(TlsState) == 0x40, "TlsState size");

struct SlotCb {
    void (__fastcall *m_enter)(); // 0x00
    void (__fastcall *m_exit)();  // 0x08
    u8 pad10[0x70];
};
static_assert(sizeof(SlotCb) == 0x80, "SlotCb size");

extern "C" {
#pragma comment(linker, "/include:g_AgW2hEngTls2Pad")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZB", long, read, write)
#pragma section(".tlsdata$ZZC", long, read, write)
__declspec(selectany) __declspec(allocate(".tlsdata")) u8 g_AgW2hEngTls2Pad[0x08] = {};
#pragma comment(linker, "/alternatename:g_tlsSlot_w2he2=g_AgW2hEngTls2Slot")
__declspec(selectany) __declspec(allocate(".tlsdata$ZZB")) u32 g_AgW2hEngTls2Slot = 0;
#pragma comment(linker, "/alternatename:g_tlsJobId_w2he2=g_AgW2hEngTls2Job")
__declspec(selectany) __declspec(allocate(".tlsdata$ZZC")) u32 g_AgW2hEngTls2Job = 0;
extern __declspec(thread) u32 g_tlsSlot_w2he2;
extern __declspec(thread) u32 g_tlsJobId_w2he2;

extern JobEntry g_jobs_167ee3e00[];     // 0x167ee3e00
extern s32 g_cnt_1666ed41c;             // 0x1666ed41c
extern TlsState g_tlsStates_167f4ca58[];// 0x167f4ca58
extern SlotCb g_slotCbs_167EE1E08[];

bool __fastcall sub_14045bac0(void* cb, u64 key, u64 mask, u64 zero); // 0x14045bac0
void __fastcall sub_14022cb20(void* self);                             // 0x14022cb20

// @decomp va=0x14022d030 size=111 status=cleaned symbol=sub_14022d030
void __fastcall sub_14022d030(void* self, void* flag) {
    u8 shift = g_jobs_167ee3e00[g_tlsJobId_w2he2 & 0xfffu].m_shift;
    u64 mask = (1ull << shift) - 1;
    sub_14045bac0(nullptr, 0, mask, 0);
    sub_14022cb20(self);
    if (flag)
        ++g_cnt_1666ed41c;
}

// @decomp va=0x14045bff0 size=115 status=cleaned symbol=sub_14045bff0
void __fastcall sub_14045bff0(void (__fastcall *fn)(u8*), u8* data, size_t count) {
    fn(data);
    if (--count != 0) {
        u32 stride = g_jobs_167ee3e00[g_tlsJobId_w2he2 & 0xfffu].m_stride;
        do {
            data += stride;
            fn(data);
        } while (--count != 0);
    }
}

// @decomp va=0x14045b430 size=122 status=cleaned symbol=sub_14045b430
void __fastcall sub_14045b430(u8 newSlot) {
    u32 idx = g_tlsSlot_w2he2;
    u8 oldSlot = g_tlsStates_167f4ca58[idx].m_slot;
    if (newSlot != oldSlot) {
        g_tlsStates_167f4ca58[idx].m_slot = newSlot;
        if (oldSlot && g_slotCbs_167EE1E08[oldSlot].m_exit)
            g_slotCbs_167EE1E08[oldSlot].m_exit();
        if (g_slotCbs_167EE1E08[newSlot].m_enter)
            g_slotCbs_167EE1E08[newSlot].m_enter();
    }
}

} // extern "C"

struct ISourceVersion
{
    struct Vtbl
    {
        void* pad[52];
        s32 (*GetChangeList)(ISourceVersion*); // +0x1a0
        bool (*HasChangeList)(ISourceVersion*); // +0x1a8
    }* vtbl;
};

extern "C" u8 g_bBuildTxtChecked_14C119B86; // 0x14c119b86
extern "C" u8 g_bBuildTxtLoaded_14C119B85; // 0x14c119b85
extern "C" u8 g_bChangeListLoaded_14C119B87; // 0x14c119b87
extern "C" char g_buildTxtBuf_14C119B90[0x40]; // 0x14c119b90
extern "C" char g_changeListBuf_14C119BD0[0x40]; // 0x14c119bd0
extern "C" u32 g_mainThreadId_1641E443C; // 0x1641e443c
extern "C" u32 g_altThreadId_14171BC84; // 0x14171bc84
extern "C" u32 g_tlsThreadFlag_14D40B954; // 0x14d40b954
extern "C" ISourceVersion* g_pSourceVersion_14D40B398; // 0x14d40b398

extern "C" {
    __declspec(dllimport) u32 __stdcall GetCurrentThreadId();
    bool Engine_ReadVersionFile_140344830(const char* name, char* outBuf, s32 size); // 0x140344830
    void Format_14047CBE0(char* dst, s32 size, const char* fmt, ...); // 0x14047cbe0
}

// @decomp va=0x1401ff370 symbol=Engine_GetBuildString status=cleaned name=CEngineClient::vfunc_328 subsys=engine_core
extern "C" __declspec(noinline) const char* Engine_GetBuildString(void* self)
{
    const char* result = g_buildTxtBuf_14C119B90;
    if (!g_bBuildTxtChecked_14C119B86)
    {
        if (GetCurrentThreadId() != g_mainThreadId_1641E443C)
        {
            if (GetCurrentThreadId() != g_altThreadId_14171BC84 || g_tlsThreadFlag_14D40B954 != g_tlsJobId_w2he2)
                goto fallback;
        }
        g_bBuildTxtChecked_14C119B86 = 1;
        g_bBuildTxtLoaded_14C119B85 = Engine_ReadVersionFile_140344830("build.txt", g_buildTxtBuf_14C119B90, 0x40);
    }
    if (!g_bBuildTxtLoaded_14C119B85)
    {
        result = g_changeListBuf_14C119BD0;
        if (!g_bChangeListLoaded_14C119B87)
        {
            if (!g_pSourceVersion_14D40B398)
                goto fallback;
            if (g_pSourceVersion_14D40B398->vtbl->HasChangeList(g_pSourceVersion_14D40B398))
            {
                s32 cl = g_pSourceVersion_14D40B398->vtbl->GetChangeList(g_pSourceVersion_14D40B398);
                Format_14047CBE0(g_changeListBuf_14C119BD0, 0x40, "Change #%d", cl);
                g_bChangeListLoaded_14C119B87 = 1;
            }
            else if (!g_bChangeListLoaded_14C119B87)
            {
                goto fallback;
            }
        }
    }
    return result;
fallback:
    return "R5";
}
