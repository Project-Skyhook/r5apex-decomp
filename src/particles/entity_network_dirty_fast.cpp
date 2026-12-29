// Networked entity field setters and dirty-flag helpers.
// @decomp-flags /fp:fast

#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>

// Entity/particle MarkDirty setters and helpers.


extern "C" void* GetSlotObjDW(void* pEnt, s32 nSlot);
extern "C" void* FindSlotObjDW(void* pEnt, s32 nSlot);
extern "C" void UpdateSlotDW(void* pEnt, s32 nSlot);
extern "C" s32 GetActiveSlotDW(void* pSub);
extern "C" u8 CanEquipDW(void* pEnt, void* pItem, bool bFlag);
extern "C" void* GetDefaultItemDW(void* pEnt);
extern "C" u8 IsItemValidDW(void* pItem);
extern "C" void* GetFallbackItemDW(void* pEnt, s32 nArg);
extern "C" void EquipItemDW(void* pEnt, s32 nSlot, void* pItem);
extern "C" void SwapItemDW(void* pEnt, s32 nSlot, void* pItem);
extern "C" void FinalizeItemDW(void* pItem, s32 nArg);
extern "C" u8 CheckSlotFlagDW(void* pEnt, s32 nSlot);
extern "C" u8 HasItemInListDW(void* pSub, void* pItem);
extern "C" void ReplaceItemDW(void* pEnt, s32 nSlot, void* pItem);
extern "C" void DetachEntDW(void* pParent, void* pChild);
extern "C" void ResetStateDW(void* pEnt);
extern "C" void ScheduleThinkDW(void* pEnt, f32 flTime, s32 nCtx);
extern "C" f32 CalcStateDW(void* pEnt, f32 flTime, f32* pOutA, f32* pOutB);
extern "C" void* AllocEntByNameDW(void* pFactory, const char* pszName);
extern "C" void* GetEntFactoryDW();
extern "C" void RegisterEntDW(void* pEnt, void* pEnt2);
extern "C" void SetEntPosDW(void* pEnt, const f32* pPos);
extern "C" void SetEntAngDW(void* pEnt, const f32* pAng);
extern "C" void SetEntFlagsDW(void* pEnt, u64 nFlags);
extern "C" void PostEntInit1DW(void* pEnt);
extern "C" void PostEntInit2DW(void* pEnt);
extern "C" u8 CheckParamDW(void* pEnt, s32 a, s32 b, s32 c);
extern "C" void StopGestureLayerDW(void* pEnt, s32 nSlot);
extern "C" void ClearItemFlagDW(void* pEnt);
extern "C" void Case2CallDW(void* pEnt, s32 a, f32 b, f32 c, f32 d);
extern "C" void ErrorDW(const char* fmt, ...);
extern "C" u8 CheckStateA0DW(void* pEnt);
extern "C" void NotifyStateA0DW(void* pEnt);
extern "C" void ThinkCallbackDW(void* pEnt);

struct GlobalsDW
{
    u8 _pad00[0x10];
    f32 curtime;            // +0x10
    u8 _pad14[0x30];
    f32 interval_per_tick;  // +0x44
    u8 _pad48[0x30];
    u8* m_pSlots;           // +0x78
};

struct EntInfoDW
{
    void* m_pEntity;
    u32 m_nSerial;
    u8 _pad0c[0x24];
}; // 0x30

struct ItemDefDW
{
    u8 _pad00[0x264];
    s32 m_nType;            // +0x264
    u8 _pad268[0x0f];
    u8 m_bFlag277;          // +0x277
};

struct ItemTableEntryDW
{
    u8 _pad00[0x10];
    ItemDefDW* m_pDef;      // +0x10
}; // 0x18

struct PhysScaleDW
{
    u8 _pad00[0x68];
    f32 m_flScale;          // +0x68
};

extern GlobalsDW* g_pGlobalsDW;
extern EntInfoDW g_EntListDW[];
extern ItemTableEntryDW* g_pItemDefsDW;
extern PhysScaleDW* g_pPhysScaleDW;

