#include "tier0/platform.h"
#pragma float_control(precise, on)
#include <math.h>
#include <string.h>

// ---------------------------------------------------------------------------
// Source Engine client C_Player virtual methods
// ---------------------------------------------------------------------------

struct CP_CEntInfo
{
    void* m_pEntity;    // +0x00
    int m_SerialNumber; // +0x08
    int m_pad0c;
    u8 pad_10[0x10];
};

struct CP_GlobalVars
{
    u8 pad_00[0x20];
    float m_flCurTime;  // +0x20 (or tickfraction)
    float m_flPad24;
    float m_flTime;     // +0x28
};

struct CP_ConVar
{
    u8 pad_00[0x6c];
    int m_nInt;         // +0x6c
};

struct CP_Vec3
{
    float x, y, z;
};

struct CP_WeaponX
{
    u8 pad_00[0x1434];
    int m_nSlot;        // +0x1434
    u8 pad_1438[0x280];
    u8* m_pWeaponData;  // +0x16b8
    u8 pad_16c0[0x1146];
    u16 m_nFlags;       // +0x2806
};

struct CP_Player
{
    virtual void vfunc0() = 0;
    u8 pad_08[0x144];
    CP_Vec3 m_vecOrigin;      // +0x14c
    u8 pad_158[0x298];
    int m_iTeamNum;           // +0x3f0
    u8 pad_3f4[0x48];
    u32 m_hOwner;             // +0x43c
    u8 pad_440[0x18];
    u8 m_angBlock[0x80];      // +0x458
    int m_nFilterMode;        // +0x4d8
    u32 m_nFilterBits;        // +0x4dc
    u8 pad_4e0[0x250];
    u8 m_bStateFlag;          // +0x730
    u8 pad_731[0xcb];
    u8 m_bInterpFlag;         // +0x7fc
    u8 pad_7fd[0x1eb];
    u64 m_iGroupMask;         // +0x9e8
    u8 pad_9f0[0xa35];
    u8 m_bItemFlags[0x9f];    // +0x1425
    int m_nItemIds[0x36];     // +0x14c4
    float m_flItemVals[0x40]; // +0x159c
    u8 pad_169c[0xa0];
    int m_nModelIndices[16];  // +0x173c
    u8 pad_177c[0x14];
    float m_flStartTime;      // +0x1790
    float m_flEndTime;        // +0x1794
    u8 pad_1798[0x718];
    float m_flHalfHeight;     // +0x1eb0
    u8 pad_1eb4[0x238];
    CP_Vec3 m_vecVel;         // +0x20ec
    u8 pad_20f8[0x148];
    u8* m_pNetData;           // +0x2240
    u8 pad_2248[0x354];
    float m_flBoneWeights[16];// +0x259c
    u8 pad_25dc[0x26c];
    u32 m_hViewModel;         // +0x2848
    u8 pad_284c[0x704];
    void* m_pEffect;          // +0x2f50
    u8 pad_2f58[0x110];
    u8* m_pAnimStack;         // +0x3068
    u8 pad_3070[0xa22];
    u8 m_bLocalView;          // +0x3a92
    u8 pad_3a93[0x16d];
    u8 m_PendingHits[0x240];  // +0x3c00
    int m_nPendingHitCount;   // +0x3e40
    CP_Vec3 m_vecCachedEye;   // +0x3e44
};

struct CP_HitEntry
{
    float start[3];     // +0x00
    int pad_0c;         // +0x0c
    float end[3];       // +0x10
    int arg68;          // +0x1c
    int arg60_id;       // +0x20
    int r9_id;          // +0x24
}; // sizeof = 0x24 (9 dwords!)

struct CP_HitEntry36
{
    float start[3];     // +0x00
    int pad_0c;         // +0x0c
    float end[3];       // +0x10
    int arg68;          // +0x1c
    int arg60_id;       // +0x20
    // r9_id at +0x1ab*9*4 = 0x3c24? wait let's check: 0x1ab * 9 * 4 = 0x3c0c!
};

extern CP_CEntInfo g_CPEntList[];
extern CP_GlobalVars* g_pCPGlobalVars;
extern CP_ConVar* g_pCPConVar;
extern u32 g_CPNetOffset_TeamRule;
extern u32 g_CPNetOffset_State;
extern u8 g_bCPQueueHits;
extern u8 g_bCPQueueHitsEnabled;

