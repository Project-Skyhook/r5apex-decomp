// Engine core CAutoLock cache and logging helpers.
#include <stddef.h>

typedef unsigned char u8;
typedef int s32;

struct CacheState {
    u8 pad00[0x6c];
    s32 m_mode;        // 0x6c
};

struct CacheBucket {
    u8 pad00[0x80];
    u8 m_cs80[0x28];   // 0x80
};

struct StrRef {
    u8 pad00[0x08];
    long long m_off;   // 0x08
};

extern "C" {
    extern void (__fastcall* EnterCriticalSection_imp)(void* cs); // 0x1412969c0
    extern void (__fastcall* LeaveCriticalSection_imp)(void* cs); // 0x1412969b0

    extern CacheState* g_pSt_14172dab8;    // 0x14172dab8
    extern CacheBucket g_bktA_14d4f3b90;   // 0x14d4f3b90
    extern CacheBucket g_bktB_14d4f3c40;   // 0x14d4f3c40
    extern s32 g_logLevel_141740d64;       // 0x141740d64
    extern const char g_empty_141324120[]; // 0x141324120
    extern u8 g_csLog_15fa75eb8[];         // 0x15fa75eb8
    extern u8 g_logBuf_15fa82b10[];        // 0x15fa82b10

    void* __fastcall sub_140471500(void* bucket, void* arg);               // 0x140471500
    void __fastcall sub_14046edf0(void* buf, const char* s, s32 a, s32 b); // 0x14046edf0
}

struct CAutoLock {
    void* m_cs;
    __forceinline CAutoLock(void* cs) : m_cs(cs) { EnterCriticalSection_imp(m_cs); }
    __forceinline ~CAutoLock() { LeaveCriticalSection_imp(m_cs); }
};

extern "C" {

// @decomp va=0x1401d21d0 size=105 status=cleaned symbol=sub_1401d21d0
void* __fastcall sub_1401d21d0(void* arg) {
    CacheBucket* b = g_pSt_14172dab8->m_mode ? &g_bktB_14d4f3c40 : &g_bktA_14d4f3b90;
    CAutoLock lock(b->m_cs80);
    return sub_140471500(b, arg);
}

// @decomp va=0x140212a20 size=108 status=cleaned symbol=sub_140212a20
void __fastcall sub_140212a20(StrRef* self) {
    if (g_logLevel_141740d64 <= 0)
        return;
    const char* s = self->m_off
        ? (reinterpret_cast<const char*>(&self->m_off) + self->m_off + 8)
        : g_empty_141324120;
    CAutoLock lock(g_csLog_15fa75eb8);
    sub_14046edf0(g_logBuf_15fa82b10, s, 0, -1);
}

} // extern "C"
