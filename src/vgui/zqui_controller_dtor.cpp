// Destroys a VGUI AnimationController, freeing its sequences, panel buffers, and base panel.
#include "tier1/utl_buffer_purge.h"

namespace
{
struct List
{
    BufferCleanup::Buffer storage;
    int count;

    FORCEINLINE void Release()
    {
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }

    FORCEINLINE void Destroy()
    {
        count = 0;
        Release();
    }
};

struct AnimationController
{
    struct Methods* methods;
    byte base[0x278];
    List lists[3];
    u16 names[8];
    List sequences;
};

extern "C" Methods Methods_14136D7F8;
extern "C" void ClearPanelBuffers_140489ff0(List*);
extern "C" void Panel_Destroy_1404C3050(AnimationController*);
}

// @decomp va=0x140484b60 symbol=DestroyObject_140484B60 status=cleaned name=AnimationController_Dtor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DestroyObject_140484B60(AnimationController* self)
{
    self->methods = &Methods_14136D7F8;
    self->sequences.Destroy();
    self->lists[2].Destroy();
    self->lists[1].Destroy();
    auto& buffers = self->lists[0];
    ClearPanelBuffers_140489ff0(&buffers);
    buffers.Release();
    Panel_Destroy_1404C3050(self);
}
