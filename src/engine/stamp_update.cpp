#include "tier0/platform.h"

namespace
{
struct StampObj {
    u8 pad00[0x10];
    u64 m_key;         // 0x10
    u64 m_gen;         // 0x18
    u8 pad20[0x20];
    u8 m_cs40[0x28];   // 0x40
};

struct StampPair {
    u64 m_key;         // 0x00
    u64 m_gen;         // 0x08
};

extern "C" __declspec(dllimport) void EnterCriticalSection(void*);

extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);

struct CAutoLock {
    void* m_cs;
    __forceinline CAutoLock(void* cs) : m_cs(cs) { EnterCriticalSection(m_cs); }
    __forceinline ~CAutoLock() { LeaveCriticalSection(m_cs); }
};
}

// @decomp va=0x1402694d0 size=117 status=cleaned symbol=UpdateStamp_1402694D0 subsys=engine_core
extern "C" void __fastcall UpdateStamp_1402694D0(StampObj* self, u64 key, const StampPair* expected) {
    u64 nextGen = expected->m_gen + 1;
    CAutoLock lock(self->m_cs40);
    if ((self->m_key - expected->m_key) == 0 && (self->m_gen - expected->m_gen) == 0) {
        self->m_key = key;
        self->m_gen = nextGen;
    }
}
