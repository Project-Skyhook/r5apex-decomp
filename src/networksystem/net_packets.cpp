#include "tier0/platform.h"

#include <cstring>

// ============================================================================
// Source Engine Network Packet, Client/Server State & Message Helpers
// ============================================================================

extern "C" double Plat_FloatTime();
extern "C" int Q_snprintf(char* pDest, int maxLen, const char* pFormat, ...);
extern "C" void operator_delete_sized(void* ptr, size_t size);
extern "C" float crt_floorf(float x);
extern "C" void Error(const char* fmt, ...);

extern "C" void bf_write_WriteLong(void* buf, int32 val, int numBits);
extern "C" void bf_write_WriteBits(void* buf, const void* data, int64 numBits);
extern "C" void bf_read_ReadBytes(void* buf, void* dst, int numBytes);
extern "C" bool bf_read_ReadString(void* buf, char* str, int maxLen, bool line, int* outNumChars);
extern "C" void bf_write_WriteString(void* buf, const char* str);

extern "C" void CServer_BroadcastMessage(void* server, void* msg, bool onlyActive, bool reliable);
extern "C" void PanelBase_Dtor(void* self);
extern "C" void NetSub_RunHelper(void* ctx);
extern "C" void JT_WaitForJobAndOnlyHelpWithJobTypes(uint64 job, int32 a, int64 mask);
extern "C" void NetObj_Init888(void* self, int32 param, int32 a, int32 b);
extern "C" void Frame_ApplySchemeSettings(void* self, void* scheme);
extern "C" void NetVec_EnsureCap(void* vec, int32 count);
extern "C" void NetVec_Grow(void* vec, int64 delta);
extern "C" int32 RFixedArray_FindSlot(void* arr);
extern "C" void RFixedArray_Grow(void* arr, int32 newCap, bool bFlag);
extern "C" void SnapshotEntry_Clear(void* entry);
extern "C" void* KeyValues_FindKey(void* kv, const char* name, bool bCreate);
extern "C" void Party_LeaveParty(void* party, bool bFlag);
extern "C" void Party_JoinInternal(void* mgr, int32 a, const char* str, void* ctx);
extern "C" bool Prop_LookupCurve(void* a, void* b, void* c, void* outRes);
extern "C" void CClient_Disconnect(void* client, int32 reason, const char* msg);
extern "C" void SendTable_CollectOne(void* tbl, void* out, bool bFlag);
extern "C" bool Key_CodeForBinding(const char* bind, int32* outKey, int32* outAlt, int32 slot, int32 a, int32 b);
extern "C" uint8 Party_GetPlatformId(void* a);
extern "C" void* crt_memcpy(void* dst, const void* src, size_t n);
extern "C" char* crt_strncpy(char* dst, const char* src, size_t n);

extern "C" long (__stdcall *g_pfnRegQueryValueExA)(void* hKey, const char* lpValueName, uint32* lpReserved, uint32* lpType, void* lpData, uint32* lpcbData);
extern "C" void (__stdcall *g_pfnEnterCriticalSection)(void* cs);
extern "C" void (__stdcall *g_pfnLeaveCriticalSection)(void* cs);

extern "C" char g_netMsgText[4096];
extern "C" void* g_CEntityInfo_vftable;
extern "C" void* g_INetChannelHandler_vftable;
extern "C" void* g_INetMessageHandler_vftable;
extern "C" void* g_SVC_SetPause_vftable;
extern "C" void* g_TileViewPanelEx_vftable;
extern "C" const char g_szEmptyStr[1];
extern "C" void (*g_BytecodeHandlers[256])(void* ctx, uint8 op);
extern "C" void* g_pMaterialSystem;
extern "C" void* g_pPlaylistsKV;

// ============================================================================
// Interfaces & Structures
// ============================================================================

struct VTableHolder
{
    void* vtable;
};

struct CEngineSingleUserFilterRaw
{
    uint8 m_pad00[0x0C];
    bool  m_bReliable; // +0x0C
};

