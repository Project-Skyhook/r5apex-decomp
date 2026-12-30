// @decomp-flags /fp:precise /Ob2
// StudioHdr sequence flag and activity index lookup helper.
#include "tier0/platform.h"

namespace
{
struct SeqDesc
{
    u8 pad_00[0x0c];
    u32 m_nFlags;           // +0x0c
    s32 m_nActivity;        // +0x10
    u8 pad_14[0xd0 - 0x14];
};
static_assert(sizeof(SeqDesc) == 0xd0, "SeqDesc size");

struct SeqDescWrap
{
    u8 pad_00[0x08];
    SeqDesc* m_pDesc;
    u8 pad_10[0x08];
};
static_assert(sizeof(SeqDescWrap) == 0x18, "SeqDescWrap size");

struct VirtualModel
{
    u8 pad_00[0x08];
    SeqDescWrap* m_pSeqs;   // +0x08
    u8 pad_10[0x20 - 0x10];
    s32 m_nNumSeq;          // +0x20
};

struct StudioHdrData
{
    u8 pad_00[0xc0];
    s32 m_nNumLocSeq;       // +0xc0
    s32 m_nLocSeqIndex;     // +0xc4
};

struct CStudioHdr
{
    u8 pad_00[0x08];
    StudioHdrData* m_pStudioHdr;
    VirtualModel* m_pVModel;
};

struct SeqNameEntry
{
    u8 pad_00[0x08];
    s32 m_nNameOffset;
};

struct ActivityTableEntry
{
    s32 m_nActivityId;
    s32 m_nPad;
};

}

extern "C" u8 g_ActivityTable_1657895E0[];
extern "C" ActivityTableEntry* g_ActivityEntries_1657892E8;
extern "C" SeqNameEntry* StudioHdr_GetAnimDesc(CStudioHdr* self, s32 seq);
extern "C" s32 ActivityTable_Find_140C95E10(void* table, const char* name);

// @decomp va=0x140b40390 symbol=CStudioHdr_CacheSeqActivity_140B40390 status=cleaned name=CStudioHdr_CacheSeqActivity subsys=particles
extern "C" DECOMP_NOINLINE void CStudioHdr_CacheSeqActivity_140B40390(CStudioHdr* self, s32 seq)
{
    SeqDesc* desc;
    if (!self->m_pVModel)
    {
        StudioHdrData* hdr = self->m_pStudioHdr;
        s32 idx = (static_cast<u32>(seq) < static_cast<u32>(hdr->m_nNumLocSeq)) ? seq : 0;
        desc = reinterpret_cast<SeqDesc*>(reinterpret_cast<u8*>(hdr) + hdr->m_nLocSeqIndex) + idx;
    }
    else
    {
        desc = self->m_pVModel->m_pSeqs[seq].m_pDesc;
    }

    desc->m_nFlags |= 0x1000u;

    const char* name;
    if (seq >= 0)
    {
        s32 numSeq = !self->m_pVModel ? self->m_pStudioHdr->m_nNumLocSeq : self->m_pVModel->m_nNumSeq;
        if (seq < numSeq)
        {
            SeqNameEntry* entry = StudioHdr_GetAnimDesc(self, seq);
            name = reinterpret_cast<const char*>(entry) + entry->m_nNameOffset;
            if (!name[0])
                return;
        }
        else
            name = "Unknown";
    }
    else
        name = "Unknown";

    s32 actIdx = ActivityTable_Find_140C95E10(g_ActivityTable_1657895E0, name);
    ActivityTableEntry* e = actIdx >= 0 ? &g_ActivityEntries_1657892E8[actIdx] : nullptr;
    desc->m_nActivity = e ? e->m_nActivityId : -1;
}
