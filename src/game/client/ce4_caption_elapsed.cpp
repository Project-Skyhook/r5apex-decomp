#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CCaptionSequencer::GetElapsedTime.
// ---------------------------------------------------------------------------

namespace
{
struct CaptionSequence
{
    byte reserved0[3];
    bool frozen;
    float begin;
    byte reserved1[8];
    float frameTime;
    float delay;
};

extern "C" double Plat_FloatTime_140466C00();
}

// @decomp va=0x140746590 symbol=CaptionSequence_Elapsed_140746590 status=cleaned name=CCaptionSequencer::GetElapsedTime subsys=client_entities
extern "C" DECOMP_NOINLINE float CaptionSequence_Elapsed_140746590(CaptionSequence* caption)
{
    if (!caption->frozen)
        return float(Plat_FloatTime_140466C00() - caption->delay - caption->begin);
    return caption->frameTime - caption->delay - caption->begin;
}