struct bf_write_raw
{
    uint8* m_pData;     // +0x00
    int32  m_nDataBytes;// +0x08
    int32  m_nDataBits; // +0x0C
    int32  m_iCurBit;   // +0x10
    bool   m_bOverflow; // +0x14
};

struct bf_read_raw
{
    uint8 m_pad00[0x08];
    bool  m_bOverflow; // +0x08
};

class CNetMessageBase
{
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual const char* GetName() = 0; // +0x48

    uint8 m_pad08[0x18];
};

struct CLC_AntiCheatChallengeRaw : CNetMessageBase
{
    uint8 m_Data[0x400]; // +0x20
};

struct CLC_SetPlaylistVarOverrideRaw : CNetMessageBase
{
    char m_szVarName[0x80];  // +0x20
    char m_szVarValue[0x80]; // +0xA0
};

struct CServerPauseRaw
{
    uint8 m_pad00[0x08];
    int32 m_nState08;    // +0x08
    uint8 m_pad0C[0xDC];
    uint8 m_bFlagE8;     // +0xE8
};

struct SVC_SetPauseMsg
{
    void* vtable;        // +0x00
    int32 m_nGroup;      // +0x08
    uint8 m_bReliable;   // +0x0C
    uint8 m_pad0D[3];
    void* m_pNetChan;    // +0x10
    uint8 m_pad18[8];
    uint8 m_bPaused;     // +0x20
    uint8 m_pad21[7];
};

struct CRegistryRaw
{
    void* vtable;   // +0x00
    bool  m_bValid; // +0x08
    uint8 m_pad09[7];
    void* m_hKey;   // +0x10
};

#define VPAD4(n) virtual void vp_##n##_0()=0; virtual void vp_##n##_1()=0; virtual void vp_##n##_2()=0; virtual void vp_##n##_3()=0;
#define VPAD16(n) VPAD4(n##_a) VPAD4(n##_b) VPAD4(n##_c) VPAD4(n##_d)

class IPanelDestroyable
{
public:
    VPAD16(0) VPAD16(1)
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0;
    virtual void v35() = 0; virtual void v36() = 0;
    virtual void Destroy128(int32 flags) = 0; // slot 37 = +0x128
};

struct TileViewPanelExRaw
{
    void*              vtable;      // +0x00
    uint8              m_pad08[0x2A0];
    IPanelDestroyable* m_pChild2A8; // +0x2A8
};

struct PDataItemDef
{
    uint8 m_data[0x30];
};

struct PDataItemDefPool
{
    PDataItemDef m_Items[2000]; // +0x00000 .. +0x17700
    uint64       m_nCount;      // +0x17700
};

struct NetCompFlushRaw
{
    uint8  m_pad00[0x258];
    void (*m_pfn258)(void*); // +0x258
    void (*m_pfn260)(void*); // +0x260
    void (*m_pfn268)(void*); // +0x268
    void (*m_pfn270)(void*); // +0x270
    uint8  m_pad278[0x74];
    uint32 m_nCnt2EC;        // +0x2EC
    uint32 m_nCnt2F0;        // +0x2F0
    uint32 m_nCnt2F4;        // +0x2F4
    uint32 m_nCnt2F8;        // +0x2F8
};

struct BytecodeMeta
{
    uint8  m_pad00[0x10];
    uint8* m_pBase10; // +0x10
};

struct BytecodeCtx
{
    BytecodeMeta* m_pMeta;     // +0x00
    uint8         m_pad08[0x10];
    uint8**       m_pCursor18; // +0x18
};

struct SendBufRaw
{
    uint8 m_Data[0x5140]; // +0x0000
    int32 m_nPos;         // +0x5140
    int32 m_nMax;         // +0x5144
};

struct CLC_PINTelemetryDataRaw
{
    uint8 m_pad00[0x20];
    int32 m_nVal20;     // +0x20
    uint8 m_pad24[0x44];
    void* m_pData68;    // +0x68
    uint8 m_pad70[8];
    int32 m_nLen78;     // +0x78
};

