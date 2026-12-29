// Server weapons: destroys a CVortexSphere instance.
// @decomp-ltcg
#include "tier0/platform.h"

namespace VortexSphere
{
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

struct Sphere
{
    void* methods;
    byte data[0xb48 - 8];
    Sphere* prev;
    Sphere* next;
    byte tail[0x18];
};

extern Sphere* head_14D4EDC08;
extern byte methods_1415A6B08[];
extern void DestroyBase_140CE49C0(Sphere*);
extern Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
extern void SizedDelete_1401B3280(void*, size_t);
}
using namespace VortexSphere;

// @decomp va=0x140fbf6c0 symbol=DestroyVortexSphere_140FBF6C0 status=cleaned name=CVortexSphere::Destroy subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Sphere* DestroyVortexSphere_140FBF6C0(Sphere* self, unsigned flags)
{
    Sphere* head = head_14D4EDC08;
    self->methods = methods_1415A6B08;
    if (head == self)
        head_14D4EDC08 = self->next;
    if (self->prev)
        self->prev->next = self->next;
    if (self->next)
        self->next->prev = self->prev;

    DestroyBase_140CE49C0(self);
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            if (!allocator_14D40B538)
                allocator_14D40B538 = Create_140462930();
            allocator_14D40B538->Free(self);
        }
        else
            SizedDelete_1401B3280(self, sizeof(Sphere));
    }
    return self;
}
