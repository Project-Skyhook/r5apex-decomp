// Wave 8 clean integer particle, entity-handle, and helper functions (batch 1).
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <intrin.h>

extern "C" void ErrorIS1(const char* fmt, ...);
extern "C" int Q_stricmpIS1(const char* a, const char* b);
extern "C" void* MemMoveIS1(void* dst, const void* src, size_t n);
extern "C" void FreeListCleanupIS1(void* pObj, void* pEnt);
extern "C" u8 HelperB550F0IS1(void* pEnt);
extern "C" u8 HelperB51F80IS1(void* pSub, void* pEnt);
extern "C" void* HelperFB3590IS1(void* p);
extern "C" void HelperDD6D40IS1(void* pPlayer, void* pRes, s32 flag);
extern "C" void* Helper1056980IS1(void* pCtx, const void* pKey, void* pTable);
extern "C" void HelperB38AC0IS1(void* pObj, void* pArg);
extern "C" u8 Helper3DE1A0IS1(void* pMgr, void* pNode, void* pField);
extern "C" void* HelperFD89F0IS1(void* pEnt);
extern "C" void HelperAA6540IS1(void* pObj);
extern "C" void HelperAA6BA0IS1(void* pGlobal, void** ppArg);
extern "C" void HelperF629A0IS1(void* p);
extern "C" s32 HelperF65700IS1(void* pObj, void* pBuf);
extern "C" void HelperD00F10IS1(void* pObj);

struct EntInfoIS1
{
    void* m_pEntity;
    u32 m_nSerial;
    u8 _pad0c[0x24];
}; // 0x30

extern EntInfoIS1 g_EntListIS1[];

__forceinline void* ResolveHandleIS1(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    u32 idx = h & 0xFFFFu;
    if (g_EntListIS1[idx].m_nSerial == (h >> 16))
        return g_EntListIS1[idx].m_pEntity;
    return nullptr;
}

__forceinline void* ResolveHandleRawIS1(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    u32 idx = h & 0xFFFFu;
    if (g_EntListIS1[idx].m_nSerial == (h >> 16))
        return g_EntListIS1[idx].m_pEntity;
    return nullptr;
}