struct CClientSlotRaw
{
    uint8 m_pad00[0x3B0];
    int32 m_nSignonState; // +0x3B0
    uint8 m_pad3B4[0x4A4C0 - 0x3B4];
};
static_assert(sizeof(CClientSlotRaw) == 0x4A4C0, "CClientSlotRaw size");

extern "C" int32 g_nServerMode;
extern "C" int32 g_nMaxClients;
extern "C" CClientSlotRaw g_Clients[128];
extern "C" int32 g_nHostState;

struct NetSubRefRaw
{
    uint8  m_pad00[8];
    uint64 m_nOffset8; // +0x08
};

struct NetSubCtx
{
    const char* m_pStr00;  // +0x00
    const char* m_pEmpty08;// +0x08
    uint32      m_nVal10;  // +0x10
    uint32      m_nVal14;  // +0x14
    uint16      m_uVal18;  // +0x18
};

class INetworkStringTableRaw
{
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual int32 GetNumStrings18() = 0; // +0x18
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void ClearItem50(int32 idx) = 0; // +0x50
};

extern "C" INetworkStringTableRaw* g_pTrackedStringTable;
extern "C" uint8 g_TrackedStringTableStorage[64];

struct JobSlotRaw
{
    uint64 m_uVal;      // +0x00
    uint8  m_pad08[0x38];
};
static_assert(sizeof(JobSlotRaw) == 0x40, "JobSlotRaw size");

extern "C" uint64 g_PendingJobHandle;
extern "C" JobSlotRaw g_JobSlots[4096];

struct CClientJobRaw
{
    uint8  m_pad00[0x14C];
    int64  m_nVal14C;   // +0x14C
    uint8  m_pad154[8];
    uint8  m_bFlag15C;  // +0x15C
};

struct NetObj888Raw
{
    uint8  m_pad00[0x18];
    uint64 m_u18;        // +0x18
    uint64 m_u20;        // +0x20
    uint64 m_u28;        // +0x28
    uint32 m_u30;        // +0x30
    uint32 m_pad34;
    uint32 m_nHead38;    // +0x38
    uint32 m_pad3C;
    void*  m_pHead40;    // +0x40
    uint8  m_pad48[0x800];
    uint64 m_u848;       // +0x848
    uint8  m_pad850[0x20];
    uint64 m_u870;       // +0x870
    uint64 m_u878;       // +0x878
    uint64 m_u880;       // +0x880
    uint16 m_u888;       // +0x888
};

class ISchemeRaw
{
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual int32 GetFont18(const char* name, bool proportional) = 0; // +0x18
};

class CRenderTextureEditorRaw
{
public:
    VPAD16(0)
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0;
    virtual bool IsProportionalD8() = 0; // slot 27 = +0xD8
    VPAD4(7)
    VPAD16(2) VPAD16(3) VPAD16(4) VPAD16(5) VPAD16(6) VPAD16(7)
    VPAD16(8) VPAD16(9) VPAD16(10) VPAD16(11) VPAD16(12) VPAD16(13)
    VPAD16(14) VPAD16(15) VPAD16(16) VPAD16(17) VPAD16(18)
    virtual void v304() = 0; virtual void v305() = 0; virtual void v306() = 0;
    virtual void SetFont998(int32 font) = 0; // slot 307 = +0x998
};

struct NetVec32
{
    int32* m_pData;     // +0x00
    int64  m_nAlloc;    // +0x08
    int64  m_nGrowSize; // +0x10
    int32  m_nCount;    // +0x18
};

struct NetVecHolderRaw
{
    uint8    m_pad00[0x3C];
    int32    m_nField3C; // +0x3C
    NetVec32 m_Vec;      // +0x40
};

struct RFixedArrayRaw
{
    uint8 m_pad00[0x38];
    int32 m_nCapacity38; // +0x38
    uint8 m_pad3C[0x14];
    uint8 m_Lock50[0x28];// +0x50
};

class IMaterialRefTarget
{
public:
    VPAD4(0) VPAD4(1) VPAD4(2)
    virtual void IncrementRef60() = 0; // slot 12 = +0x60
    virtual void DecrementRef68() = 0; // slot 13 = +0x68
    virtual void v14() = 0; virtual void v15() = 0;
    VPAD16(1) VPAD4(2a) VPAD4(2b) VPAD4(2c)
    virtual bool IsErrorMaterial160() = 0; // slot 44 = +0x160
};

