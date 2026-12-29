// Server construct prop.
// @decomp-flags /volatile:ms /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerProp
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
    byte pad2[0xe0 - 0x5a];
    byte color[4];
    byte pad3[0x5bc - 0xe4];
    volatile float start, reserved, end;
    byte pad4[0x11f0 - 0x5c8];
    void** secondary;
    Output outputs[3];
    int unused1[2], mode, unused2[2], handle;
    byte pad5[0x12d4 - 0x1288];
    int state, owner, unused3[2], flags;
    int handles[2], unused4;
    bool active;
    int count;
    void* entries[3];
    int size, unused5, frame;
    byte pad6[0x1390 - 0x1324];
    volatile bool enabled;
    volatile int unused6, first, second, type;
};
static_assert(offsetof(Prop, type) == 0x13a0, "Prop field layout");
struct EntityList
{
    byte pad[0x78];
    short* flags;
};
extern EntityList* list_14D4EC368;
extern Prop::Methods methods_14155BDE8, methods_141547BC8, methods_14153B960;
extern void* secondary_14154CEE8, *secondary_141564728, *secondary_14153EC50;
extern void* output_141526F10;
extern void Construct_140CC4A10(Prop*);
extern void Construct_140DF1C80(Prop*);
extern void Construct_140DF8510(Prop*);
extern int propCount_14D4ECEF0;
extern bool transparent_14D4EBF4D;

static FORCEINLINE void Dirty(Prop* prop)
{
    short index = prop->index;
    if (index != -1)
        _InterlockedOr16(list_14D4EC368->flags + 32 + index, 0x200);
}
}
using namespace ServerProp;

// @decomp va=0x140df1c80 symbol=ConstructProp_140DF1C80 status=cleaned name=ConstructProp subsys=server_and_world
extern "C" DECOMP_NOINLINE Prop* ConstructProp_140DF1C80(Prop* prop)
{
    Construct_140CC4A10(prop);
    prop->methods = &methods_14155BDE8;
    prop->secondary = &secondary_14154CEE8;
    prop->outputs[0].Init();
    prop->outputs[1].Init(&output_141526F10);
    prop->outputs[2].Init(&output_141526F10);
    prop->handle = -1;
    prop->state = 0;
    prop->owner = -1;
    prop->handles[0] = prop->handles[1] = -1;
    prop->start = -1.0f;
    if (prop->end != -1.0f)
    {
        Dirty(prop);
        prop->end = -1.0f;
    }
    prop->flags = 0;
    _ReadWriteBarrier();
    if (prop->mode != 1)
    {
        prop->methods->change(prop, &prop->mode);
        prop->mode = 1;
    }
    return prop;
}
