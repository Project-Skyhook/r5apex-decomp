// Source Engine: Network String Tables, Recipient Filters, and CNetChan

#include "tier0/platform.h"

// ============================================================================
// Types & external declarations
// ============================================================================

struct INetworkStringTable
{
    virtual ~INetworkStringTable() {}                         // +0x00
    virtual const char* GetTableName() const = 0;             // +0x08
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void SetAllowClientSideAddString(bool state) = 0; // +0xc8
};

struct CNetworkStringTableContainer
{
    virtual void                 Slot00() = 0;                        // +0x00
    virtual void                 Slot01() = 0;                        // +0x08
    virtual void                 Slot02() = 0;                        // +0x10
    virtual void                 Slot03() = 0;                        // +0x18
    virtual INetworkStringTable* GetTable(int stringTable) const = 0; // +0x20

    u8                    m_pad08[0x10]; // +0x08
    INetworkStringTable** m_pTables;     // +0x18
    u64                   m_pad20[2];    // +0x20
    int                   m_nTableCount; // +0x30
};

struct CNetworkStringDictEntry
{
    u64         m_pad00[2];  // +0x00
    const char* m_pString;   // +0x10
    u64         m_pad18[2];  // +0x18
    u64         m_nLength;   // +0x28
    u64         m_pad30;     // +0x30
    u8          m_item[0x10];// +0x38..0x47 (72 bytes total)
};

struct CNetworkStringDict
{
    void**                   m_vtable;         // +0x00
    bool                     m_bUseDictionary; // +0x08
    u8                       m_pad09[7];       // +0x09
    u8                       m_dictTree[8];    // +0x10
    CNetworkStringDictEntry* m_pElements;      // +0x18
};

struct CRecipientEntry
{
    int  m_nEntityIndex;
    bool m_bSuppressed;
    u8   m_pad[3];
};

struct CEngineRecipientFilter
{
    void**           m_vtable;          // +0x00
    u64              m_pad08;           // +0x08
    CRecipientEntry* m_pRecipients;     // +0x10
    u64              m_pad18[2];        // +0x18
    int              m_nRecipientCount; // +0x28
};

struct ConVarInt_t
{
    u8  m_pad[0x6C];
    int m_nValue;
};

struct CNetChan
{
    u8     m_pad00[0xF0];
    double m_flNextPacketTime; // +0x00F0
    u8     m_padF8[0xA8];
    int    m_nChokedPackets;   // +0x01A0
    u8     m_pad1A4[0x190C];
    int    m_Socket;           // +0x1AB0
};

extern "C" {
extern void         NetworkStringDict_PurgeTree(void* pTree);
extern ConVarInt_t* net_queued_packet_thread;
extern double       net_time;
extern bool         NetChan_ShouldThrottle(CNetChan* self, CNetChan* other);
}

// ============================================================================
// CEngineRecipientFilter
// ============================================================================

// @decomp va=0x1401fd920 symbol=CEngineRecipientFilter_GetRecipientDistance status=cleaned name=CEngineRecipientFilter::GetRecipientDistance subsys=engine_core
extern "C" DECOMP_NOINLINE int CEngineRecipientFilter_GetRecipientDistance(void* /*self*/)
{
    return 0xFFFF;
}

// @decomp va=0x14021dc60 symbol=CEngineRecipientFilter_IsRecipientSuppressed status=cleaned name=CEngineRecipientFilter::IsRecipientSuppressed subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineRecipientFilter_IsRecipientSuppressed(const CEngineRecipientFilter* self, int slot)
{
    return self->m_pRecipients[slot].m_bSuppressed;
}

// @decomp va=0x14021dc40 symbol=CEngineRecipientFilter_GetRecipientIndex status=cleaned name=CEngineRecipientFilter::GetRecipientIndex subsys=engine_core
extern "C" DECOMP_NOINLINE int CEngineRecipientFilter_GetRecipientIndex(const CEngineRecipientFilter* self, int slot)
{
    if (slot < 0 || slot >= self->m_nRecipientCount)
        return -1;
    return self->m_pRecipients[slot].m_nEntityIndex;
}

// ============================================================================
// CNetworkStringDict
// ============================================================================

// @decomp va=0x14025bbf0 symbol=CNetworkStringDict_Purge status=cleaned name=CNetworkStringDict::Purge subsys=engine_core
extern "C" DECOMP_NOINLINE void CNetworkStringDict_Purge(CNetworkStringDict* self)
{
    NetworkStringDict_PurgeTree(&self->m_dictTree);
}

// @decomp va=0x14025c010 symbol=CNetworkStringDict_Element status=cleaned name=CNetworkStringDict::Element subsys=engine_core
extern "C" DECOMP_NOINLINE void* CNetworkStringDict_Element(CNetworkStringDict* self, u16 index)
{
    return &self->m_pElements[index].m_item;
}

// @decomp va=0x14025bc00 symbol=CNetworkStringDict_String status=cleaned name=CNetworkStringDict::String subsys=engine_core
extern "C" DECOMP_NOINLINE const char* CNetworkStringDict_String(const CNetworkStringDict* self, u16 index)
{
    const CNetworkStringDictEntry* entry = &self->m_pElements[index];
    if (!entry->m_nLength)
        return "";
    return entry->m_pString;
}

// ============================================================================
// CNetworkStringTableContainer
// ============================================================================

// @decomp va=0x14025e670 symbol=CNetworkStringTableContainer_GetTable status=cleaned name=CNetworkStringTableContainer::GetTable subsys=engine_core
extern "C" DECOMP_NOINLINE INetworkStringTable* CNetworkStringTableContainer_GetTable(const CNetworkStringTableContainer* self, int stringTable)
{
    if (stringTable < 0 || stringTable >= self->m_nTableCount)
        return NULL;
    return self->m_pTables[stringTable];
}

// @decomp va=0x14025e260 symbol=CNetworkStringTableContainer_SetAllowClientSideAddString status=cleaned name=CNetworkStringTableContainer::SetAllowClientSideAddString subsys=engine_core
extern "C" DECOMP_NOINLINE void CNetworkStringTableContainer_SetAllowClientSideAddString(
    CNetworkStringTableContainer* self,
    INetworkStringTable* pTable,
    bool bAllowClientSideAddString)
{
    for (int i = 0; i < self->m_nTableCount; ++i)
    {
        INetworkStringTable* t = self->GetTable(i);
        if (t == pTable)
        {
            t->SetAllowClientSideAddString(bAllowClientSideAddString);
            return;
        }
    }
}

// ============================================================================
// CNetChan
// ============================================================================

// @decomp va=0x14025fe40 symbol=CNetChan_CanPacket status=cleaned name=CNetChan::CanPacket subsys=engine_core
extern "C" DECOMP_NOINLINE bool CNetChan_CanPacket(CNetChan* self)
{
    if (self->m_Socket == 1 && net_queued_packet_thread->m_nValue == 0)
        return true;

    if (!NetChan_ShouldThrottle(self, self))
    {
        if (self->m_nChokedPackets > 0)
            return false;

        return (net_time + (double)0.016f) > self->m_flNextPacketTime;
    }
    return false;
}
