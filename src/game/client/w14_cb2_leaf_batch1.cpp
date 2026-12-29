#include "tier0/platform.h"
#include <xmmintrin.h>

extern "C"
{
    float GetRadius_1408AF9E0(float val);

    extern u8*   g_pLocalRef_168160A78;
    extern u8*   g_pCvar_14171F448;
    extern float g_vecOrigin_167215060[3];
}

namespace ClientRadiusAndMatrix
{

struct Vec3 { float x, y, z; };

// @decomp va=0x1408afa70 symbol=?DistFromRadius@ClientRadiusAndMatrix@@YAMPEBM@Z status=cleaned name=DistFromRadius subsys=client_entities
DECOMP_NOINLINE float DistFromRadius(const float* pos)
{
    u8* p = g_pLocalRef_168160A78;
    float dx = pos[0] - *(float*)(p + 0xa44);
    float dy = pos[1] - *(float*)(p + 0xa48);
    float d = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(dy * dy + dx * dx)));
    return GetRadius_1408AF9E0(*(float*)(g_pCvar_14171F448 + 0x28)) - d;
}

struct HasOrigin
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual const float* GetAbsOrigin() = 0;
};

// @decomp va=0x140905f90 symbol=?EntDistFromRadius@ClientRadiusAndMatrix@@YAMPEAUHasOrigin@1@@Z status=cleaned name=EntDistFromRadius subsys=client_entities
DECOMP_NOINLINE float EntDistFromRadius(HasOrigin* ent)
{
    const float* pos = ent->GetAbsOrigin();
    u8* p = g_pLocalRef_168160A78;
    float dx = pos[0] - *(float*)(p + 0xa44);
    float dy = pos[1] - *(float*)(p + 0xa48);
    float d = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(dy * dy + dx * dx)));
    return GetRadius_1408AF9E0(*(float*)(g_pCvar_14171F448 + 0x28)) - d;
}

struct MatrixObj
{
    s32   m_n00;
    s32   m_n04;
    s32   m_n08;
    Vec3  m_v0c;
    float m_mat[3][4];
    s32   m_n48;

    MatrixObj();
};

// @decomp va=0x14090d4f0 symbol=??0MatrixObj@ClientRadiusAndMatrix@@QEAA@XZ status=cleaned name=MatrixObj::MatrixObj subsys=client_entities
DECOMP_NOINLINE MatrixObj::MatrixObj()
{
    m_n48 = -1;
    m_n00 = 0;
    m_n04 = 1;
    m_n08 = 0;
    m_v0c.x = g_vecOrigin_167215060[0];
    m_v0c.y = g_vecOrigin_167215060[1];
    m_v0c.z = g_vecOrigin_167215060[2];
    u32 nanBits = 0x7fc00000u;
    float fNaN = *(float*)&nanBits;
    for (int i = 0; i < 3; ++i)
    {
        m_mat[i][0] = fNaN;
        m_mat[i][1] = fNaN;
        m_mat[i][2] = fNaN;
        m_mat[i][3] = fNaN;
    }
}

} // namespace ClientRadiusAndMatrix