struct CMaterialReferenceRaw
{
    IMaterialRefTarget* m_pMat;     // +0x00
    bool                m_bIsError; // +0x08
};

class ITextureRefTarget
{
public:
    VPAD4(0) VPAD4(1) VPAD4(2)
    virtual void v12() = 0; virtual void v13() = 0;
    virtual void IncrementRef70(int32 v) = 0; // slot 14 = +0x70
    virtual void DecrementRef78(int32 v) = 0; // slot 15 = +0x78
    VPAD4(4) VPAD4(5) VPAD4(6)
    virtual void v28() = 0; virtual void v29() = 0;
    virtual void ReleaseF0() = 0; // slot 30 = +0xF0
};

struct CTextureReferenceRaw
{
    ITextureRefTarget* m_pTex; // +0x00
};

struct SnapshotHdrRaw
{
    int32 m_nVal00; // +0x00
    int32 m_nVal04; // +0x04
};

struct SnapshotEntryRaw
{
    uint8           m_pad00[8];
    SnapshotHdrRaw* m_pHdr08; // +0x08
};

struct SnapshotJobRaw
{
    int32             m_nVal00;   // +0x00
    int32             m_nVal04;   // +0x04
    int32             m_nVal08;   // +0x08
    int32             m_nVal0C;   // +0x0C
    SnapshotEntryRaw* m_pEntry10; // +0x10
    void*             m_pData18;  // +0x18
};
static_assert(sizeof(SnapshotJobRaw) == 0x20, "SnapshotJobRaw size");

class ISnapshotSink
{
public:
    VPAD4(0) VPAD4(1) VPAD4(2)
    virtual void v12() = 0;
    virtual void WriteSnapshot68(SnapshotEntryRaw* entry, void* data, int32 a, int32 b, bool flag) = 0; // slot 13 = +0x68
};

extern "C" SnapshotJobRaw g_SnapshotJobs[64];
extern "C" ISnapshotSink* g_pSnapshotSink;

struct SVC_PlaylistChangeRaw
{
    uint8 m_pad00[0x20];
    char  m_szName20[0x40]; // +0x20
};

extern "C" uint8 g_bChangeLevelFlag1;
extern "C" uint8 g_bChangeLevelFlag2;
extern "C" uint8 g_bChangeLevelFlag3;
extern "C" int32 g_nChangeLevelCount;
extern "C" char  g_szChangeLevelMap[0x104];

struct PartyStateRaw
{
    int32 m_nCount; // +0x00
};

extern "C" uint8 g_bPartyBlock1;
extern "C" int32 g_nPartyActiveState;
extern "C" uint8 g_bPartyBlock2;
extern "C" PartyStateRaw g_PartyState;
extern "C" uint8 g_nPartyStringIdx;
extern "C" const char* g_ppPartyStrings[16];
extern "C" void* g_pPartyJoinCtx;
extern "C" uint8 g_PartyMgrObj[64];

struct CurveEvalResult
{
    float* m_pVals; // +0x00
    float  m_w0;    // +0x08
    float  m_w1;    // +0x0C
    float  m_w2;    // +0x10
    float  m_w3;    // +0x14
};

struct HostConVarRaw
{
    uint8 m_pad00[0x6C];
    int32 m_nVal6C; // +0x6C
};

extern "C" HostConVarRaw* g_pHostShutdownVar;

struct SVC_DLCNotifyOwnershipRaw
{
    uint8   m_pad00[0x20];
    uint64  m_uMask20;  // +0x20
    uint16* m_pIds28;   // +0x28
    uint8   m_pad30[0x10];
    int32   m_nCount40; // +0x40
};

struct NetDecodeHdr
{
    uint8   m_pad00[0x10];
    uint32* m_pData10; // +0x10
};

