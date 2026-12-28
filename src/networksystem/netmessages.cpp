#include "tier0/platform.h"

// ============================================================================
// Source Engine Network Messages & Channel Helpers
// ============================================================================

extern "C" int Q_snprintf(char* pDest, int maxLen, const char* pFormat, ...);
extern "C" void bf_write_WriteString(void* buf, const char* str);
extern "C" uint64 bf_read_ReadLongLong(void* buf);
extern "C" void bf_write_WritePlayerTAG(void* buf, const void* tag);
extern "C" void CClient_ApplyConVar(void* client, void* convar);
extern "C" void operator_delete_sized(void* ptr, size_t size);

extern "C" char g_netMsgText[4096];
extern "C" float g_flTickInterval;
extern "C" void* g_IConnectionlessPacketHandler_vftable;
extern "C" void* g_CEngineSingleUserFilter_vftable;

struct MemAllocator
{
    void* pad;
    void (*Free)(MemAllocator* self, void* ptr);
};

extern "C" MemAllocator g_pMemAllocSingleton;

// Base network message layout
class CNetMessage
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
    virtual const char* GetName() = 0;

    uint8 m_pad08[0x18];
};

struct bf_write_status
{
    uint8 m_pad00[0x14];
    bool  m_bOverflow;
};

struct SVC_PlaylistChange : CNetMessage
{
    char m_szPlaylist[1]; // +0x20
};

struct SVC_UseCachedPersistenceDefFile : CNetMessage
{
    uint64 m_defFileVersion; // +0x20
};

struct CLC_PlayerTAG : CNetMessage
{
    uint8 m_tagData[1]; // +0x20
};

struct ConVarPair
{
    char m_szName[0x104];
    char m_szValue[0x104];
};

struct NET_SetConVar : CNetMessage
{
    ConVarPair* m_pConVars; // +0x20
    uint8       m_pad28[0x10];
    int32       m_nCount;   // +0x38
};

struct SVC_Sounds : CNetMessage
{
    bool  m_bReliableSound; // +0x20
    int32 m_nLengthBits;    // +0x24
    int32 m_nTick;          // +0x28
};

struct SnapshotDelta
{
    int32 m_nCount;          // +0x00
    uint8 m_pad04[0x1C07C];
    void* m_pBuf0;           // +0x1C080
    void* m_pBuf1;           // +0x1C088
    void* m_pBuf2;           // +0x1C090
    void* m_pBuf3;           // +0x1C098
};

struct VTableHolder
{
    void* vtable;
};

// ============================================================================
// Matched Functions
// ============================================================================

// @decomp va=0x1403066b0 symbol=CClient_ProcessSetConVar status=cleaned name=CClient__ProcessSetConVar subsys=network
extern "C" DECOMP_NOINLINE bool CClient_ProcessSetConVar(uint8* self, uint8* msg)
{
    CClient_ApplyConVar(self - 8, msg + 0x20);
    return true;
}

// @decomp va=0x140355310 symbol=SVC_PlaylistChange_WriteToBuffer status=cleaned name=SVC_PlaylistChange::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool SVC_PlaylistChange_WriteToBuffer(SVC_PlaylistChange* self, void* buffer)
{
    bf_write_WriteString(buffer, self->m_szPlaylist);
    return true;
}

// @decomp va=0x140355200 symbol=SVC_UseCachedPersistenceDefFile_ReadFromBuffer status=cleaned name=SVC_UseCachedPersistenceDefFile::ReadFromBuffer subsys=network
extern "C" DECOMP_NOINLINE bool SVC_UseCachedPersistenceDefFile_ReadFromBuffer(SVC_UseCachedPersistenceDefFile* self, void* buffer)
{
    self->m_defFileVersion = bf_read_ReadLongLong(buffer);
    return true;
}

// @decomp va=0x140358120 symbol=CLC_PlayerTAG_WriteToBuffer status=cleaned name=CLC_PlayerTAG::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool CLC_PlayerTAG_WriteToBuffer(CLC_PlayerTAG* self, bf_write_status* buffer)
{
    bf_write_WritePlayerTAG(buffer, self->m_tagData);
    return !buffer->m_bOverflow;
}

// @decomp va=0x1402d05e0 symbol=IConnectionlessPacketHandler_ScalarDeletingDtor status=cleaned name=IConnectionlessPacketHandler::`scalar_deleting_destructor' subsys=network
extern "C" DECOMP_NOINLINE void* IConnectionlessPacketHandler_ScalarDeletingDtor(VTableHolder* self, uint32 flags)
{
    self->vtable = &g_IConnectionlessPacketHandler_vftable;
    if (flags & 1)
        operator_delete_sized(self, 0x08);
    return self;
}

// @decomp va=0x140302880 symbol=CEngineSingleUserFilter_VectorDeletingDtor status=cleaned name=CEngineSingleUserFilter::`vector_deleting_destructor' subsys=network
extern "C" DECOMP_NOINLINE void* CEngineSingleUserFilter_VectorDeletingDtor(VTableHolder* self, uint32 flags)
{
    self->vtable = &g_CEngineSingleUserFilter_vftable;
    if (flags & 1)
        operator_delete_sized(self, 0x10);
    return self;
}

// @decomp va=0x140359380 symbol=NET_SetConVar_ToString status=cleaned name=NET_SetConVar::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* NET_SetConVar_ToString(NET_SetConVar* self)
{
    const int count = self->m_nCount;
    Q_snprintf(g_netMsgText, sizeof(g_netMsgText), "%s: %i cvars, \"%s\"=\"%s\"",
        self->GetName(), count, self->m_pConVars[0].m_szName, self->m_pConVars[0].m_szValue);
    return g_netMsgText;
}

// @decomp va=0x14035a590 symbol=SVC_Sounds_ToString status=cleaned name=SVC_Sounds::ToString subsys=network
extern "C" DECOMP_NOINLINE const char* SVC_Sounds_ToString(SVC_Sounds* self)
{
    Q_snprintf(g_netMsgText, sizeof(g_netMsgText), "%s: time %f, %s bytes %i",
        self->GetName(), (float)self->m_nTick * g_flTickInterval,
        self->m_bReliableSound ? " reliable," : "", (self->m_nLengthBits + 7) >> 3);
    return g_netMsgText;
}

// @decomp va=0x140302540 symbol=SnapshotDelta_Free status=cleaned name=SnapshotDelta_Free subsys=network
extern "C" DECOMP_NOINLINE void SnapshotDelta_Free(SnapshotDelta* delta)
{
    if (delta->m_pBuf0)
        g_pMemAllocSingleton.Free(&g_pMemAllocSingleton, delta->m_pBuf0);
    if (delta->m_pBuf1)
        g_pMemAllocSingleton.Free(&g_pMemAllocSingleton, delta->m_pBuf1);
    if (delta->m_pBuf2)
        g_pMemAllocSingleton.Free(&g_pMemAllocSingleton, delta->m_pBuf2);
    if (delta->m_pBuf3)
        g_pMemAllocSingleton.Free(&g_pMemAllocSingleton, delta->m_pBuf3);

    delta->m_pBuf0 = NULL;
    delta->m_pBuf1 = NULL;
    delta->m_pBuf2 = NULL;
    delta->m_pBuf3 = NULL;
    delta->m_nCount = 0;
}
