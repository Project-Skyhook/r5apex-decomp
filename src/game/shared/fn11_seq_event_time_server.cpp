// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"

namespace Fn11_FEAD30 {

struct mstudioevent_t {
    float m_cycle;      // +0x00
    union {
        u32 m_event32;
        struct {
            u16 m_pad04;
            u16 m_event16; // +0x06
        };
    };                  // +0x04
    u32 m_type;         // +0x08
    u8 pad0C[0x104];
};

struct mstudioseqdesc_t {
    u8 pad0[0x0C];
    u32 m_flags;        // +0x0C
    u8 pad10[0x08];
    int m_numevents;    // +0x18
    int m_eventindex;   // +0x1C
};

struct studiohdr_t {
    u8 pad0[0xC0];
    int m_numlocalseq;  // +0xC0
    int m_localseqidx;  // +0xC4
};

struct virtualmodel_t {
    u8 pad0[0x08];
    mstudioseqdesc_t** m_seqPtrs; // +0x08 (stride 0x18, offset +0x08)
};

struct CStudioHdr {
    u8 pad0[0x08];
    studiohdr_t* m_pStudioHdr;    // +0x08
    virtualmodel_t* m_pVModel;    // +0x10
};

struct IModelInfo {
    void* GetModel(int idx) {
        return (*(void* (**)(IModelInfo*, int))(*(uintptr_t*)this + 0x08))(this, idx);
    }
};

struct CBaseAnim {
    u8 pad0[0xDE];
    s16 m_modelIndex;       // +0xDE
    u8 padE0[0xC28];
    u8 m_poseParams[4];     // +0xD08
    u8 padD0C[0x2CC];
    CStudioHdr* m_pHdr;     // +0xFD8
};

extern "C" float sub_1401D6000(CStudioHdr* hdr, mstudioseqdesc_t* seq, int seqIdx, void* poseParams);
extern "C" void sub_140B401B0(mstudioseqdesc_t* seq);
extern "C" void sub_140B4F170(CBaseAnim* ent);
extern "C" IModelInfo* g_Global_14D4EC360;

static inline mstudioseqdesc_t* GetSeqDesc(CStudioHdr* hdr, int seq) {
    virtualmodel_t* vm = hdr->m_pVModel;
    if (!vm) {
        studiohdr_t* sh = hdr->m_pStudioHdr;
        int idx = ((u32)seq < (u32)sh->m_numlocalseq) ? seq : 0;
        return (mstudioseqdesc_t*)((u8*)sh + (s64)idx * 0xD0 + sh->m_localseqidx);
    }
    return *(mstudioseqdesc_t**)((u8*)vm->m_seqPtrs + (s64)seq * 0x18 + 8);
}

} // namespace Fn11_FEAD30

using namespace Fn11_FEAD30;

// Computes the earliest occurrence time of event 0x73 in the given sequence (server).
// @decomp va=0x140fead30 symbol=Func_140FEAD30 status=cleaned name=GetSequenceFirstEventTime_Server subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float Func_140FEAD30(CBaseAnim* self, int seq)
{
    if (!self->m_pHdr && g_Global_14D4EC360->GetModel(self->m_modelIndex))
        sub_140B4F170(self);

    if (!self->m_pHdr || !self->m_pHdr->m_pStudioHdr)
        return -1.0f;
    CStudioHdr* hdr = self->m_pHdr;

    mstudioseqdesc_t* desc = GetSeqDesc(hdr, seq);
    if (!(desc->m_flags & 0x2000))
        sub_140B401B0(desc);

    mstudioevent_t* events = (mstudioevent_t*)((u8*)desc + desc->m_eventindex);
    int numEvents = desc->m_numevents;
    const float maxVal = 3.402823466e+38f;
    float minCycle = maxVal;

    for (int i = 0; i < desc->m_numevents; ++i) {
        mstudioevent_t* e = events + i;
        u32 ev = (e->m_type & 0x400) ? e->m_event16 : e->m_event32;
        if (ev == 0x73) {
            float c = e->m_cycle;
            minCycle = (c < minCycle) ? c : minCycle;
        }
    }

    if (minCycle == maxVal)
        return -1.0f;

    mstudioseqdesc_t* desc2 = GetSeqDesc(hdr, seq);
    float rate = sub_1401D6000(hdr, desc2, seq, self->m_poseParams);
    if (rate <= 0.0f)
        return -1.0f;

    return (1.0f / rate) * minCycle;
}