struct NetDecodeCtx
{
    NetDecodeHdr* m_pHdr;                  // +0x00
    uint8         m_pad08[0x248];
    void (**m_ppFuncs250)(void*, uint32*); // +0x250
    uint8         m_pad258[0x30];
    uint32        m_aFuncIdx288[10];       // +0x288
    uint32        m_aOffsets2B0[23];       // +0x2B0
    int32         m_nDeferred30C;          // +0x30C
};

struct SendPropRaw
{
    int32 m_nType;          // +0x00
    uint8 m_pad04[0x6C];
    void* m_pDataTable70;   // +0x70
    uint8 m_pad78[0x10];
};
static_assert(sizeof(SendPropRaw) == 0x88, "SendPropRaw size");

struct SendTableRaw
{
    SendPropRaw* m_pProps;  // +0x00
    int32        m_nProps;  // +0x08
};

class IInputSystemBind
{
public:
    VPAD16(0) VPAD4(1a)
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0;
    virtual void v23() = 0; virtual void v24() = 0;
    virtual const char* ButtonCodeToStringC8(int32 code) = 0; // slot 25 = +0xC8
    virtual int32 StringToButtonCodeD0(const char* name) = 0; // slot 26 = +0xD0
};

extern "C" IInputSystemBind* g_pInputSystemBind;

class IClientPauseEnt
{
public:
    VPAD16(0) VPAD16(1) VPAD16(2) VPAD16(3)
    VPAD16(4) VPAD4(5a) VPAD4(5b)
    virtual void v88() = 0; virtual void v89() = 0; virtual void v90() = 0;
    virtual void v91() = 0; virtual void v92() = 0;
    virtual bool CheckPause2E8() = 0; // slot 93 = +0x2E8

    uint8 m_pad08[0x6268];
    int32 m_nCounter6270; // +0x6270
};

struct ServerEntListRaw
{
    uint8            m_pad00[0x3C040];
    IClientPauseEnt* m_pEnts[128]; // +0x3C040
};

struct ServerGameHolderRaw
{
    uint8             m_pad00[0x78];
    ServerEntListRaw* m_pList78; // +0x78
};

extern "C" ServerGameHolderRaw* g_pServerGameHolder;

struct CClientPauseSelf
{
    uint8  m_pad00[0x0C];
    uint16 m_uSlot0C; // +0x0C
};

struct CClientPauseMsg
{
    uint8  m_pad00[0x20];
    uint64 m_uVal20; // +0x20
};

struct PartyMemberRaw
{
    uint8  m_bValid;    // +0x00
    uint8  m_pad01[2];
    uint8  m_nPlatform; // +0x03
    uint8  m_pad04[0x104];
    uint64 m_uUid;      // +0x108
    uint8  m_pad110[0xC8];
};
static_assert(sizeof(PartyMemberRaw) == 0x1D8, "PartyMemberRaw size");

struct PartyCount64
{
    int32 m_nCount;
    int32 m_nPad;
};

extern "C" int32 g_nPartyEnabled;
extern "C" int32 g_nPartyMode;
extern "C" PartyCount64 g_PartyMemberCount;
extern "C" PartyMemberRaw g_PartyMembers[64];

struct ModelEntryD0
{
    uint8 m_pad00[0x70];
    int32 m_nVal70; // +0x70
    int32 m_nVal74; // +0x74
    uint8 m_pad78[0x58];
};
static_assert(sizeof(ModelEntryD0) == 0xD0, "ModelEntryD0 size");

struct ModelHdrRaw
{
    uint8  m_pad00[0xC0];
    uint32 m_nCountC0;  // +0xC0
    int32  m_nOffsetC4; // +0xC4
};

struct ModelExtPair
{
    int32         m_nIdx00;   // +0x00
    int32         m_pad04;
    ModelEntryD0* m_pEntry08; // +0x08
    uint64        m_pad10;    // +0x10
};
static_assert(sizeof(ModelExtPair) == 0x18, "ModelExtPair size");

struct ModelExtNode
{
    uint8  m_pad00[0xB0];
    int32* m_pArrB0; // +0xB0
    uint8  m_padB8[0x38];
};
static_assert(sizeof(ModelExtNode) == 0xF0, "ModelExtNode size");