struct EntDW
{
    struct {
        u8 _pad00[0xd8];
        void (*SetKeyStr)(void* pSelf, const char* pszKey, void* pVal);
        u8 _padE0[0x18];
        void (*SetOwner)(void* pSelf, void* pOwner, s32 nFlag);
    }* vftable;             // +0x00
    u8 _pad08[0x30];
    void (*m_pfnThink)(void* pSelf); // +0x38
    u8 _pad40[0x18];
    s16 m_nEdictIdx;        // +0x58
    u8 _pad5a[0xa8e];
    u64 m_nGroupMask;       // +0xae8
    u8 _padAF0[0x28];
    f32 m_flValB18;         // +0xb18
    u8 _padB1C[0x08];
    s32 m_nB24;             // +0xb24
    s32 m_nB28;             // +0xb28
    s32 m_nB2C;             // +0xb2c
    u8 _padB30[0x04];
    s32 m_nB34;             // +0xb34
    u8 _padB38[0x94];
    s32 m_nBCC;             // +0xbcc
    u8 _padBD0[0x124];
    u8 m_bCF4;              // +0xcf4
    u8 _padCF5[0x673];
    f32 m_fl1368;           // +0x1368
    f32 m_fl136c;           // +0x136c
    f32 m_fl1370;           // +0x1370
    u8 _pad1374[0x60];
    u32 m_hParent;          // +0x13d4
    u8 _pad13d8[0x2b0];
    u8 m_Sub1688[0x08];     // +0x1688
    u32 m_hSlots[9];        // +0x1690
    u8 _pad16B4[0x18];
    u32 m_hActive[3];       // +0x16cc
    u8 m_nSlotState[0x1c];  // +0x16d8
    u8 m_nActiveSlot;       // +0x16f4
    u8 _pad16f5[0x4a3f];
    s32 m_n6134[8];         // +0x6134
    s32 m_n6154[8];         // +0x6154
    s32 m_n6174[8];         // +0x6174
    s32 m_n6194[8];         // +0x6194
    s32 m_n61b4[8];         // +0x61b4
    s32 m_n61d4[8];         // +0x61d4
    u8 _pad61F4[0x04];
    u32 m_n61F8;            // +0x61f8
    u8 _pad61FC[0x5c];
    f32 m_fl6258;           // +0x6258
    u8 _pad625C[0x24];
    s32 m_n6280;            // +0x6280
    u8 _pad6284[0x8c4];
    void* m_pChg6B48;       // +0x6b48
    u8 _pad6B50[0x24];
    f32 m_v6B74[3];         // +0x6b74
    u8 _pad6B80[0x64];
    s32 m_n6BE4;            // +0x6be4
    f32 m_fl6BE8;           // +0x6be8
    u8 _pad6BEC[0x2e0];
    u8 m_b6ECC;             // +0x6ecc
    u8 _pad6ECD[0x36b];
    struct {
        u8 _pad00[0x1c0];
        u8* m_pAnim;        // +0x1c0
    }* m_p7238;             // +0x7238
};

struct ItemEntDW
{
    u8 _pad00[0x1298];
    u8 m_b1298;             // +0x1298
    u8 _pad1299[0x30f];
    ItemDefDW* m_pDef;      // +0x15a8
    u8 _pad15b0[0x11a0];
    s32 m_n2750;            // +0x2750
    u8 _pad2754[0x1f4];
    u16 m_nDefIdx;          // +0x2948
};

struct AnimLayerDW
{
    u8 _pad00[0x08];
    s32 m_nSeq;             // +0x08
    u8 _pad0c[0x1c];
    u8* m_pBase;            // +0x28
}; // 0x30

struct AnimOwnerDW
{
    u8 _pad00[0x11f8];
    AnimLayerDW m_Layers[10]; // +0x11f8
    u8 _pad13d8[0x00];
};

