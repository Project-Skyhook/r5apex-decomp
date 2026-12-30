#include "game/shared/studio_sequence_group.h"

// @decomp va=0x140b41f40 symbol=GetSequenceGroup_140B41F40 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE int GetSequenceGroup_140B41F40(StudioAnimation::Model* model, int index)
{
    return StudioAnimation::SequenceGroup(model, index);
}