struct ModelExtRaw
{
    uint8         m_pad00[0x08];
    ModelExtPair* m_pTable08; // +0x08
    uint8         m_pad10[0x58];
    ModelExtNode* m_pNodes68; // +0x68
};

struct ModelInfoRaw
{
    uint8        m_pad00[0x08];
    ModelHdrRaw* m_pHdr08; // +0x08
    ModelExtRaw* m_pExt10; // +0x10
};

#undef VPAD16
#undef VPAD4

// ============================================================================
// Matched Functions
// ============================================================================

// @decomp va=0x140302870 symbol=CEngineSingleUserFilter_MakeReliable status=cleaned name=CEngineSingleUserFilter::MakeReliable subsys=network
extern "C" DECOMP_NOINLINE void CEngineSingleUserFilter_MakeReliable(CEngineSingleUserFilterRaw* self)
{
    self->m_bReliable = true;
}

// @decomp va=0x140315020 symbol=CSystem_GetCurrentTime status=cleaned name=CSystem::GetCurrentTime subsys=network
extern "C" DECOMP_NOINLINE double CSystem_GetCurrentTime(void* self)
{
    return Plat_FloatTime();
}

// @decomp va=0x140353db0 symbol=CLC_AntiCheatChallenge_ReadFromBuffer status=cleaned name=CLC_AntiCheatChallenge::ReadFromBuffer subsys=network
extern "C" DECOMP_NOINLINE bool CLC_AntiCheatChallenge_ReadFromBuffer(CLC_AntiCheatChallengeRaw* self, bf_read_raw* buf)
{
    bf_read_ReadBytes(buf, self->m_Data, 0x400);
    return !buf->m_bOverflow;
}

// @decomp va=0x1402bb010 symbol=CEntityInfo_ScalarDeletingDtor status=cleaned name=CEntityInfo::ScalarDeletingDtor subsys=network
extern "C" DECOMP_NOINLINE void* CEntityInfo_ScalarDeletingDtor(VTableHolder* self, uint32 flags)
{
    self->vtable = &g_CEntityInfo_vftable;
    if (flags & 1)
        operator_delete_sized(self, 0x38);
    return self;
}

// @decomp va=0x1402bb040 symbol=CEntityReadInfo_ScalarDeletingDtor status=cleaned name=CEntityReadInfo::ScalarDeletingDtor subsys=network
extern "C" DECOMP_NOINLINE void* CEntityReadInfo_ScalarDeletingDtor(VTableHolder* self, uint32 flags)
{
    self->vtable = &g_CEntityInfo_vftable;
    if (flags & 1)
        operator_delete_sized(self, 0x48);
    return self;
}

// @decomp va=0x1402d0580 symbol=INetChannelHandler_ScalarDeletingDtor status=cleaned name=INetChannelHandler::ScalarDeletingDtor subsys=network
extern "C" DECOMP_NOINLINE void* INetChannelHandler_ScalarDeletingDtor(VTableHolder* self, uint32 flags)
{
    self->vtable = &g_INetChannelHandler_vftable;
    if (flags & 1)
        operator_delete_sized(self, 8);
    return self;
}

// @decomp va=0x1402d05b0 symbol=INetMessageHandler_ScalarDeletingDtor status=cleaned name=INetMessageHandler::ScalarDeletingDtor subsys=network
extern "C" DECOMP_NOINLINE void* INetMessageHandler_ScalarDeletingDtor(VTableHolder* self, uint32 flags)
{
    self->vtable = &g_INetMessageHandler_vftable;
    if (flags & 1)
        operator_delete_sized(self, 8);
    return self;
}

// @decomp va=0x140352480 symbol=CNetMessage_ToStringDefault status=cleaned name=shared_vfunc_352480 subsys=network
extern "C" DECOMP_NOINLINE const char* CNetMessage_ToStringDefault(CNetMessageBase* self)
{
    Q_snprintf(g_netMsgText, sizeof(g_netMsgText), "%s", self->GetName());
    return g_netMsgText;
}

