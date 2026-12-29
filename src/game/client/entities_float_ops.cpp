// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entity float helpers: view timers, deadlines, durations, and threshold updates.
// ---------------------------------------------------------------------------

extern u8* g_ClientGlobals_14171F448;

extern "C" void ClientMarkChanged_1407D7E40(u8*, int);

extern "C" void ClientUpdate_14068FA70(void*, void*, float);

extern "C" void ClientUpdate_1406C22C0(u8*, float, float);

extern "C" void ClientUpdate_1406E2AE0(u8*);

extern "C" void SetMaterialTime_1406E7A50(void*, float);

extern u32 g_FloatOffset_142386028;

extern u32 g_FloatOffset_142386370;

extern "C" void ScriptMoverUpdate_14088F030(u8*, float);

extern "C" void ClientRefresh_1407F12F0(u8*);

// @decomp va=0x1405d4020 symbol=StartViewTimer_1405D4020 status=cleaned name=CViewRender::vfunc_13 subsys=client_entities
extern "C" DECOMP_NOINLINE void StartViewTimer_1405D4020(u8* self)
{
    const double now = *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x10);
    self[0x19C] = 1;
    *reinterpret_cast<u32*>(self + 0x198) = 0;
    *reinterpret_cast<double*>(self + 0x1A8) = now;
}

// @decomp va=0x1405fad00 symbol=UpdateChangedFloat_1405FAD00 status=cleaned name=UpdateChangedFloat subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateChangedFloat_1405FAD00(u8* self, float value)
{
    float& field = *reinterpret_cast<float*>(self + 0xF0C);
    if (field != value)
    {
        field = value;
        ClientMarkChanged_1407D7E40(self, 0x10);
    }
}

// @decomp va=0x140619db0 symbol=SetClientDeadline_140619DB0 status=cleaned name=SetClientDeadline subsys=client_entities
extern "C" DECOMP_NOINLINE void SetClientDeadline_140619DB0(u8* self, float delay)
{
    *reinterpret_cast<float*>(self + 0x2E8) = delay + *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x10);
}

// @decomp va=0x140619de0 symbol=SetClientDuration_140619DE0 status=cleaned name=SetClientDuration subsys=client_entities
extern "C" DECOMP_NOINLINE void SetClientDuration_140619DE0(u8* self, float value)
{
    *reinterpret_cast<float*>(self + 0x2FC) = value < 0.0f ? 10000.0f : value;
}

// @decomp va=0x140633660 symbol=SetFloatPair_140633660 status=cleaned name=SetFloatPair subsys=client_entities
extern "C" DECOMP_NOINLINE void SetFloatPair_140633660(u8* self, float x, float y)
{
    *reinterpret_cast<float*>(self + 0xA24) = x;
    *reinterpret_cast<float*>(self + 0xA28) = y;
}

// @decomp va=0x140678870 symbol=CompareClientFloat_140678870 status=cleaned name=CompareClientFloat subsys=client_entities
extern "C" DECOMP_NOINLINE bool CompareClientFloat_140678870(const u8* lhs, const u8* rhs)
{
    return *reinterpret_cast<const float*>(rhs + 0x8C) > *reinterpret_cast<const float*>(lhs + 0x8C);
}

// @decomp va=0x1406825b0 symbol=ForwardClientFloat_1406825B0 status=cleaned name=ForwardClientFloat subsys=client_entities
extern "C" DECOMP_NOINLINE void ForwardClientFloat_1406825B0(void*, void* object, void* arg, float value)
{
    ClientUpdate_14068FA70(object, arg, value);
}

// @decomp va=0x14068f8d0 symbol=SetNonnegativeFloat_14068F8D0 status=cleaned name=SetNonnegativeFloat subsys=client_entities
extern "C" DECOMP_NOINLINE void SetNonnegativeFloat_14068F8D0(u8* self, float value)
{
    *reinterpret_cast<float*>(self + 0xAA0) = (value > 0.0f ? value : 0.0f);
}

// @decomp va=0x14069c400 symbol=LinearInterpolate_14069C400 status=cleaned name=C_NPC_SentryTurret::vfunc_6 subsys=client_entities
extern "C" DECOMP_NOINLINE float LinearInterpolate_14069C400(float base, float delta, float elapsed, float duration)
{
    return (elapsed / duration) * delta + base;
}

