// Consolidated Source Engine decompilation unit.
#include <stddef.h>

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lock);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lock);

#include "tier0/platform.h"

// --- Merged from engine_ops_19.cpp ---
namespace ag_u0 {
// Engine core CAutoLock cache and logging helpers.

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

struct ClientListEntry {
    u8 m_active;       // 0x00
    u8 pad01[0x03];
    s32 m_id;          // 0x04
};

extern "C" {
    extern void (__fastcall* AcquireSRWLockExclusive_141296960)(void* lock);
    extern void (__fastcall* ReleaseSRWLockExclusive_141296968)(void* lock);
    extern void (__fastcall* EnterCriticalSection_1412969C0)(void* cs);
    extern void (__fastcall* LeaveCriticalSection_1412969B0)(void* cs);

    extern CacheState* g_pSt_14172dab8;    // 0x14172dab8
    extern CacheBucket g_bktA_14d4f3b90;   // 0x14d4f3b90
    extern CacheBucket g_bktB_14d4f3c40;   // 0x14d4f3c40
    extern s32 g_logLevel_141740d64;       // 0x141740d64
    extern const char g_empty_141324120[]; // 0x141324120
    extern u8 g_csLog_15fa75eb8[];         // 0x15fa75eb8
    extern u8 g_logBuf_15fa82b10[];        // 0x15fa82b10
    extern u8 g_srwClient_14c063640[];             // 0x14c063640
    extern s32 g_clientCount_167105c90;           // 0x167105c90
    extern ClientListEntry* g_clients_167105ca0[];// 0x167105ca0
    extern long long g_maxClient_167105c80;       // 0x167105c80

    void* __fastcall sub_140471500(void* bucket, void* arg);               // 0x140471500
    void __fastcall sub_14046edf0(void* buf, const char* s, s32 a, s32 b); // 0x14046edf0
    void __fastcall sub_14031d460(s32 two, s32 id);                        // 0x14031d460
}

struct CAutoLock {
    void* m_cs;
    __forceinline CAutoLock(void* cs) : m_cs(cs) { EnterCriticalSection_1412969C0(m_cs); }
    __forceinline ~CAutoLock() { LeaveCriticalSection_1412969B0(m_cs); }
};

struct CExclusiveLock {
    void* m_lock;
    __forceinline CExclusiveLock(void* cs) : m_lock(cs) { AcquireSRWLockExclusive_141296960(m_lock); }
    __forceinline ~CExclusiveLock() { ReleaseSRWLockExclusive_141296968(m_lock); }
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

// @decomp va=0x1402013b0 size=126 status=cleaned symbol=CEngineClient_vfunc457
void __fastcall CEngineClient_vfunc457(void* /*self*/, s32 id) {
    {
        CExclusiveLock lock(g_srwClient_14c063640);
        long long n = g_clientCount_167105c90;
        if (n > 0) {
            long long i = 0;
            ClientListEntry** p = g_clients_167105ca0;
            for (; i < n; ++i, ++p) {
                ClientListEntry* e = *p;
                if (e->m_active && e->m_id == id) {
                    if (g_maxClient_167105c80 < (long long)id)
                        g_maxClient_167105c80 = (long long)id;
                    break;
                }
            }
        }
    }
    sub_14031d460(2, id);
}

} // extern "C"
} // namespace ag_u0

// --- Merged from engine_ops_2.cpp ---
namespace ag_u1 {
// Engine core: Copy Bink stream frame count under nested SRW locks.

namespace AgNm1EngineCore
{
struct SRWLOCK_EC
{
    void* Ptr;
};

struct BikStream_2aded0
{
    u8 pad0[0x0c];
    s32 frameCount; // +0x0c
};

struct BikObj_2aded0
{
    u8 pad0[0x30];
    BikStream_2aded0* stream; // +0x30
    u8 pad38[0xac];
    s32 cachedFrames;         // +0xe4
    u8 padE8[0x80];
    SRWLOCK_EC lockA;         // +0x168
    u8 pad170[0x20];
    SRWLOCK_EC lockB;         // +0x190
};
} // namespace AgNm1EngineCore

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(AgNm1EngineCore::SRWLOCK_EC* lock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(AgNm1EngineCore::SRWLOCK_EC* lock);

// @decomp va=0x1402aded0 symbol=Bik_SyncFrameCount status=cleaned name=sub_1402aded0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Bik_SyncFrameCount(AgNm1EngineCore::BikObj_2aded0* self)
{
    struct ScopedSRWLock
    {
        AgNm1EngineCore::SRWLOCK_EC* p;
        ScopedSRWLock(AgNm1EngineCore::SRWLOCK_EC* x) : p(x) { EnterCriticalSection(p); }
        ~ScopedSRWLock() { LeaveCriticalSection(p); }
    };
    ScopedSRWLock a(&self->lockA);
    ScopedSRWLock b(&self->lockB);
    self->cachedFrames = self->stream->frameCount;
}
} // namespace ag_u1