extern "C" {

// ---------------------------------------------------------------------------
// 0x140bf25c0 (169B)
// ---------------------------------------------------------------------------
struct WeaponHolderIS1
{
    u8 _pad00[0x1690];
    u32 m_hWeapons[9];    // +0x1690
    u8 _pad16b4[0x38];
    s8 m_nSlotMap[1];     // +0x16ec
};


// ---------------------------------------------------------------------------
// 0x140b74ff0 (146B)
// ---------------------------------------------------------------------------
struct DirtyNodeIS1
{
    u8 _pad00[0x2f];
    u8 m_bActive;        // +0x2f
    u8 _pad30[0x02];
    volatile s16 m_nIdx; // +0x32
};

struct DirtyTrackerIS1
{
    u8 _pad00[0x10400];
    u16 m_nFlags[1];      // +0x10400
    u8 _pad10402[0x81fe];
    u32 m_nStackIdx[1];   // +0x18600 (0x6180 * 4)
    u8 _pad18604[0x1c];
    volatile u16 m_nStackFlags[1]; // +0x18620
};

extern DirtyTrackerIS1 g_DirtyTrackerIS1;
extern volatile s16 g_DirtyGlobalFlagsIS1;
extern s32 g_DirtyStackDepthIS1;


// ---------------------------------------------------------------------------
// 0x140bcf5d0 (108B) JustThisEntityTraceFilter::vfunc_1
// ---------------------------------------------------------------------------
struct TraceEntIS1
{
    u8 _pad00[0x08];
    u32 m_hSelf;        // +0x08
    u8 _pad0c[0x304];
    u32 m_hParent;      // +0x310
};

struct JustThisEntityTraceFilterIS1
{
    void* vftable;
    u8 _pad08[0x08];
    TraceEntIS1* m_pTarget; // +0x10
};


// ---------------------------------------------------------------------------
// 0x140f406f0 (99B)
// ---------------------------------------------------------------------------
struct ListItemIS1
{
    u8 _pad00[0x28];
    ListItemIS1* prev;  // +0x28
    ListItemIS1* next;  // +0x30
}; // 0x38

struct ListArrayIS1
{
    ListItemIS1* items; // +0x00
    u8 _pad08[0x10];
    s32 count;          // +0x18
};

// @decomp va=0x140f406f0 symbol=ListArray_UnlinkAllIS1 status=cleaned name=ListArray_UnlinkAllIS1 subsys=particles
void ListArray_UnlinkAllIS1(ListArrayIS1* pArr)
{
    for (s32 i = pArr->count - 1; i >= 0; --i)
    {
        ListItemIS1* pItem = &pArr->items[i];
        if (pItem->prev)
            pItem->prev->next = pItem->next;
        if (pItem->next)
            pItem->next->prev = pItem->prev;
    }
    pArr->count = 0;
}

// ---------------------------------------------------------------------------
// 0x140b61dd0 (94B)
// ---------------------------------------------------------------------------
struct FlagEntIS1
{
    u8 _pad00[0xd8];
    u32 m_fFlags;       // +0xd8
    u8 _padDC[0x234];
    u32 m_hParent;      // +0x310
    u8 _pad314[0x3c];
    u32 m_fFlags2;      // +0x350
};


// ---------------------------------------------------------------------------
// 0x140bd4330 (94B)
// ---------------------------------------------------------------------------
struct SlotEntryIS1
{
    u32 a;              // +0x00 (-0x38)
    u16 b;              // +0x04 (-0x34)
    u16 pad06;          // +0x06
    u64 c;              // +0x08 (-0x30)
    u32 d;              // +0x10 (-0x28)
    u64 e;              // +0x14 (-0x24) (unaligned? wait: offset -0x24 from +0x38)
};

struct RawSlotEntryIS1
{
    u8 raw[0x48];
};

struct SlotContainerIS1
{
    u8 _pad00[0x780];
    s32 count;          // +0x780
    u8 _pad784[0x04];
    RawSlotEntryIS1 entries[1]; // +0x788
};


// ---------------------------------------------------------------------------
// 0x140f63170 (78B)
// ---------------------------------------------------------------------------
struct NetObjInnerIS1
{
    void** m_ppVal;
};

struct NetObjIS1
{
    u8 _pad00[0x58];
    s16 m_nIndex;           // +0x58
    u8 _pad5a[0x35e];
    struct {
        u8 _pad00[0x08];
        NetObjInnerIS1* p;  // +0x08
    }* m_pOwner;            // +0x3b8
};

struct GlobalContextIS1
{
    u8 _pad00[0x10];
    void* m_pActive;        // +0x10
};

extern GlobalContextIS1* g_pContextIS1;
extern volatile s64 g_DirtyBitsetIS1[];


// ---------------------------------------------------------------------------
// 0x140b562e9 (50B)
// ---------------------------------------------------------------------------
struct EntFlagsIS1
{
    u8 _pad00[0x58];
    s16 m_nIndex;       // +0x58
};

struct ServerStateIS1
{
    u8 _pad00[0x78];
    u8* m_pSlots;       // +0x78
};

struct TargetObjIS1
{
    u8 _pad00[0x17fc];
    u32 m_nValue;       // +0x17fc
};

extern ServerStateIS1* g_pServerStateIS1;


// ---------------------------------------------------------------------------
// 0x140b6ced0 (209B)
// ---------------------------------------------------------------------------
struct EntWithOwnerIS1
{
    u8 _pad00[0x58];
    s16 m_nIndex;       // +0x58
    u8 _pad5a[0x36];
    u32 m_nFlags;       // +0x90
    u8 _pad94[0x30c];
    u32 m_hOwner;       // +0x3a0
};

struct OwnerVTableIS1
{
    u8 _pad00[0x2e8];
    bool (*IsValid)(void* pSelf);
};


// ---------------------------------------------------------------------------
// 0x140b548e0 (172B)
// ---------------------------------------------------------------------------
struct WeaponTypeInfoIS1
{
    u8 _pad00[0x264];
    s32 m_nCategory;    // +0x264
};

struct WeaponEntryIS1
{
    u8 _pad00[0x10];
    WeaponTypeInfoIS1* m_pInfo; // +0x10
}; // 0x18

extern WeaponEntryIS1* g_WeaponTableIS1;

struct WeaponEntIS1
{
    u8 _pad00[0x2948];
    u16 m_nWeaponId;    // +0x2948
};

struct HolderVTableIS1
{
    u8 _pad00[0xa18];
    bool (*CanSelect)(void* pSelf, void* pWpn, s32 flag);
};


// ---------------------------------------------------------------------------
// 0x140bcc5a0 (126B)
// ---------------------------------------------------------------------------
extern "C" void FreeLinkNodeIS1(void* pNode);

struct LinkNodeIS1
{
    u32 m_hEnt;         // +0x00
    u8 _pad04[0x04];
    u8 m_nFlags;        // +0x08
    u8 _pad09[0x07];
    LinkNodeIS1* prev;  // +0x10
    LinkNodeIS1* next;  // +0x18
};

struct LinkCbVTableIS1
{
    u8 _pad00[0x418];
    void (*OnUnlink)(void* pSelf, void* pEnt);
};


// ---------------------------------------------------------------------------
// 0x140b55660 (124B)
// ---------------------------------------------------------------------------
struct InventoryIS1
{
    u8 _pad00[0x44];
    u32 m_hActive;      // +0x44
    u32 m_hTarget;      // +0x48
};

struct TargetEntIS1
{
    u8 _pad00[0x2750];
    s32 m_nState;       // +0x2750
};

struct InvVTableIS1
{
    u8 _pad00[0xa60];
    InventoryIS1* (*GetInventory)(void* pSelf);
};


// ---------------------------------------------------------------------------
// 0x140b53310 (121B)
// ---------------------------------------------------------------------------
struct InvSlotsIS1
{
    u8 _pad00[0x08];
    u32 m_hSlots[9];    // +0x08
};

struct HolderSlotsIS1
{
    struct {
        u8 _pad00[0xa60];
        InvSlotsIS1* (*GetInv)(void* pSelf);
    }* vftable;
    u8 _pad08[0x16d0];
    s8 m_nActiveSlots[2]; // +0x16d8
};


// ---------------------------------------------------------------------------
// 0x140b47730 (111B)
// ---------------------------------------------------------------------------
struct StateSubVTableIS1
{
    void (*Change)(void* pSelf, s32* pVal);
};

struct StateEntIS1
{
    u8 _pad00[0x310];
    u32 m_hParent;      // +0x310
    u8 _pad314[0xb24];
    StateSubVTableIS1* m_pSubVtbl; // +0xe38 (0xeb4 - 0x7c)
    u8 _padE40[0x74];
    s32 m_nState;       // +0xeb4
};


// ---------------------------------------------------------------------------
// 0x140bf4690 (99B)
// ---------------------------------------------------------------------------
struct TargetHolderIS1
{
    u8 _pad00[0x6ef8];
    u32 m_hTarget;      // +0x6ef8
};

struct TargetFlagsIS1
{
    struct {
        u8 _pad00[0x230];
        bool (*IsAlive)(void* pSelf);
    }* vftable;
    u8 _pad08[0x64a0];
    u32 m_fFlags;       // +0x64a8
};


// ---------------------------------------------------------------------------
// 0x140b5d750 (247B)
// ---------------------------------------------------------------------------
struct HandleNodeIS1
{
    u32 m_hEnt;             // +0x00
    u32 _pad04;
    HandleNodeIS1* m_pNext; // +0x08
};

struct HandleListIS1
{
    s32 m_nCount;           // +0x00
    s32 _pad04;
    HandleNodeIS1* m_pHead; // +0x08
};

extern HandleListIS1* g_pHandleListIS1;
extern s32 g_nFreeNodesIS1;
extern HandleNodeIS1* g_pFreeHeadIS1;

struct EntWithListIS1
{
    u8 _pad00[0x3b8];
    void* m_pOwner;         // +0x3b8
};


// ---------------------------------------------------------------------------
// 0x140acdca0 (207B)
// ---------------------------------------------------------------------------
struct CPValIS1
{
    s32 x, y, z;
};

struct CPEntryIS1
{
    u8 _pad00[0x18];
    CPValIS1 m_Val;     // +0x18
    u8 _pad24[0x4c];
}; // 0x70

struct PCollectionIS1
{
    u8 _pad00[0x14c];
    s32 m_nMaxCP;               // +0x14c
    CPEntryIS1* m_pCPs;         // +0x150
    u8 _pad158[0x10];
    PCollectionIS1* m_pNext;    // +0x168
    u8 _pad170[0x30];
    PCollectionIS1* m_pChild;   // +0x1a0
    u8 _pad1a8[0x08];
    u16 m_nSlot;                // +0x1b0
    u8 _pad1b2[0x06];
    u64 m_nDirtyMask;           // +0x1b8
    u8 _pad1c0[0x28];
    s32 m_nHighestCP;           // +0x1e8
};


// ---------------------------------------------------------------------------
// 0x140f60260 (190B)
// ---------------------------------------------------------------------------
struct UpdateItemIS1
{
    void* m_pGroup;     // +0x00
    u8 _pad08[0x38];
    u32 m_fFlags;       // +0x40
    u8 _pad44[0xa8];
    f32 m_flAlpha;      // +0xec
};

struct UpdateGroupIS1
{
    u8 _pad00[0x40];
    s32 m_nCount;       // +0x40
    u8 _pad44[0x04];
    s32 m_nLock;        // +0x48
};

struct UpdateSlotIS1
{
    u8 _pad00[0x70];
    UpdateItemIS1* m_pItem; // +0x70
};

struct UpdateMgrIS1
{
    u8 _pad00[0x10];
    void* m_pDefaultGroup; // +0x10
    u8 _pad18[0x10];
    s32 m_nCount;          // +0x28
    u8 _pad2c[0x04];
    UpdateSlotIS1* m_pSlots[600]; // +0x30
};

extern UpdateMgrIS1* g_pUpdateMgrIS1;


// ---------------------------------------------------------------------------
// 0x140b141c0 (178B)
// ---------------------------------------------------------------------------
struct PFlagGlobalIS1
{
    u8 _pad00[0x6c];
    s32 m_bActive;      // +0x6c
};

extern PFlagGlobalIS1* g_pFlagGlobalIS1;

struct PCheckCollIS1
{
    u8 m_bBytes[0x40];      // +0x00
    u32 m_fFlags;           // +0x40
    u8 _pad44[0x18];
    s32 m_nCount;           // +0x5c
    u8 _pad60[0x108];
    PCheckCollIS1* m_pNext; // +0x168
    u8 _pad170[0x30];
    PCheckCollIS1* m_pChild;// +0x1a0
};


// ---------------------------------------------------------------------------
// 0x140bfd450 (171B)
// ---------------------------------------------------------------------------
struct StateCheckEntIS1
{
    u8 _pad00[0x310];
    u32 m_hParent;      // +0x310
    u8 _pad314[0xaac];
    u8 m_bFlag;         // +0xdc0
    u8 _padDc1[0x5577];
    u32 m_hOther;       // +0x6338
    u8 _pad633c[0x5d8];
    s32 m_nMode;        // +0x6914
};


// ---------------------------------------------------------------------------
// 0x140b41eb0 (137B)
// ---------------------------------------------------------------------------
struct StudioHdrIS1
{
    u8 _pad00[0xb0];
    s32 m_nCount;       // +0xb0
    s32 m_nOffset;      // +0xb4
};

struct StudioEntry12IS1
{
    s32 m_nNameOfs;
    u32 _pad[2];
}; // 0xc

struct StudioWrapperIS1
{
    u8 _pad00[0x08];
    StudioHdrIS1* m_pHdr; // +0x08
};


// ---------------------------------------------------------------------------
// 0x140bf7340 (136B)
// ---------------------------------------------------------------------------
struct PlayerEntIS1
{
    u8 _pad00[0x6300];
    s32 m_nTeam;        // +0x6300
};

struct PlayerSlotsIS1
{
    u8 _pad00[0x3c040];
    PlayerEntIS1* m_pPlayers[1]; // +0x3c040
};

struct ServerGlobalsIS1
{
    u8 _pad00[0x34];
    s32 m_nMaxPlayers;  // +0x34
    u8 _pad38[0x40];
    PlayerSlotsIS1* m_pSlots; // +0x78
};

struct ResMsgIS1
{
    u8 _pad00[0x04];
    s32 m_nMode;        // +0x04
    u8 _pad08[0x410];
    void* m_pResKey;    // +0x418
};

extern s32 g_nLocalPlayerSlotIS1;
extern ServerGlobalsIS1* g_pSrvGlobalsIS1;


// ---------------------------------------------------------------------------
// 0x140b41b10 (126B)
// ---------------------------------------------------------------------------
struct StudioHdr16IS1
{
    u8 _pad00[0xec];
    s32 m_nCount;       // +0xec
    s32 m_nOffset;      // +0xf0
};

struct StudioEntry16IS1
{
    s32 m_nNameOfs;
    u32 _pad[3];
}; // 0x10

struct StudioWrapper16IS1
{
    u8 _pad00[0x08];
    StudioHdr16IS1* m_pHdr; // +0x08
};


// ---------------------------------------------------------------------------
// 0x140bc1340 (116B)
// ---------------------------------------------------------------------------
extern const char* g_pszNamesIS1[12]; // 0x918af5 - 0x918a9b = 0x5a (~11-12 entries)


// ---------------------------------------------------------------------------
// 0x140bd97e0 (113B)
// ---------------------------------------------------------------------------
extern u16 g_WordMapIS1[];

struct WordVecIS1
{
    u8 _pad00[0x1298];
    u16 m_Data[0x28];   // +0x1298
    s64 m_nCount;       // +0x12e8
};


// ---------------------------------------------------------------------------
// 0x140f40030 (111B)
// ---------------------------------------------------------------------------
struct DListNodeIS1
{
    u8 _pad00[0x30];
    DListNodeIS1* prev; // +0x30
    DListNodeIS1* next; // +0x38
};

struct DListMgrIS1
{
    u8 _pad00[0x18];
    DListNodeIS1* head; // +0x18
    DListNodeIS1* tail; // +0x20
    u8 _pad28[0x08];
    s64 count;          // +0x30
    u8 _pad38[0x08];
    u8 field40;         // +0x40
};


// ---------------------------------------------------------------------------
// 0x140bfd270 (109B)
// ---------------------------------------------------------------------------
struct StateCheck1EntIS1
{
    u8 _pad00[0xdc0];
    u8 m_bFlag;         // +0xdc0
    u8 _padDc1[0x557b];
    u32 m_hOther;       // +0x633c
    u8 _pad6340[0x5d4];
    s32 m_nMode;        // +0x6914
};


// ---------------------------------------------------------------------------
// 0x140bfd390 (106B)
// ---------------------------------------------------------------------------
struct StateCheck3EntIS1
{
    u8 _pad00[0xdc0];
    u8 m_bFlag;         // +0xdc0
    u8 _padDc1[0x5577];
    u32 m_hOther;       // +0x6338
    u8 _pad633c[0x5d8];
    s32 m_nMode;        // +0x6914
};


// ---------------------------------------------------------------------------
// 0x140bf2550 (97B)
// ---------------------------------------------------------------------------
struct SubWeaponHolderIS1
{
    u8 _pad00[0x1688];
    u8 m_SubObj;        // +0x1688
    u8 _pad1689[0x53];
    u32 m_hItems[1];    // +0x16dc
};


// ---------------------------------------------------------------------------
// 0x140bb5bb0 (96B)
// ---------------------------------------------------------------------------
extern s32 g_nTickIS1;
extern s32 g_HistoryGridIS1[100][161]; // 0xa1 = 161

// @decomp va=0x140bb5bb0 symbol=HistoryGrid_GetIS1 status=cleaned name=HistoryGrid_GetIS1 subsys=particles
s32 HistoryGrid_GetIS1(s32 nCol, s32 nAgo)
{
    if (nAgo < 0)
        ErrorIS1("Invalid howManyAgo: %i\n");
    u32 row = (u32)(g_nTickIS1 - nAgo + 100) % 100u;
    return g_HistoryGridIS1[row][nCol];
}

// ---------------------------------------------------------------------------
// 0x140b52e60 (93B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140f6d300 (89B)
// ---------------------------------------------------------------------------
struct BatchItemIS1
{
    u8 _pad00[0x08];
    void* m_pObj;       // +0x08
    s32 m_nResult;      // +0x10
    u8 m_Buf[0x23c];    // +0x14 (stride 0x250)
};

struct BatchIS1
{
    s32 m_nCount;
    s32 _pad04;
    BatchItemIS1 m_Items[1];
};


// ---------------------------------------------------------------------------
// 0x140f62ba0 (83B)
// ---------------------------------------------------------------------------
struct GlobalPairIS1
{
    void* a;
    void* b;
};

extern GlobalPairIS1* g_pPairIS1;
extern u8 g_bFlag1IS1;
extern u8 g_bFlag2IS1;
extern u8 g_ListObjIS1;


// ---------------------------------------------------------------------------
// 0x140bb3ae0 (81B)
// ---------------------------------------------------------------------------
extern u8 g_LookupTableIS1;

struct RecordIS1
{
    u8 _pad00[0x36];
    u8 m_bFlag;         // +0x36
    u8 _pad37[0x25];
    u32 m_fMask;        // +0x5c
    u8 _pad60[0x14];
    u32 m_fFlags;       // +0x74
};


// ---------------------------------------------------------------------------
// 0x140f7fe10 (78B)
// ---------------------------------------------------------------------------
struct Vec3IS1 { u32 x, y, z; };

struct PhysicsInnerIS1
{
    u8 _pad00[0x230];
    u32 m_fFlags;       // +0x230
    u8 _pad234[0x1a8];
    Vec3IS1 m_vPos;     // +0x3dc
};

struct PhysicsHolderIS1
{
    u8 _pad00[0x1c0];
    PhysicsInnerIS1* m_pInner; // +0x1c0
};


// ---------------------------------------------------------------------------
// 0x140bf5480 (75B)
// ---------------------------------------------------------------------------
struct Ent67D4IS1
{
    u8 _pad00[0x67d4];
    u32 m_hTarget;      // +0x67d4
};


// ---------------------------------------------------------------------------
// 0x140bb3550 (73B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140bb3770 (73B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140bb33a0 (71B)
// ---------------------------------------------------------------------------

} // extern "C"