// @decomp va=0x1406b5ae0 symbol=CubicInterpolate_1406B5AE0 status=cleaned name=C_NPC_SentryTurret::vfunc_13 subsys=client_entities
extern "C" DECOMP_NOINLINE float CubicInterpolate_1406B5AE0(float base, float delta, float elapsed, float duration)
{
    const float t = elapsed / duration;
    return t * t * t * delta + base;
}

// @decomp va=0x1406c2440 symbol=ApplyFloatPair_1406C2440 status=cleaned name=ApplyFloatPair subsys=client_entities
extern "C" DECOMP_NOINLINE void ApplyFloatPair_1406C2440(u8* self)
{
    ClientUpdate_1406C22C0(self, *reinterpret_cast<float*>(self + 0x60), *reinterpret_cast<float*>(self + 0x5C));
}

// @decomp va=0x1406d72e0 symbol=SetFloatAndFlag_1406D72E0 status=cleaned name=SetFloatAndFlag subsys=client_entities
extern "C" DECOMP_NOINLINE void SetFloatAndFlag_1406D72E0(u8* self, float value)
{
    *reinterpret_cast<float*>(self + 0xAB8) = value;
    self[0xAE0] = 1;
}

// @decomp va=0x1406ddfe0 symbol=CopyVectorField_1406DDFE0 status=cleaned name=CopyVectorField_1406DDFE0 subsys=client_entities
extern "C" DECOMP_NOINLINE float* CopyVectorField_1406DDFE0(const u8* self, float* out)
{
    const u32 z = *reinterpret_cast<const u32*>(self + 0xA0C);
    _mm_store_sd(reinterpret_cast<double*>(out), _mm_load_sd(reinterpret_cast<const double*>(self + 0xA04)));
    *reinterpret_cast<u32*>(out + 2) = z;
    return out;
}

// @decomp va=0x1406e45f0 symbol=UpdateFloatPair_1406E45F0 status=cleaned name=UpdateFloatPair subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateFloatPair_1406E45F0(u8* self, float a, float b)
{
    *reinterpret_cast<float*>(self + 0xA00) = a;
    *reinterpret_cast<float*>(self + 0xA04) = b;
    ClientUpdate_1406E2AE0(self);
}

// @decomp va=0x140720d90 symbol=SetAnglesInTurns_140720D90 status=cleaned name=SetAnglesInTurns subsys=client_entities
extern "C" DECOMP_NOINLINE void SetAnglesInTurns_140720D90(u8* self, float x, float y, float z)
{
    float* turns = reinterpret_cast<float*>(self + 0x34);
    turns[0] = x * (1.0f / 360.0f);
    turns[1] = y * (1.0f / 360.0f);
    turns[2] = z * (1.0f / 360.0f);
}

// @decomp va=0x140736de0 symbol=UpdateEmitterFloat_140736DE0 status=cleaned name=CSimpleEmitter::vfunc_15 subsys=client_entities
extern "C" DECOMP_NOINLINE float UpdateEmitterFloat_140736DE0(void*, u8* particle, float dt)
{
    float& value = *reinterpret_cast<float*>(particle + 0x34);
    value += dt * *reinterpret_cast<float*>(particle + 0x48);
    return value;
}

// @decomp va=0x140747840 symbol=UpdateTimeMaterialProxy_140747840 status=cleaned name=CTimeMaterialProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateTimeMaterialProxy_140747840(void* self)
{
    SetMaterialTime_1406E7A50(self, *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x10));
}

// @decomp va=0x14083f8f0 symbol=CopyVectorField_14083F8F0 status=cleaned name=C_ParticleSystemQuery::vfunc_26 subsys=client_entities
extern "C" DECOMP_NOINLINE float* CopyVectorField_14083F8F0(const u8* self, float* out)
{
    const u32 z = *reinterpret_cast<const u32*>(self + 0xDC);
    _mm_store_sd(reinterpret_cast<double*>(out), _mm_load_sd(reinterpret_cast<const double*>(self + 0xD4)));
    *reinterpret_cast<u32*>(out + 2) = z;
    return out;
}