// @decomp va=0x140355680 symbol=SVC_PlaylistOverrides_ToString status=cleaned name=SVC_PlaylistOverrides::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_PlaylistOverrides_ToString(CNetMessageBase* self)
{
    Q_snprintf(g_netMsgText, sizeof(g_netMsgText), "%s: playlist overrides", self->GetName());
    return g_netMsgText;
}

// @decomp va=0x1403553e0 symbol=CLC_SetPlaylistVarOverride_WriteToBuffer status=cleaned name=CLC_SetPlaylistVarOverride::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool CLC_SetPlaylistVarOverride_WriteToBuffer(CLC_SetPlaylistVarOverrideRaw* self, void* buf)
{
    bf_write_WriteString(buf, self->m_szVarName);
    bf_write_WriteString(buf, self->m_szVarValue);
    return true;
}

// @decomp va=0x14034f6e0 symbol=SendProxy_QAngles status=cleaned name=SendProxy_QAngles subsys=network
#pragma float_control(precise, on)
extern "C" DECOMP_NOINLINE void SendProxy_QAngles(const void* pProp, const void* pStruct, const float* pData, float* pOut, int iElement, int objectID)
{
    float x = pData[0] / 360.0f;
    pOut[0] = (x - crt_floorf(x)) * 360.0f;
    float y = pData[1] / 360.0f;
    pOut[1] = (y - crt_floorf(y)) * 360.0f;
    float z = pData[2] / 360.0f;
    pOut[2] = (z - crt_floorf(z)) * 360.0f;
}
#pragma float_control(precise, off)

// @decomp va=0x1403102d0 symbol=CServer_SetPaused status=cleaned name=CServer_SetPaused subsys=network
extern "C" DECOMP_NOINLINE void CServer_SetPaused(CServerPauseRaw* self, bool bPause)
{
    if (self->m_nState08 < 2)
        return;

    SVC_SetPauseMsg msg;
    self->m_nState08 = bPause ? 3 : 2;
    msg.m_bPaused = bPause;
    msg.m_bReliable = 1;
    msg.vtable = &g_SVC_SetPause_vftable;
    msg.m_pNetChan = nullptr;
    msg.m_nGroup = 2;
    CServer_BroadcastMessage(self, &msg, false, false);
    self->m_bFlagE8 = 0;
}

// @decomp va=0x1402c37a0 symbol=TileViewPanelEx_ScalarDeletingDtor status=cleaned name=vgui::TileViewPanelEx::ScalarDeletingDtor subsys=network
extern "C" DECOMP_NOINLINE void* TileViewPanelEx_ScalarDeletingDtor(TileViewPanelExRaw* self, uint32 flags)
{
    self->vtable = &g_TileViewPanelEx_vftable;
    if (self->m_pChild2A8)
        self->m_pChild2A8->Destroy128(1);
    PanelBase_Dtor(self);
    if (flags & 1)
        operator_delete_sized(self, 0x2B8);
    return self;
}

// @decomp va=0x1402c9140 symbol=CRenderTexturesListViewPanel_ScalarDeletingDtor status=cleaned name=CRenderTexturesListViewPanel::ScalarDeletingDtor subsys=network
extern "C" DECOMP_NOINLINE void* CRenderTexturesListViewPanel_ScalarDeletingDtor(TileViewPanelExRaw* self, uint32 flags)
{
    self->vtable = &g_TileViewPanelEx_vftable;
    if (self->m_pChild2A8)
        self->m_pChild2A8->Destroy128(1);
    PanelBase_Dtor(self);
    if (flags & 1)
        operator_delete_sized(self, 0x2D8);
    return self;
}

// @decomp va=0x14034f4f0 symbol=SendBuf_ReadBytes status=cleaned name=SendBuf_ReadBytes subsys=network
extern "C" DECOMP_NOINLINE int32 SendBuf_ReadBytes(SendBufRaw* self, void* dst, int32 count)
{
    int32 pos = self->m_nPos;
    int32 maxPos = self->m_nMax;
    if (pos + count > maxPos)
    {
        self->m_nPos = maxPos;
        return 0;
    }
    crt_memcpy(dst, self->m_Data + pos, count);
    self->m_nPos += count;
    return count;
}

