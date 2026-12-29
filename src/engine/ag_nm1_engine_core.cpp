// Engine core: Copy Bink stream frame count under nested SRW locks.
#include "tier0/platform.h"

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
        ScopedSRWLock(AgNm1EngineCore::SRWLOCK_EC* x) : p(x) { AcquireSRWLockExclusive(p); }
        ~ScopedSRWLock() { ReleaseSRWLockExclusive(p); }
    };
    ScopedSRWLock a(&self->lockA);
    ScopedSRWLock b(&self->lockB);
    self->cachedFrames = self->stream->frameCount;
}
