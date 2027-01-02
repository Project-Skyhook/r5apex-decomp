// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace RopeActivation
{
struct DirtyTable
{
    u8 pad_00[0x40];
    // Valid edict indices are non-negative s16 values. -1 means unregistered.
    s16 m_Flags[32768];
};

struct CGlobalVarsBase
{
    u8 pad_00[0x78];
    DirtyTable* m_pDirtyTbl;
};

struct CEntInfo
{
    class CBaseEntity* m_pEntity;
    u32 m_SerialNumber;
    u8 pad_0C[0x24];
};

extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" CEntInfo g_EntInfoList_14241F1A8[];
extern "C" u8 g_vec3Origin_167215070[];

extern "C" void Sub_140C14A00(class CRopeKeyframe* self);
extern "C" void CalcAbsolutePosition_140D00790(class CBaseEntity* ent);
extern "C" void SetAbsAngles_140D02300(class CRopeKeyframe* self, const u8* angles);
extern "C" void Sub_140E04780(class CRopeKeyframe* self);
extern "C" void Sub_140E049F0(class CRopeKeyframe* self);

struct CHandle
{
    u32 m_Index;

    FORCEINLINE u32 GetEntryIndex() const
    {
        return (m_Index == 0xFFFFFFFFu) ? 0xFFFFu : (m_Index & 0xFFFFu);
    }

    FORCEINLINE CBaseEntity* Lookup() const
    {
        if (m_Index == ~0u) return nullptr;
        auto serial = u16(m_Index >> 16);
        auto index = GetEntryIndex();
        const CEntInfo& p = g_EntInfoList_14241F1A8[index];
        return p.m_SerialNumber == serial ? p.m_pEntity : nullptr;
    }

    FORCEINLINE CBaseEntity* GetChecked() const
    {
        if (m_Index == 0xFFFFFFFFu)
            return nullptr;
        u32 idx = m_Index;
        u32 e = (idx == 0xFFFFFFFFu) ? 0xFFFFu : (idx & 0xFFFFu);
        const CEntInfo& info = g_EntInfoList_14241F1A8[e];
        if (info.m_SerialNumber != (idx >> 16))
            return nullptr;
        return info.m_pEntity;
    }
};

struct BaseAnimating
{
    struct Methods
    {
        void* reserved[2336 / 8];
        bool (*GetAttachment)(BaseAnimating*, int, float (*)[4]);
    }* methods;
};

class CBaseEntity
{
public:
    struct Methods
    {
        void* reserved[392 / 8];
        BaseAnimating* (*GetBaseAnimating)(CBaseEntity*);
    }* methods;
    u8 pad_08[0x58 - 8];
    s16 m_nEdictIndex;  // 0x58
    u8 pad_5A[0x230 - 0x5A];
    u32 m_iEFlags;      // 0x230

    FORCEINLINE void MarkNetworkDirty()
    {
        s16* pIdx = &m_nEdictIndex;
        if (*pIdx != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->m_pDirtyTbl->m_Flags[*pIdx], 0x200);
    }
};

class CRopeKeyframe : public CBaseEntity
{
public:
    u8 pad_238[0xB10 - 0x238];
    u32 m_RopeFlags;        // 0xB10
    u8 pad_B14[0x14];
    float m_TextureScale;   // 0xB28
    u32 m_nSegments;        // 0xB2C
    u8 pad_B30[0x44];
    u8 m_ziplineSagEnable;  // 0xB74
    u8 pad_B75[0xFF];
    bool m_bHasStart;       // 0xC74
    bool m_bHasEnd;         // 0xC75
    u8 pad_C76[0x1A];
    CHandle m_hStartPoint;  // 0xC90
    CHandle m_hEndPoint;    // 0xC94
    u8 pad_C98[0x04];
    s16 m_iStartAttachment; // 0xC9C

    FORCEINLINE void EnsureStartPointTransform()
    {
        if (u8(m_iEFlags >> 11) & 1)
            CalcAbsolutePosition_140D00790(this);

        CBaseEntity* startEnt = m_hStartPoint.GetChecked();
        if (startEnt)
        {
            s32 att = m_iStartAttachment;
            if (att > 0)
            {
                BaseAnimating* anim = startEnt->methods->GetBaseAnimating(startEnt);
                if (anim)
                {
                    float mat[3][4];
                    anim->methods->GetAttachment(anim, att, mat);
                }
            }
            else
            {
                if (u8(startEnt->m_iEFlags >> 11) & 1)
                    CalcAbsolutePosition_140D00790(startEnt);
            }
        }
    }
};

static_assert(sizeof(CBaseEntity) == 0x238, "Entity size");
}
using namespace RopeActivation;

// @decomp va=0x140e03f20 symbol=CRopeKeyframe_Activate_140E03F20 status=cleaned name=CRopeKeyframe::vfunc_275 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CRopeKeyframe_Activate_140E03F20(CRopeKeyframe* self)
{
    SetAbsAngles_140D02300(self, g_vec3Origin_167215070);
    Sub_140E04780(self);

    if (u8(self->m_RopeFlags >> 10) & 1)
    {
        if (self->m_ziplineSagEnable)
        {
            _ReadBarrier();
            u32 seg = self->m_nSegments * 3;
            if (self->m_nSegments != seg)
            {
                self->MarkNetworkDirty();
                self->m_nSegments = seg;
            }
        }
        else if (self->m_nSegments != 1)
        {
            self->MarkNetworkDirty();
            self->m_nSegments = 1;
        }
    }

    u32 curSeg = self->m_nSegments;
    u32 clampedSeg = (curSeg < 2) ? 2 : ((curSeg > 15) ? 15 : curSeg);

    if (curSeg != clampedSeg)
    {
        self->MarkNetworkDirty();
        self->m_nSegments = clampedSeg;
    }

    Sub_140E049F0(self);

    self->m_bHasStart = (self->m_hStartPoint.Lookup() != nullptr);
    self->m_bHasEnd = (self->m_hEndPoint.Lookup() != nullptr);

    float texScale = self->m_TextureScale;
    if (texScale < 0.1f)
    {
        self->EnsureStartPointTransform();
        if (self->m_TextureScale != 0.1f)
        {
            self->MarkNetworkDirty();
            self->m_TextureScale = 0.1f;
        }
    }
    else if (texScale > 10.0f)
    {
        self->EnsureStartPointTransform();
        if (self->m_TextureScale != 10.0f)
        {
            self->MarkNetworkDirty();
            self->m_TextureScale = 10.0f;
        }
    }

    Sub_140C14A00(self);
}
