// @decomp-ltcg
// Core HUD element, cockpit screen light, and remote script registration routines.

#include <intrin.h>
#include <stdint.h>
#include "tier0/platform.h"

namespace AgW5cHudCore {

class IMemAlloc {
public:
    virtual void* AllocDebug(size_t size, const char* file, s32 line) = 0; // +0x00
    virtual void* Alloc(size_t size) = 0;                                  // +0x08
};

class HudRefObj {
public:
    virtual void Destroy(s32 flags) = 0; // +0x00
    u32 m_nRefCount;                     // +0x08
};

class ScreenLightOwner {
public:
    virtual void v000() = 0; virtual void v008() = 0; virtual void v010() = 0; virtual void v018() = 0;
    virtual void v020() = 0; virtual void v028() = 0; virtual void v030() = 0; virtual void v038() = 0;
    virtual void v040() = 0; virtual void v048() = 0; virtual void v050() = 0; virtual void v058() = 0;
    virtual void v060() = 0; virtual void v068() = 0; virtual void v070() = 0; virtual void v078() = 0;
    virtual void v080() = 0; virtual void v088() = 0; virtual void v090() = 0; virtual void v098() = 0;
    virtual void v0A0() = 0; virtual void v0A8() = 0; virtual void v0B0() = 0; virtual void v0B8() = 0;
    virtual void v0C0() = 0; virtual void v0C8() = 0; virtual void v0D0() = 0; virtual void v0D8() = 0;
    virtual void v0E0() = 0; virtual void v0E8() = 0; virtual void v0F0() = 0; virtual void v0F8() = 0;
    virtual void v100() = 0; virtual void v108() = 0; virtual void v110() = 0; virtual void v118() = 0;
    virtual void v120() = 0; virtual void v128() = 0; virtual void v130() = 0; virtual void v138() = 0;
    virtual void v140() = 0; virtual void v148() = 0; virtual void v150() = 0; virtual void v158() = 0;
    virtual void v160() = 0; virtual void v168() = 0; virtual void v170() = 0; virtual void v178() = 0;
    virtual void v180() = 0; virtual void v188() = 0; virtual void v190() = 0; virtual void v198() = 0;
    virtual void v1A0() = 0; virtual void v1A8() = 0; virtual void v1B0() = 0; virtual void v1B8() = 0;
    virtual void v1C0() = 0; virtual void v1C8() = 0; virtual void v1D0() = 0; virtual void v1D8() = 0;
    virtual void v1E0() = 0; virtual void v1E8() = 0; virtual void v1F0() = 0; virtual void v1F8() = 0;
    virtual void v200() = 0; virtual void v208() = 0; virtual void v210() = 0; virtual void v218() = 0;
    virtual void v220() = 0; virtual void v228() = 0; virtual void v230() = 0; virtual void v238() = 0;
    virtual void v240() = 0; virtual void v248() = 0; virtual void v250() = 0; virtual void v258() = 0;
    virtual void v260() = 0; virtual void v268() = 0; virtual void v270() = 0; virtual void v278() = 0;
    virtual void v280() = 0; virtual void v288() = 0; virtual void v290() = 0; virtual void v298() = 0;
    virtual void v2A0() = 0; virtual void v2A8() = 0; virtual void v2B0() = 0; virtual void v2B8() = 0;
    virtual void v2C0() = 0; virtual void v2C8() = 0; virtual void v2D0() = 0; virtual void v2D8() = 0;
    virtual void v2E0() = 0; virtual void v2E8() = 0; virtual void v2F0() = 0; virtual void v2F8() = 0;
    virtual void v300() = 0; virtual void v308() = 0; virtual void v310() = 0; virtual void v318() = 0;
    virtual void v320() = 0; virtual void v328() = 0; virtual void v330() = 0; virtual void v338() = 0;
    virtual void v340() = 0; virtual void v348() = 0; virtual void v350() = 0; virtual void v358() = 0;
    virtual void v360() = 0; virtual void v368() = 0; virtual void v370() = 0; virtual void v378() = 0;
    virtual void v380() = 0; virtual void v388() = 0; virtual void v390() = 0; virtual void v398() = 0;
    virtual void v3A0() = 0; virtual void v3A8() = 0; virtual void v3B0() = 0; virtual void v3B8() = 0;
    virtual void SetScreenLightPos(u16 handle, const float* pos) = 0; // +0x3C0
};

struct ScreenLightObj {
    u8 pad_00[0x0A];
    u16 m_lightHandles[4];      // +0x0A
    u8 pad_12[0x0E];
    ScreenLightOwner* m_pOwner; // +0x20
};

struct SimpleObj {
    void* vtable;
    u64 m_u08;
    u64 m_u10;
    u64 m_u18;
};

extern IMemAlloc* g_pMemAlloc;
extern void* g_SimpleObjVTable;
extern void* g_pSoundQueueCtx;
extern u64 g_nSoundQueueIdx;
extern u32 g_SoundQueueIds[8];

extern "C" {
IMemAlloc* CreateGlobalMemAlloc();
void ClientWarning(const char* fmt, ...);
void RemoteFunctionCall();
void RemoteUntypedFunctionCall();
void RemoteFunctionCallsChecksum();
__declspec(dllimport) s32 __stdcall SoundQueueCheck(void* ctx, u32 id);
__declspec(dllimport) u32 __stdcall SoundQueueAlloc(void* ctx);
__declspec(dllimport) void __stdcall Sleep(u32 ms);
}

static volatile u32 g_remoteSink;

static DECOMP_NOINLINE void Stub_Hud_RegisterRemote(void* reg, const char* name, void* fn) {
    g_remoteSink ^= static_cast<u32>(reinterpret_cast<uintptr_t>(fn));
    *reinterpret_cast<const char**>(reg) = name;
}

static inline IMemAlloc* EnsureMemAlloc() {
    IMemAlloc* alloc = g_pMemAlloc;
    if (!alloc) {
        alloc = CreateGlobalMemAlloc();
        g_pMemAlloc = alloc;
    }
    return alloc;
}

} // namespace AgW5cHudCore

