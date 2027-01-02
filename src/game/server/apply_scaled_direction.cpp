// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "mathlib/vector.h"

namespace
{
struct Physics
{
    struct Methods
    {
        void* slots[0xd8 / 8];
        float (*GetScale)(Physics*);
    }* methods;
};
struct Entity
{
    struct Methods
    {
        void* slots[0x8c8 / 8];
        void (*Apply)(Entity*, Vector*);
    }* methods;
    byte pad[0x3b8 - 8];
    Physics* physics;
};
extern "C" Vector g_vecDefault_167215060;
extern "C" void PreSetVec_140CD8070(Entity*, Vector*);
}

// @decomp va=0x140cd6ba0 symbol=ApplyScaledDirection_140CD6BA0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ApplyScaledDirection_140CD6BA0(Entity* self, void*, Vector* dir)
{
    Vector v{g_vecDefault_167215060.x, g_vecDefault_167215060.y, g_vecDefault_167215060.z};
    Physics* phys = self->physics;
    if (phys)
    {
        float s = phys->methods->GetScale(phys);
        v = dir->Scale(s);
    }
    PreSetVec_140CD8070(self, &v);
    self->methods->Apply(self, dir);
}