// @decomp va=0x14083f910 symbol=CopyVectorField_14083F910 status=cleaned name=C_ParticleSystemQuery::vfunc_25 subsys=client_entities
extern "C" DECOMP_NOINLINE float* CopyVectorField_14083F910(const u8* self, float* out)
{
    const u32 z = *reinterpret_cast<const u32*>(self + 0xA0);
    _mm_store_sd(reinterpret_cast<double*>(out), _mm_load_sd(reinterpret_cast<const double*>(self + 0x98)));
    *reinterpret_cast<u32*>(out + 2) = z;
    return out;
}

// @decomp va=0x140856490 symbol=GetIndexedFloat_140856490 status=cleaned name=GetIndexedFloat_140856490 subsys=client_entities
extern "C" DECOMP_NOINLINE float GetIndexedFloat_140856490(const u8* self)
{
    const u8* data = *reinterpret_cast<const u8* const*>(self + 0x2240);
    return *reinterpret_cast<const float*>(data + g_FloatOffset_142386028);
}

// @decomp va=0x1408564b0 symbol=GetIndexedFloat_1408564B0 status=cleaned name=GetIndexedFloat_1408564B0 subsys=client_entities
extern "C" DECOMP_NOINLINE float GetIndexedFloat_1408564B0(const u8* self)
{
    const u8* data = *reinterpret_cast<const u8* const*>(self + 0x2240);
    return *reinterpret_cast<const float*>(data + g_FloatOffset_142386370);
}

// @decomp va=0x140856e30 symbol=CopyVectorField_140856E30 status=cleaned name=C_Player::vfunc_202 subsys=client_entities
extern "C" DECOMP_NOINLINE float* CopyVectorField_140856E30(const u8* self, float* out)
{
    const u32 z = *reinterpret_cast<const u32*>(self + 0x2190);
    _mm_store_sd(reinterpret_cast<double*>(out), _mm_load_sd(reinterpret_cast<const double*>(self + 0x2188)));
    *reinterpret_cast<u32*>(out + 2) = z;
    return out;
}

// @decomp va=0x140868900 symbol=CopyVectorField_140868900 status=cleaned name=CopyVectorField_140868900 subsys=client_entities
extern "C" DECOMP_NOINLINE float* CopyVectorField_140868900(const u8* self, float* out)
{
    const u32 z = *reinterpret_cast<const u32*>(self + 0x3B04);
    _mm_store_sd(reinterpret_cast<double*>(out), _mm_load_sd(reinterpret_cast<const double*>(self + 0x3AFC)));
    *reinterpret_cast<u32*>(out + 2) = z;
    return out;
}

// @decomp va=0x140871090 symbol=CopyVectorField_140871090 status=cleaned name=CopyVectorField_140871090 subsys=client_entities
extern "C" DECOMP_NOINLINE float* CopyVectorField_140871090(const u8* self, float* out)
{
    const u32 z = *reinterpret_cast<const u32*>(self + 0x40CC);
    _mm_store_sd(reinterpret_cast<double*>(out), _mm_load_sd(reinterpret_cast<const double*>(self + 0x40C4)));
    *reinterpret_cast<u32*>(out + 2) = z;
    return out;
}

// @decomp va=0x1408713b0 symbol=GetActiveFloat_1408713B0 status=cleaned name=GetActiveFloat_1408713B0 subsys=client_entities
extern "C" DECOMP_NOINLINE float GetActiveFloat_1408713B0(const u8* self)
{
    return self[0x3214] ? *reinterpret_cast<const float*>(self + 0x323C)
                         : *reinterpret_cast<const float*>(self + 0x322C);
}

// @decomp va=0x1408713d0 symbol=GetActiveFloat_1408713D0 status=cleaned name=GetActiveFloat_1408713D0 subsys=client_entities
extern "C" DECOMP_NOINLINE float GetActiveFloat_1408713D0(const u8* self)
{
    return self[0x3214] ? *reinterpret_cast<const float*>(self + 0x3240)
                         : *reinterpret_cast<const float*>(self + 0x3230);
}

// @decomp va=0x14087ac40 symbol=GetFloatConstant_14087AC40 status=cleaned name=GetFloatConstant subsys=client_entities
extern "C" DECOMP_NOINLINE float GetFloatConstant_14087AC40()
{
    return 60.0f;
}