// @decomp va=0x140351610 symbol=CLC_PINTelemetryData_WriteToBuffer status=cleaned name=CLC_PINTelemetryData::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool CLC_PINTelemetryData_WriteToBuffer(CLC_PINTelemetryDataRaw* self, bf_write_raw* buf)
{
    bf_write_WriteLong(buf, self->m_nVal20, 32);
    bf_write_WriteLong(buf, self->m_nLen78, 32);
    bf_write_WriteBits(buf, self->m_pData68, (int64)(self->m_nLen78 + 7) & ~7LL);
    return !buf->m_bOverflow;
}

// @decomp va=0x14034f7f0 symbol=SendProxy_AdjustRange status=cleaned name=SendProxy_AdjustRange subsys=network
#pragma float_control(precise, on)
extern "C" DECOMP_NOINLINE void SendProxy_AdjustRange(float* pMin, float* pMax, int32 flags, int32 nBits)
{
    if (flags & 4)
        return;
    if (flags & 0x10)
    {
        *pMin = (*pMax - *pMin) / (float)(1 << nBits) + *pMin;
    }
    else if (flags & 8)
    {
        *pMax = *pMax - (*pMax - *pMin) / (float)(1 << nBits);
    }
}
#pragma float_control(precise, off)

// @decomp va=0x1402bf870 symbol=Host_SetChangeLevel status=cleaned name=Host_SetChangeLevel subsys=network
extern "C" DECOMP_NOINLINE void Host_SetChangeLevel(const char* mapName, int32 count)
{
    g_bChangeLevelFlag1 = 1;
    g_bChangeLevelFlag2 = 0;
    g_bChangeLevelFlag3 = 1;
    if (count < 1)
        count = 1;
    else if (count > 100)
        count = 100;
    g_nChangeLevelCount = count;
    if (mapName)
    {
        crt_strncpy(g_szChangeLevelMap, mapName, sizeof(g_szChangeLevelMap));
        g_szChangeLevelMap[sizeof(g_szChangeLevelMap) - 1] = '\0';
    }
    else
    {
        g_szChangeLevelMap[0] = '\0';
    }
}

// @decomp va=0x1402c2870 symbol=Party_JoinPending status=cleaned name=Party_JoinPending subsys=network
extern "C" DECOMP_NOINLINE void Party_JoinPending()
{
    if (g_bPartyBlock1 || !g_nPartyActiveState || g_bPartyBlock2)
        return;
    if (g_PartyState.m_nCount > 0)
        Party_LeaveParty(&g_PartyState, true);
    Party_JoinInternal(g_PartyMgrObj, 0, g_ppPartyStrings[g_nPartyStringIdx], g_pPartyJoinCtx);
}

// @decomp va=0x1402fc1b0 symbol=Prop_EvalCurve status=cleaned name=Prop_EvalCurve subsys=network
#pragma float_control(precise, on)
extern "C" DECOMP_NOINLINE float Prop_EvalCurve(void* a, void* b, void* c)
{
    CurveEvalResult res;
    if (Prop_LookupCurve(a, b, c, &res))
        return res.m_w2 * res.m_pVals[1] + res.m_w0 * res.m_pVals[0] + res.m_w1 * res.m_pVals[2] + res.m_w3 * res.m_pVals[3];
    return res.m_w1 * res.m_pVals[1] + res.m_w0 * res.m_pVals[0];
}
#pragma float_control(precise, off)

// @decomp va=0x140356450 symbol=SVC_DLCNotifyOwnership_WriteToBuffer status=cleaned name=SVC_DLCNotifyOwnership::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool SVC_DLCNotifyOwnership_WriteToBuffer(SVC_DLCNotifyOwnershipRaw* self, bf_write_raw* buf)
{
    bf_write_WriteBits(buf, &self->m_uMask20, 64);
    for (int32 i = 0; i < self->m_nCount40; ++i)
        bf_write_WriteBits(buf, &self->m_pIds28[i], 16);
    return !buf->m_bOverflow;
}

