// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <math.h>
#include <intrin.h>

extern "C" void ClientImpulseAlt_1409E5810(u8*);
extern "C" void Server_ClearThinkAndFlag_140FAC1E0(u8*);
extern "C" void ClientImpulse_1409E80C0(u8*, const u8*);
extern "C" void ServerImpulse_140FADFB0(u8*, const u8*);

static __forceinline void ApplyImpulseImpl(
    u8* self, const u8* info, s32 vtblOff, s32 flagOff,
    void (__fastcall* altFn)(u8*), void (__fastcall* mainFn)(u8*, const u8*))
{
    void** vtbl = *reinterpret_cast<void***>(self);
    if (reinterpret_cast<bool (__fastcall*)(u8*)>(vtbl[vtblOff / 8])(self) &&
        (u8(*reinterpret_cast<u32*>(self + flagOff) >> 18) & 1u)) {
        altFn(self);
        return;
    }
    float az = static_cast<float>(fabs(static_cast<double>(*reinterpret_cast<const float*>(info + 0x28))));
    float ay = static_cast<float>(fabs(static_cast<double>(*reinterpret_cast<const float*>(info + 0x24))));
    float ax = static_cast<float>(fabs(static_cast<double>(*reinterpret_cast<const float*>(info + 0x20))));
    float m = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(ax), _mm_set_ss(ay)));
    m = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(m), _mm_set_ss(az)));
    if (!(m <= 0.01f)) {
        mainFn(self, info);
    }
}

// @decomp va=0x1409e7cd0 size=162 status=cleaned subsys=weapons_and_combat symbol=BaseEnt_ApplyImpulseClient_1409E7CD0
extern "C" DECOMP_NOINLINE void BaseEnt_ApplyImpulseClient_1409E7CD0(u8* self, const u8* info) {
    ApplyImpulseImpl(self, info, 0x530, 0x394, ClientImpulseAlt_1409E5810, ClientImpulse_1409E80C0);
}

// @decomp va=0x140fadba0 size=162 status=cleaned subsys=weapons_and_combat symbol=BaseEnt_ApplyImpulseServer_140FADBA0
extern "C" DECOMP_NOINLINE void BaseEnt_ApplyImpulseServer_140FADBA0(u8* self, const u8* info) {
    ApplyImpulseImpl(self, info, 0x378, 0xd8, Server_ClearThinkAndFlag_140FAC1E0, ServerImpulse_140FADFB0);
}
