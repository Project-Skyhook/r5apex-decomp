// Source Engine particles: SummarizeParticleOperators implementation.
#include "tier0/platform.h"

// @decomp-flags /fp:precise

namespace
{
struct OperatorSummary
{
    byte reserved[8];
    u32 firstAttributes;
    u32 secondAttributes;
    u32 firstContext;
    u32 commonAttributes;
    u32 secondWrites;
    u32 firstWrites;
    u64 readChannels;
    u64 writeChannels;
};

struct ParticleOperator
{
    virtual void Reserved00();
    virtual void Prepare(OperatorSummary*);
    virtual void Reserved10();
    virtual void Reserved18();
    virtual u32 GetWriteAttributes();
    virtual void Reserved28();
    virtual void Reserved30();
    virtual u32 GetReadAttributes();
    virtual u32 GetCommonAttributes();
    virtual u64 GetReadChannels();
    virtual void Reserved50();
    virtual void Reserved58();
    virtual u64 GetWriteChannels();
    virtual u32 GetContextAttributes();
    virtual void Reserved70();
    virtual void Reserved78();
    virtual void Reserved80();
    virtual void Reserved88();
    virtual void Reserved90();
    virtual void Reserved98();
    virtual void ReservedA0();
    virtual bool SupportsPass(bool);
    virtual void ReservedB0();
    virtual void ReservedB8();
    virtual void ReservedC0();
    virtual void ReservedC8();
    virtual void ReservedD0();
    virtual void ReservedD8();
    virtual void ReservedE0();
    virtual void ReservedE8();
    virtual void ReservedF0();
    virtual void ReservedF8();
    virtual void Reserved100();
    virtual void Reserved108();
    virtual void Reserved110();
    virtual void Reserved118();
    virtual void Reserved120();
    virtual void Reserved128();
    virtual void Reserved130();
    virtual bool HasContext();

    float timeOffset;
    byte reserved0C[4];
    float fadeInEnd;
    float fadeInStart;
    byte reserved18[8];
    float fadeOutStart, fadeOutEnd;
    byte reserved28[4];
    float strengthMin, strengthMax;
    byte reserved34[4];
    float scaleMin, scaleMax;
    int controlPoint;
    byte reserved44[4];
    bool hasDefaultStrength;
    bool hasContext;
    bool supportsFirstPass;
    bool supportsSecondPass;
};

struct OperatorList
{
    ParticleOperator** entries;
    byte reserved[0x10];
    int count;
};
}

// @decomp va=0x140b115a0 symbol=SummarizeParticleOperators_140B115A0 status=cleaned name=SummarizeParticleOperators subsys=particles
extern "C" DECOMP_NOINLINE void SummarizeParticleOperators_140B115A0(OperatorSummary* summary, int category, const OperatorList* operators)
{
    const s64 count = operators->count;
    if (count <= 0)
        return;

    s64 index = 0;
    do
    {
        ParticleOperator* op = operators->entries[index];
        op->Prepare(summary);
        op->hasDefaultStrength = op->timeOffset == 0.0f && op->fadeInStart == 0.0f && op->fadeInEnd == 0.0f &&
            op->fadeOutStart == 0.0f && op->fadeOutEnd == 0.0f && op->strengthMin == 1.0f &&
            op->strengthMax == 1.0f && op->scaleMax == 1.0f && op->scaleMin == 1.0f && op->controlPoint == -1;
        op->hasContext = op->HasContext();
        op->supportsFirstPass = op->SupportsPass(true);
        op->supportsSecondPass = op->SupportsPass(false);

        summary->commonAttributes |= op->GetCommonAttributes();
        summary->readChannels |= op->GetReadChannels();
        summary->writeChannels |= op->GetWriteChannels();
        switch (category)
        {
        case 2:
        case 3:
            summary->secondWrites |= op->GetWriteAttributes();
            summary->secondAttributes |= op->GetReadAttributes();
            break;
        case 1:
        case 6:
        case 7:
            summary->firstWrites |= op->GetWriteAttributes();
            // The first group also uses the common read and context masks.
        case 0:
            summary->firstAttributes |= op->GetReadAttributes();
            summary->firstContext |= op->GetContextAttributes();
            break;
        }

        if ((op->GetContextAttributes() | op->GetCommonAttributes()) & 0x800)
        {
            summary->firstContext |= 0x800;
            summary->secondAttributes |= 0x800;
        }
    } while (++index < count);
}