// @decomp va=0x140883da0 symbol=CompareFloats_140883DA0 status=cleaned name=CompareFloats subsys=client_entities
extern "C" DECOMP_NOINLINE int CompareFloats_140883DA0(const float* a, const float* b)
{
    return *b > *a ? -1 : 1;
}

// @decomp va=0x140886ae0 symbol=GetScriptFloat_140886AE0 status=cleaned name=C_ScriptNetData_SNDC_PLAYER_EXCLUSIVE::vfunc_236 subsys=client_entities
extern "C" DECOMP_NOINLINE float GetScriptFloat_140886AE0(const u8* self, int index)
{
    return reinterpret_cast<const float*>(self + 0xCB0)[index];
}

// @decomp va=0x140887110 symbol=GetScriptFloat_140887110 status=cleaned name=C_ScriptNetData_SNDC_PLAYER_GLOBAL::vfunc_236 subsys=client_entities
extern "C" DECOMP_NOINLINE float GetScriptFloat_140887110(const u8* self, int index)
{
    return reinterpret_cast<const float*>(self + 0xCB8)[index];
}

// @decomp va=0x140887da0 symbol=GetScriptFloat_140887DA0 status=cleaned name=C_ScriptNetData_SNDC_TITAN_SOUL::vfunc_236 subsys=client_entities
extern "C" DECOMP_NOINLINE float GetScriptFloat_140887DA0(const u8* self, int index)
{
    return reinterpret_cast<const float*>(self + 0xC70)[index];
}

// @decomp va=0x140888430 symbol=GetScriptFloat_140888430 status=cleaned name=C_ScriptNetData_SNDC_DEATH_BOX::vfunc_236 subsys=client_entities
extern "C" DECOMP_NOINLINE float GetScriptFloat_140888430(const u8* self, int index)
{
    return reinterpret_cast<const float*>(self + 0xC68)[index];
}

// @decomp va=0x14088e8c0 symbol=UpdateScriptMoverTime_14088E8C0 status=cleaned name=C_ScriptMover::vfunc_2 subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateScriptMoverTime_14088E8C0(u8* self)
{
    ScriptMoverUpdate_14088F030(self - 0x20, *reinterpret_cast<float*>(g_ClientGlobals_14171F448 + 0x10));
}

// @decomp va=0x14089a5f0 symbol=ApplyChangedFloat_14089A5F0 status=cleaned name=ApplyChangedFloat subsys=client_entities
extern "C" DECOMP_NOINLINE void ApplyChangedFloat_14089A5F0(const u8* source, u8* self)
{
    const float value = *reinterpret_cast<const float*>(source + 0x20);
    float& field = *reinterpret_cast<float*>(self + 0xA38);
    if (value != field)
    {
        field = value;
        ClientRefresh_1407F12F0(self + 0x458);
    }
}

// @decomp va=0x1408b0c50 symbol=CopyVectorField_1408B0C50 status=cleaned name=CopyVectorField_1408B0C50 subsys=client_entities
extern "C" DECOMP_NOINLINE float* CopyVectorField_1408B0C50(const u8* self, float* out)
{
    const u32 z = *reinterpret_cast<const u32*>(self + 0x1340);
    _mm_store_sd(reinterpret_cast<double*>(out), _mm_load_sd(reinterpret_cast<const double*>(self + 0x1338)));
    *reinterpret_cast<u32*>(out + 2) = z;
    return out;
}

// @decomp va=0x1408e4290 symbol=InitFloat_1408E4290 status=cleaned name=InitFloat subsys=client_entities
extern "C" DECOMP_NOINLINE float* InitFloat_1408E4290(float* out, float value)
{
    *out = value;
    return out;
}

// @decomp va=0x1409051d0 symbol=GetClientRatio_1409051D0 status=cleaned name=GetClientRatio subsys=client_entities
extern "C" DECOMP_NOINLINE float GetClientRatio_1409051D0(const u8* self)
{
    const float denom = static_cast<float>(*reinterpret_cast<const int*>(self + 0x510));
    return denom > 0.0f ? static_cast<float>(*reinterpret_cast<const int*>(self + 0x3E0)) / denom : 0.0f;
}