extern "C" void CP_BaseGetPos(CP_Player* self, CP_Vec3* pOut);
extern "C" int CP_GetViewMode(CP_Player* self);
extern "C" bool CP_IsInSpecialView(CP_Player* self);
extern "C" void* CP_GetViewTarget(CP_Player* self);
extern "C" int C_BaseViewModel_vfunc19(void* pVM);
extern "C" CP_WeaponX* C_BaseCombatCharacter_GetActiveWeapon(CP_Player* self);
extern "C" int C_WeaponX_vfunc19(CP_WeaponX* pWpn);
extern "C" void* C_WeaponX_vfunc20(CP_WeaponX* pWpn);
extern "C" bool CP_CheckTargetValid(CP_Player* self, void* pTarget);
extern "C" void* CP_GetVecA(CP_Player* self);
extern "C" void* CP_GetVecB(CP_Player* self);
extern "C" void CP_PreUpdateEye(CP_Player* self);
extern "C" void CP_GetDefaultAngles(void* pSrc, CP_Vec3* pOut);
extern "C" int CP_ClassifyItem(int itemId);
extern "C" size_t CP_BuildBoneList(void* pCtx, int* pOut);
extern "C" bool CP_AnimHasLayer(void* pAnimStack, int idx, int flag);
extern "C" void CP_PrepareLayer(CP_Player* self, int idx);
extern "C" void CP_ApplyLayer(CP_Player* self, int idx, int flag, float blend, float weight, float unk, u8 bFlag);
extern "C" void CP_SendHit(void* pTarget, const float* pStart, const float* pEnd, void* pExtra, int arg68);

static __forceinline void* CP_ResolveHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    CP_CEntInfo* pInfo = &g_CPEntList[(u16)h];
    if (pInfo->m_SerialNumber != (int)(h >> 16))
        return nullptr;
    return pInfo->m_pEntity;
}

// @decomp va=0x140858d70 symbol=C_Player_vfunc200 status=cleaned name=C_Player::vfunc_200 subsys=client_entities
extern "C" DECOMP_NOINLINE CP_Vec3* C_Player_vfunc200(CP_Player* self, CP_Vec3* pOut)
{
    CP_Vec3 base;
    CP_BaseGetPos(self, &base);
    CP_Vec3 offset;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    if (self->m_bInterpFlag)
    {
        float dt = g_pCPGlobalVars->m_flCurTime - 1.0f;
        offset.x += dt * self->m_vecVel.x;
        offset.y += dt * self->m_vecVel.y;
        offset.z += dt * self->m_vecVel.z;
    }
    pOut->x = offset.x + base.x;
    pOut->y = offset.y + base.y;
    pOut->z = offset.z + base.z;
    return pOut;
}


// @decomp va=0x140860d70 symbol=C_Player_vfunc19 status=cleaned name=C_Player::vfunc_19 subsys=client_entities
extern "C" DECOMP_NOINLINE int C_Player_vfunc19(CP_Player* self)
{
    if (self->m_bLocalView)
    {
        int mode = CP_GetViewMode(self);
        if ((mode & 0xFFFFFFFA) == 0 && mode != 1 && !CP_IsInSpecialView(self))
        {
            if (CP_GetViewMode(self) == 5)
            {
                void* pTarget = CP_GetViewTarget(self);
                if (pTarget)
                {
                    typedef void (__fastcall* Fn550)(void*);
                    (*(Fn550*)(*(u8**)pTarget + 0x550))(pTarget);
                }
            }
            void* pVM = CP_ResolveHandle(self->m_hViewModel);
            if (pVM)
                return C_BaseViewModel_vfunc19(pVM);
        }
    }

    CP_WeaponX* pWpn = C_BaseCombatCharacter_GetActiveWeapon(self);
    if (pWpn)
    {
        int slot = pWpn->m_nSlot;
        if ((slot >= 0 && pWpn->m_pWeaponData[(size_t)slot * 256 + 0x581d8]) || pWpn->m_nFlags != 0)
            return C_WeaponX_vfunc19(pWpn);

        int idx = *(int*)(pWpn->m_pWeaponData + 0x284);
        int mdl = self->m_nModelIndices[idx];
        if (mdl != -1)
            return mdl;
    }
    return self->m_nModelIndices[0];
}



// @decomp va=0x14086bd00 symbol=C_Player_vfunc275 status=cleaned name=C_Player::vfunc_275 subsys=client_entities
extern "C" DECOMP_NOINLINE float C_Player_vfunc275(CP_Player* self)
{
    const float* pA = (const float*)CP_GetVecA(self);
    const float* pB = (const float*)CP_GetVecB(self);
    float d = (pA[0] - pB[0]) * 0.0f + (pA[1] - pB[1]) * 0.0f + (pA[2] - pB[2]);
    return (float)fabs((double)d);
}