__forceinline void MarkDirtyDW(EntDW* pEnt)
{
    if (pEnt->m_nEdictIdx != -1)
    {
        _InterlockedOr16((volatile s16*)(g_pGlobalsDW->m_pSlots + 0x40) + pEnt->m_nEdictIdx, 0x200);
    }
}

__forceinline void SetNetByteDW(EntDW* pEnt, u8& field, const u8& val)
{
    if (field != val)
    {
        MarkDirtyDW(pEnt);
        field = val;
    }
}

__forceinline void* ResolveHandleDW(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    EntInfoDW* info = &g_EntListDW[h & 0xFFFFu];
    if (info->m_nSerial == (h >> 16))
        return info->m_pEntity;
    return nullptr;
}

extern "C" {

// ---------------------------------------------------------------------------
// 0x140b389b0 (8B) / 0x140b389c0 (53B)
// ---------------------------------------------------------------------------

// @decomp va=0x140b389c0 symbol=Ent_SetB2CDW status=cleaned name=Ent_SetB2CDW subsys=particles
void Ent_SetB2CDW(EntDW* pEnt, s32 nVal)
{
    if (pEnt->m_nB2C != nVal)
    {
        MarkDirtyDW(pEnt);
        pEnt->m_nB2C = nVal;
    }
}

// ---------------------------------------------------------------------------
// 0x140bcbb20 (9B) / 0x140bcbb30 (53B)
// ---------------------------------------------------------------------------

// @decomp va=0x140bcbb30 symbol=Ent_SetB34DW status=cleaned name=Ent_SetB34DW subsys=particles
void Ent_SetB34DW(EntDW* pEnt, s32 nVal)
{
    if (pEnt->m_nB34 != nVal)
    {
        MarkDirtyDW(pEnt);
        pEnt->m_nB34 = nVal;
    }
}

// ---------------------------------------------------------------------------
// 0x140b5bf50 (58B) / 0x140b5bf90 (58B) / 0x140b5bfd0 (58B)
// ---------------------------------------------------------------------------
extern const char g_szKey1DW[];
extern const char g_szKey2DW[];
extern const char g_szKey3DW[];


// @decomp va=0x140b5bf90 symbol=Ent_SetKey2DW status=cleaned name=Ent_SetKey2DW subsys=particles
void Ent_SetKey2DW(EntDW* pEnt, void* pVal)
{
    MarkDirtyDW(pEnt);
    pEnt->vftable->SetKeyStr(pEnt, g_szKey2DW, pVal);
}

// @decomp va=0x140b5bfd0 symbol=Ent_SetKey3DW status=cleaned name=Ent_SetKey3DW subsys=particles
void Ent_SetKey3DW(EntDW* pEnt, void* pVal)
{
    MarkDirtyDW(pEnt);
    pEnt->vftable->SetKeyStr(pEnt, g_szKey3DW, pVal);
}

// ---------------------------------------------------------------------------
// 0x140be3ca0 (367B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140be3840 (407B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b826f0 (419B)
// ---------------------------------------------------------------------------
extern const char g_szEntClassDW[];


// ---------------------------------------------------------------------------
// 0x140bfbf50 (422B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b7fbc0 (404B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140bfced0 (388B)
// ---------------------------------------------------------------------------
struct CmdMsgDW
{
    s32 m_nCmd;             // +0x00
    s32 m_nPad04;
    union {
        f32 v[3];
        struct {
            s32 a;
            f32 b;
            f32 c;
            f32 d;
        } c2;
    };                      // +0x08
};

struct ChgVtblDW
{
    void (*Change)(void* pSelf, void* pField);
};


// ---------------------------------------------------------------------------
// 0x140b5a7f0 (466B)
// ---------------------------------------------------------------------------
struct PackedColorDW
{
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

struct ColorEntDW
{
    u8 _pad00[0x58];
    s16 m_nEdictIdx;        // +0x58
    u8 _pad5a[0x186];
    u32 m_nColors[8];       // +0x1e0
    u8 _pad200[0x18];
    s32 m_nActiveColor;     // +0x218
};


} // extern "C"
