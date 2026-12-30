#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct PlayerAnimation
{
    byte reserved[0x1425];
    byte sequenceActive[0x9f];
    int sequence[54];
    float cycle[54];
};

extern "C" int Entity_GetSequenceActivity_1405FA690(PlayerAnimation*, int);
}


// @decomp va=0x14086e8f0 symbol=IsAnimationActive_14086E8F0 status=cleaned name=IsAnimationActive subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsAnimationActive_14086E8F0(PlayerAnimation* __restrict self, int index)
{
    int idInput = Entity_GetSequenceActivity_1405FA690(self, self->sequence[index]);
    unsigned idBits;
    _addcarry_u32(0, static_cast<unsigned>(idInput), 0, &idBits);
    int id = static_cast<int>(idBits);
    switch (id)
    {
    case 141:
    case 142:
    case 241:
    case 282:
    case 283:
    case 499:
    case 500:
    case 501:
    case 502:
    case 503:
    case 504:
    case 505:
    case 506:
    case 507:
    case 508:
    case 509:
    case 510:
    case 511:
    case 512:
    case 513:
    case 514:
    case 515:
    case 516:
    case 517:
    case 518:
    case 519:
    case 520:
    case 521:
    case 522:
    case 523:
    case 524:
    case 525:
    case 601:
    case 602:
    case 603:
    case 604:
    case 605:
    case 606:
    case 607:
    case 608:
    case 609:
    case 610:
    case 611:
    case 612:
    case 613:
    case 614:
    case 615:
    case 616:
    case 617:
    case 618:
    case 619:
    case 620:
    case 621:
    case 622:
    case 623:
    case 624:
    case 625:
    case 626:
    case 627:
    case 789:
    case 790:
        if (self->sequenceActive[index])
            return self->cycle[index] < 1.0f;
    }
    return false;
}

// @decomp va=0x14086e850 symbol=IsAnimationGroupActive_14086E850 status=cleaned name=IsAnimationGroupActive subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsAnimationGroupActive_14086E850(PlayerAnimation* self, int index)
{
    self = reinterpret_cast<PlayerAnimation*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<unsigned __int64>(self))));

    const int activity = Entity_GetSequenceActivity_1405FA690(self, self->sequence[index]);
    switch (activity)
    {
    case 802:
    case 803:
    case 804:
    case 806:
    case 807:
    case 809:
    case 810:
        if (!self->sequenceActive[index])
            return false;
        return self->cycle[index] < 1.0f;
    case 805:
    case 808:
    default:
        return false;
    }
}
