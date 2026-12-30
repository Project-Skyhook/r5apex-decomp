#include <intrin.h>
// @decomp-ltcg
// Wait for particle texture jobs before uploading the current frame.

#include "tier0/platform.h"
#include <cstring>

struct JobDesc
{
    u16 count;       // +0x00
    u16 width;       // +0x02
    u16 height;      // +0x04
    u8  format;      // +0x06
    u8  pad07;
    s32 handle;      // +0x08
    u32 pad0c;
    u8  data[1];     // +0x10
};

extern "C" {
extern s32   g_LastJobTexHandle_1694b44f0;
extern s32   g_JobTexHandles_1694b4540[][2];
extern void* g_pEngineClient_14d40b378;
extern void* g_pMatSystem_14d40b320;

void __fastcall sub_140af4650(void* a, void* b, void* c, void* d, s32 e);
void __fastcall sub_140af4a80();
bool __fastcall JT_HelpWithJobTypes_14045BAC0(void* fn, void* job, s64 timeout, s32 flags);
void __fastcall JT_HelpWithJobTypesOrSleep_14045A1D0(void* fn, void* job, s64 timeout, s32 flags, void* p, bool wake);
}

// @decomp va=0x140af4990 symbol=Particle_FinalizeJobTexture status=cleaned name=sub_140af4990 subsys=particles
extern "C" DECOMP_NOINLINE void Particle_FinalizeJobTexture(void* a, void* b, void* c, void* d, s32 e, JobDesc* job)
{
    sub_140af4650(a, b, c, d, e);
    if (job->handle != -1)
    {
        g_LastJobTexHandle_1694b44f0 = job->handle;
        return;
    }
    if (job->count > 0 && !JT_HelpWithJobTypes_14045BAC0(reinterpret_cast<void*>(&sub_140af4a80), job, -1, 0))
        JT_HelpWithJobTypesOrSleep_14045A1D0(reinterpret_cast<void*>(&sub_140af4a80), job, -1, 0, nullptr, true);

    s32 frame = reinterpret_cast<s32(*)(void*)>((*reinterpret_cast<void***>(g_pEngineClient_14d40b378))[0x250 / 8])(g_pEngineClient_14d40b378) & 1;
    job->handle = g_JobTexHandles_1694b4540[job->format][frame];
    void* ctx = reinterpret_cast<void*(*)(void*)>((*reinterpret_cast<void***>(g_pMatSystem_14d40b320))[0x3f0 / 8])(g_pMatSystem_14d40b320);
    s32 h = job->height;
    s32 w = job->width;
    ctx = reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(ctx))));
    reinterpret_cast<void(*)(void*, s32, void*, s32)>((*reinterpret_cast<void***>(ctx))[0x350 / 8])(
        ctx, job->handle, job->data, w * h);
    g_LastJobTexHandle_1694b44f0 = job->handle;
    reinterpret_cast<void(*)(void*)>((*reinterpret_cast<void***>(ctx))[0x08 / 8])(ctx);
}
