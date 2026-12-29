// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine particles: SetHighlightParameterA, SetHighlightParameterB, and SetHighlightParameterC implementations.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct DirtyList
{
    byte reserved[0x40];
    volatile short flags[65536];
};

struct Server
{
    byte reserved[0x78];
    DirtyList* dirty;
};

extern "C" Server* g_Server_14D4EC368;

struct Entity
{
    byte reserved[0x58];
    short index;
    byte padding[0xcfd - 0x5a];
    volatile bool suppressNotifications;


    FORCEINLINE void MarkDirty()
    {
        short id = index;
        if (id != -1)
            _InterlockedOr16(&g_Server_14D4EC368->dirty->flags[id], 0x200);
    }
};

struct Highlight
{
    byte reserved[8];
    int index;
    byte padding[0x28 - 0xc];
    Entity* volatile owner;
};

extern "C" void Notify_140B5DFD0(Entity*, int);

template<unsigned Offset>
FORCEINLINE void SetParameter(Highlight* highlight, float value)
{
    ptrdiff_t index = highlight->index;
    Entity* owner = highlight->owner;
    float* values = reinterpret_cast<float*>(reinterpret_cast<byte*>(owner) + Offset);
    if (values[index] != value)
    {
        owner->MarkDirty();
        values[index] = value;
        Entity* target = highlight->owner;
        if (!target->suppressNotifications)
            Notify_140B5DFD0(target, 8);
    }
}
}

// @decomp va=0x140b42670 symbol=SetHighlightParameterA_140B42670 status=cleaned name=SetHighlightParameterA subsys=particles
extern "C" DECOMP_NOINLINE void SetHighlightParameterA_140B42670(Highlight* highlight, float value)
{
    SetParameter<0x1498>(highlight, value);
}

// @decomp va=0x140b426e0 symbol=SetHighlightParameterB_140B426E0 status=cleaned name=SetHighlightParameterB subsys=particles
extern "C" DECOMP_NOINLINE void SetHighlightParameterB_140B426E0(Highlight* highlight, float value)
{
    SetParameter<0x1504>(highlight, value);
}

// @decomp va=0x140b42750 symbol=SetHighlightParameterC_140B42750 status=cleaned name=SetHighlightParameterC subsys=particles
extern "C" DECOMP_NOINLINE void SetHighlightParameterC_140B42750(Highlight* highlight, float value)
{
    SetParameter<0x1528>(highlight, value);
}
