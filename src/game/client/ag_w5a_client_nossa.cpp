// @decomp-flags /d2SSAOptimizer- /GA
// Source Engine client entities: material math proxies and weapon ammo color
// proxy compiled without SSA optimization (348-370 B).
#include "tier0/platform.h"
#include <intrin.h>

namespace AgW5aNoSsa
{
struct EHandle
{
    u16 m_Index;
    u16 m_Serial;
};

struct EntInfo
{
    void* m_pEntity;
    s32   m_SerialNumber;
    s32   m_pad0C;
    void* m_pPrev;
    void* m_pNext;
};

struct IMaterialVtbl
{
    u8    m_pad00[0x358];
    s32   (*GetInt)(void* self, u32 varIndex);
    float (*GetFloat)(void* self, u32 varIndex);
    void* m_pad368;
    void  (*GetVec2)(void* self, u32 varIndex, float* out);
    void  (*GetVec3)(void* self, u32 varIndex, float* out);
    void  (*GetVec4)(void* self, u32 varIndex, float* out);
};

struct IMaterial
{
    IMaterialVtbl* vtbl;
};

struct CMaterialProxy
{
    void*      vtbl;
    IMaterial* m_pMaterial;        // +0x08
    u8         m_pad10[0x08];
    s32        m_nResultComponent; // +0x18
    u8         m_pad1C[0x04];
    u16        m_nSrcVar1;         // +0x20
    u16        m_nSrcVar2;         // +0x22
    s32        m_nSrcType1;        // +0x24
    s32        m_nSrcType2;        // +0x28
};

struct WeaponEnt
{
    u8  m_pad00[0x1338];
    s32 m_nClip1338;    // +0x1338
    u8  m_pad133C[0x1B58 - 0x133C];
    s32 m_nMaxClip1B58; // +0x1B58
};

struct PlayerEnt
{
    u8  m_pad00[0x16F4];
    u32 m_hActiveWeapon; // +0x16F4
};
} // namespace AgW5aNoSsa

using namespace AgW5aNoSsa;

extern "C"
{
    extern EntInfo g_EntityList_141f33f58[];
    extern EHandle g_LocalPlayerHandle_14172e9cc;

    extern void SetFloatResult_1406e7a50(CMaterialProxy* self, float value);
    extern void SetVecResult_1406e7c30(void* self, float x, float y, float z, float w);
    extern s32  IsAltAmmoWeapon_140a5a6a0(void* wep);
    extern s32  GetAltAmmoCount_140a5a830(void* wep);
}

static DECOMP_FORCEINLINE void ReadOperand(IMaterial* mat, u32 varIndex, s32 type, float (&out)[4])
{
    switch (type)
    {
    case 0:
    {
        float v = static_cast<float>(mat->vtbl->GetInt(mat, varIndex));
        _mm_storeu_ps(out, _mm_set1_ps(v));
        break;
    }
    case 1:
    {
        float v = mat->vtbl->GetFloat(mat, varIndex);
        _mm_storeu_ps(out, _mm_set1_ps(v));
        break;
    }
    case 2:
        mat->vtbl->GetVec2(mat, varIndex, out);
        out[2] = 0.0f;
        out[3] = 0.0f;
        break;
    case 3:
        mat->vtbl->GetVec3(mat, varIndex, out);
        out[3] = 0.0f;
        break;
    case 4:
        mat->vtbl->GetVec4(mat, varIndex, out);
        break;
    }
}

static DECOMP_FORCEINLINE void* GetEntByHandle(const u32& h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    EntInfo* info = &g_EntityList_141f33f58[h & 0xFFFFu];
    return (info->m_SerialNumber == static_cast<s32>(h >> 16)) ? info->m_pEntity : nullptr;
}

static DECOMP_FORCEINLINE void* GetLocalPlayer()
{
    u32 h = *reinterpret_cast<u32*>(&g_LocalPlayerHandle_14172e9cc);
    if (h == 0xFFFFFFFFu)
        return nullptr;
    EntInfo* info = &g_EntityList_141f33f58[h & 0xFFFFu];
    if (info->m_SerialNumber != static_cast<s32>(g_LocalPlayerHandle_14172e9cc.m_Serial))
        return nullptr;
    return info->m_pEntity;
}

// @decomp va=0x140707300 symbol=AddProxy_OnBind_140707300 status=cleaned name=CAddProxy::OnBind subsys=client_entities
extern "C" DECOMP_NOINLINE void AddProxy_OnBind_140707300(CMaterialProxy* self)
{
    float lhs[4];
    float rhs[4];
    ReadOperand(self->m_pMaterial, self->m_nSrcVar1, self->m_nSrcType1, lhs);
    ReadOperand(self->m_pMaterial, self->m_nSrcVar2, self->m_nSrcType2, rhs);
    for (int i = 0; i < 4; ++i)
        lhs[i] += rhs[i];
    if (self->m_nResultComponent >= 0)
        SetFloatResult_1406e7a50(self, lhs[0]);
    else
        SetVecResult_1406e7c30(self, lhs[0], lhs[1], lhs[2], lhs[3]);
}

// @decomp va=0x1407076f0 symbol=MultiplyProxy_OnBind_1407076F0 status=cleaned name=CMultiplyProxy::OnBind subsys=client_entities
extern "C" DECOMP_NOINLINE void MultiplyProxy_OnBind_1407076F0(CMaterialProxy* self)
{
    float lhs[4];
    float rhs[4];
    ReadOperand(self->m_pMaterial, self->m_nSrcVar1, self->m_nSrcType1, lhs);
    ReadOperand(self->m_pMaterial, self->m_nSrcVar2, self->m_nSrcType2, rhs);
    for (int i = 0; i < 4; ++i)
        lhs[i] *= rhs[i];
    if (self->m_nResultComponent >= 0)
        SetFloatResult_1406e7a50(self, lhs[0]);
    else
        SetVecResult_1406e7c30(self, lhs[0], lhs[1], lhs[2], lhs[3]);
}

// @decomp va=0x14073c190 symbol=CWeaponAmmoColorProxyC_14073C190 status=cleaned name=sub_14073c190 subsys=client_entities
extern "C" DECOMP_NOINLINE void CWeaponAmmoColorProxyC_14073C190(void* self)
{
    PlayerEnt* player = reinterpret_cast<PlayerEnt*>(GetLocalPlayer());
    if (!player)
        return;
    WeaponEnt* wep = reinterpret_cast<WeaponEnt*>(GetEntByHandle(player->m_hActiveWeapon));
    if (wep && wep->m_nMaxClip1B58 > 0)
    {
        u32 ammo = !IsAltAmmoWeapon_140a5a6a0(wep) ? static_cast<u32>(wep->m_nClip1338) : static_cast<u32>(GetAltAmmoCount_140a5a830(wep));
        s32 maxClip = (wep->m_nMaxClip1B58 <= 0) ? 0 : wep->m_nMaxClip1B58;
        if (ammo <= static_cast<u32>(maxClip))
            SetVecResult_1406e7c30(self, 1.0f, 0.29f, 0.26f, 0.0f);
        else if (ammo <= static_cast<u32>(maxClip * 3))
            SetVecResult_1406e7c30(self, 1.0f, 0.5f, 0.25f, 0.0f);
        else
            SetVecResult_1406e7c30(self, 0.52f, 0.905f, 1.0f, 0.0f);
        return;
    }
    SetVecResult_1406e7c30(self, 1.0f, 1.0f, 1.0f, 0.0f);
}
