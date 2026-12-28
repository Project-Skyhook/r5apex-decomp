#include "tier0/platform.h"

namespace
{
struct Sequence
{
    u64 reserved;
    void* descriptor;
    u64 extra;
};
struct VirtualModel
{
    u64 reserved;
    Sequence* sequences;
};
struct StudioHeader
{
    u8 reserved[0xc0];
    u32 sequenceCount;
    s32 sequenceOffset;
};
struct Model
{
    u64 reserved;
    StudioHeader* studio;
    VirtualModel* virtualModel;
};
struct AnimatedEntity
{
    u8 reserved[0xd08];
    float poseParameters[1];
};
}
extern "C" void ComputePose_1401D6000(Model*, void*, s32, float*);

// @decomp va=0x140b4d000 symbol=LookupSequenceAndPose_140B4D000 status=cleaned name=sub_140b4d000 subsys=particles
extern "C" DECOMP_NOINLINE void LookupSequenceAndPose_140B4D000(AnimatedEntity* pThis, Model* pHdr, s32 nSeq)
{
    void* pSeqDesc;
    if (!pHdr->virtualModel)
    {
        StudioHeader* pStudio = pHdr->studio;
        s32 nClamped = ((u32)nSeq < pStudio->sequenceCount) ? nSeq : 0;
        pSeqDesc = (u8*)pStudio + pStudio->sequenceOffset + (s64)nClamped * 0xD0;
    }
    else
    {
        pSeqDesc = pHdr->virtualModel->sequences[nSeq].descriptor;
    }
    ComputePose_1401D6000(pHdr, pSeqDesc, nSeq, pThis->poseParameters);
}
