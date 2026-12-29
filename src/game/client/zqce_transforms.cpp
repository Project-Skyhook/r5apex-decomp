// Client entities: updates transform hierarchy state on a controller.
#include "tier0/platform.h"
namespace ClientTransformUpdate
{
struct Vector
{
    float x, y, z;
    void Set(const Vector& v) { x=v.x; y=v.y; z=v.z; }
};
struct State
{
    byte reserved[0x118];
    Vector first, second;
};
struct Globals
{
    byte reserved[0x30];
    float time;
};
struct Controller
{
    struct Table
    {
        void* slots[16];
        void (*Update)(Controller*, Vector&, Vector&, float, void*);
    }* methods;
    void* reserved;
    State* state;
};
extern "C" Globals* g_GlobalVars_14171F448;
// @decomp va=0x14081e6a0 symbol=UpdateTransforms_14081E6A0 status=cleaned name=UpdateTransforms subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateTransforms_14081E6A0(Controller* self, void* context)
{
    Vector first = self->state->first;
    Vector second = self->state->second;
    self->methods->Update(self, first, second, g_GlobalVars_14171F448->time, context);
    self->state->first.Set(first);
    self->state->second.Set(second);
}
}
