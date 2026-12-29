// Source Engine input system and material context helpers.

#include "tier0/platform.h"

extern "C" {
__declspec(dllimport) void AcquireSRWLockExclusive(void* lock);
__declspec(dllimport) void ReleaseSRWLockExclusive(void* lock);

extern void* g_MatSys_3a1510;
extern u8*   g_FrameFlags_3a1510;
}

struct InputSysObj
{
    u8     pad_00[0x1788];
    u8     lock[0x28];
    s32    dx;
    s32    dy;
    double lastTime;
};

struct MatCtxGuard
{
    void* p;
    MatCtxGuard(void* x) : p(x) {}
    ~MatCtxGuard() { reinterpret_cast<void(*)(void*)>((*reinterpret_cast<void***>(p))[0x08 / 8])(p); }
    operator void*() const { return p; }
};

// @decomp va=0x1403a1510 symbol=CInputSystem_vfunc42 status=cleaned name=CInputSystem::vfunc_42 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CInputSystem_vfunc42(InputSysObj* self, s32* outX, s32* outY)
{
    void* ms = g_MatSys_3a1510;
    reinterpret_cast<void(*)(void*)>((*reinterpret_cast<void***>(ms))[0xc8 / 8])(ms);
    AcquireSRWLockExclusive(self->lock);
    *outX = self->dx;
    *outY = self->dy;
    self->dx = 0;
    self->dy = 0;
    ReleaseSRWLockExclusive(self->lock);
    if (*reinterpret_cast<s32*>(g_FrameFlags_3a1510 + 0x6c) != 0)
    {
        MatCtxGuard ctx(reinterpret_cast<void*(*)(void*)>(
            (*reinterpret_cast<void***>(g_MatSys_3a1510))[0x3f0 / 8])(g_MatSys_3a1510));
        reinterpret_cast<void(*)(void*, double)>(
            (*reinterpret_cast<void***>(static_cast<void*>(ctx)))[0x450 / 8])(ctx, self->lastTime);
    }
}
