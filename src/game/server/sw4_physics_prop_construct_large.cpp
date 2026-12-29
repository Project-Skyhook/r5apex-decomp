// Server construct physics prop.
// @decomp-flags /volatile:ms /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace PhysicsProp
{
extern void* outputMethods_1414DA970;
struct Output
{
    void** volatile methods;
    volatile int value;
    byte data[12];
    volatile int handle;
    volatile int type;
    void* actions;
    FORCEINLINE void Init(void** table = &outputMethods_1414DA970)
    {
        value = 0;
        handle = -1;
        type = 0;
        methods = table;
    }
};


struct Prop
{
    struct Methods
    {
        void* slots[307];
        void (*change)(Prop*, int*);
    }* methods;
    byte pad1[0x50];
    volatile short index;
    byte pad2[0x230 - 0x5a];
    int flags;
    byte pad3[0x11f0 - 0x234];
    void** secondary;
    byte pad4[0x1278 - 0x11f8];
    int mode;
    byte pad5[0x12f0 - 0x127c];
    void** physics;
    Output outputs[6];
    int reserved;
    float axis[3];
    byte pad6[0x1411 - 0x13f8];
    bool enabled;
    byte pad7[6];
    volatile bool active;
    volatile int state, time;
    short pad8;
    bool rolling;
    int sound;
    volatile int count;
    volatile bool hidden;
    int first[3], second[3];
    volatile bool initialized;
};
static_assert(offsetof(Prop, initialized) == 0x144c, "Physics prop field layout");
struct EntityList
{
    byte pad[0x78];
    short* flags;
};
extern EntityList* list_14D4EC368;
extern Prop::Methods methods_141552B98;
extern void* secondary_1415414B0;
extern void* physics_14153EC08;
extern void Construct_140DF1C80(Prop*);

static FORCEINLINE void Dirty(Prop* prop)
{
    short index = prop->index;
    if (index != -1)
        _InterlockedOr16(list_14D4EC368->flags + 32 + index, 0x200);
}
}
using namespace PhysicsProp;

// @decomp va=0x140dfe030 symbol=ConstructPhysicsProp_140DFE030 status=cleaned name=ConstructPhysicsProp subsys=server_and_world
extern "C" DECOMP_NOINLINE Prop* ConstructPhysicsProp_140DFE030(Prop* prop)
{
    Construct_140DF1C80(prop);
    prop->methods = &methods_141552B98;
    prop->secondary = &secondary_1415414B0;
    prop->physics = &physics_14153EC08;
    prop->outputs[0].Init();
    prop->outputs[1].Init();
    prop->outputs[2].Init();
    prop->outputs[3].Init();
    prop->outputs[4].Init();
    prop->outputs[5].Init();
    prop->active = false;
    prop->state = 0;
    prop->count = 0;
    prop->first[0] = prop->first[1] = prop->first[2] = 0;
    prop->second[0] = prop->second[1] = prop->second[2] = 0;
    prop->initialized = true;
    if (prop->mode)
    {
        prop->methods->change(prop, &prop->mode);
        prop->mode = 0;
    }
    prop->hidden = false;
    prop->axis[0] = 1.0f;
    prop->axis[1] = prop->axis[2] = 0;
    prop->enabled = true;
    if (prop->sound)
    {
        Dirty(prop);
        prop->sound = 0;
    }
    prop->time = 0;
    if (prop->rolling)
    {
        Dirty(prop);
        prop->rolling = false;
    }
    prop->flags |= 0x8000000;
    return prop;
}
