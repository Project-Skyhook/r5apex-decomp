// Client beam entity initialization routine
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Beam
{
    void* vtable;
    void* reserved;
    void* renderable;
    void* networkable;
    void* thinkable;
    void* model;
    byte pad[0x8de - 0x30];
    u16 index;
    byte pad2[0xa04 - 0x8e0];
    float width;
    byte pad3[0x10];
    int flags;
    byte pad4[12];
    int handles[10];
    byte pad5[0xaa8 - 0xa50];
    int endEntity;
};
struct BeamList
{
    byte pad[0xc0018];
    long count;
    Beam* beams[1];
};
extern "C" byte g_EntityUpdateLists_167F60940[];
extern "C" void InitBase_1406161B0(Beam*);
extern "C" byte vtable_141445290[], vtable_14144A8C0[], vtable_14144C8B8[], vtable_14144A550[], vtable_14144A588[];
}

// @decomp va=0x1407eb130 symbol=InitBeam_1407EB130 status=cleaned name=InitBeam subsys=animation
extern "C" DECOMP_NOINLINE Beam* InitBeam_1407EB130(Beam* self)
{
    InitBase_1406161B0(self);
    self->vtable = vtable_141445290;
    self->renderable = vtable_14144A8C0;
    self->networkable = vtable_14144C8B8;
    self->thinkable = vtable_14144A550;
    self->model = vtable_14144A588;
    for (int i = 0; i < 10; ++i)
        self->handles[i] = -1;
    self->endEntity = -1;
    self->width = 1.0f;
    self->flags = 0;
    if (self->index == 0xffff)
    {
        auto& lists = *reinterpret_cast<BeamList*>(g_EntityUpdateLists_167F60940);
        int index = _InterlockedExchangeAdd(&lists.count, 1);
        lists.beams[_mm_cvtsi128_si32(_mm_cvtsi32_si128(index))] = self;
        self->index = u16(index);
    }
    return self;
}