using namespace AgW5cHudCore;

extern "C" __declspec(dllexport) void Keep_Hud_RegisterRemote_ag5c(void* r, const char* n, void* f) {
    Stub_Hud_RegisterRemote(r, n, f);
}

// @decomp va=0x140968110 size=18 status=cleaned symbol=CockpitScreenRegenerator__vfunc_2
extern "C" DECOMP_NOINLINE void CockpitScreenRegenerator__vfunc_2(HudRefObj* self) {
    if (--self->m_nRefCount == 0)
        self->Destroy(1);
}

// @decomp va=0x14097a430 size=65 status=cleaned symbol=CHudScriptElements__RegisterRemoteCalls
extern "C" DECOMP_NOINLINE void CHudScriptElements__RegisterRemoteCalls(void* reg) {
    Stub_Hud_RegisterRemote(reg, "RemoteFunctionCall", reinterpret_cast<void*>(RemoteFunctionCall));
    Stub_Hud_RegisterRemote(reg, "RemoteUntypedFunctionCall", reinterpret_cast<void*>(RemoteUntypedFunctionCall));
    Stub_Hud_RegisterRemote(reg, "RemoteFunctionCallsChecksum", reinterpret_cast<void*>(RemoteFunctionCallsChecksum));
}

// @decomp va=0x1409695f0 size=74 status=cleaned symbol=SetScreenLightPosition
extern "C" DECOMP_NOINLINE void SetScreenLightPosition(ScreenLightObj* self, s32 lightIndex, float x, float y) {
    if (lightIndex < 0 || lightIndex > 3) {
        ClientWarning("SetScreenLightPosition called with invalid lightIndex %d\n", lightIndex);
        return;
    }
    float pos[2] = { x, y };
    self->m_pOwner->SetScreenLightPos(self->m_lightHandles[lightIndex], pos);
}

// @decomp va=0x140968d30 size=88 status=cleaned symbol=Hud_AllocSimpleObj
extern "C" DECOMP_NOINLINE SimpleObj* Hud_AllocSimpleObj() {
    SimpleObj* obj = static_cast<SimpleObj*>(EnsureMemAlloc()->Alloc(sizeof(SimpleObj)));
    return obj ? (obj->vtable = &g_SimpleObjVTable, obj->m_u08 = 0, obj->m_u10 = 0, obj->m_u18 = 0, obj) : nullptr;
}

// @decomp va=0x1409524d0 size=122 status=cleaned symbol=SoundQueue_Enqueue
extern "C" DECOMP_NOINLINE void SoundQueue_Enqueue() {
    u32* slot = &g_SoundQueueIds[g_nSoundQueueIdx & 7];
    if (g_nSoundQueueIdx >= 8) {
        while (!SoundQueueCheck(g_pSoundQueueCtx, *slot))
            Sleep(10);
    }
    u32 id = SoundQueueAlloc(g_pSoundQueueCtx);
    *slot = id;
    _ReadWriteBarrier();
    g_nSoundQueueIdx++;
}
