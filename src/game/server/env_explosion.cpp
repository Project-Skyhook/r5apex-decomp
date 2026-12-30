// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

extern "C" s32 PrecacheModelByName_140CFDCC0(const char* name);
extern "C" void SetCollisionType_140B72690(void* phys, s32 type);
extern "C" void EntClearFlag_140B59DB0(void* ent, s32 flag);
extern "C" void SetMovement_140CFA4A0(void* ent, s32 a, s32 b);

// @decomp va=0x140d47300 size=190 symbol=CEnvExplosion_Spawn_140D47300 status=cleaned name=CEnvExplosion::Spawn subsys=server_and_world
extern "C" DECOMP_NOINLINE void CEnvExplosion_Spawn_140D47300(u8* self)
{
    const char* spr = *reinterpret_cast<const char**>(self + 0xb28);
    if (spr)
        *reinterpret_cast<u16*>(self + 0xb30) = static_cast<u16>(PrecacheModelByName_140CFDCC0(spr));
    SetCollisionType_140B72690(self + 0x328, 0);
    EntClearFlag_140B59DB0(self, 0x20);
    SetMovement_140CFA4A0(self, 0, 0);
    float scale = static_cast<float>((*reinterpret_cast<s32*>(self + 0xb10) - 50) * 0.6);
    u32 flags = *reinterpret_cast<u32*>(self + 0x5b4);
    float lo = (flags & 0x200) ? 1.0f : 10.0f;
    float lowerBounded = (lo > scale) ? lo : scale;

    float hi = (flags & 0x400) ? 200.0f : 50.0f;
    float clamped = _mm_cvtss_f32(_mm_min_ss(_mm_set1_ps(hi), _mm_set1_ps(lowerBounded)));
    *reinterpret_cast<s32*>(self + 0xb38) = -1;
    *reinterpret_cast<s32*>(self + 0xb20) = static_cast<s32>(clamped);
}
