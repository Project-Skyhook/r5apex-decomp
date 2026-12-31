#include "tier0/pointer_bits.h"
// @decomp-flags /volatile:ms /fp:precise
// @decomp-remove-flags /fp:fast
#include "game/server/weapon_clip_network.h"
#include <intrin.h>

namespace ServerProp
{
extern "C" void* outputMethods_1414DA970;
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
    union { unsigned char color[4]; unsigned packedColor; };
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
    int unused6, first, second, type;
};
static_assert(offsetof(Prop, type) == 0x13a0, "Prop field layout");
using NetworkScript::g_entityList_14D4EC368;
extern "C" Prop::Methods methods_14155BDE8, methods_141547BC8, methods_14153B960;
extern "C" void* secondary_14154CEE8, *secondary_141564728, *secondary_14153EC50;
extern "C" void* output_141526F10;
extern "C" void Construct_140CC4A10(Prop*);
extern "C" int propCount_14D4ECEF0;
extern "C" bool transparent_14D4EBF4D;

static FORCEINLINE void Dirty(Prop* prop)
{
    short index = prop->index;
    if (index != -1)
        _InterlockedOr16(g_entityList_14D4EC368->flags + 32 + index, 0x200);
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

// @decomp va=0x140df8510 symbol=ConstructProp_140DF8510 status=cleaned name=ConstructProp subsys=server_and_world
extern "C" DECOMP_NOINLINE Prop* ConstructProp_140DF8510(Prop* prop)
{
    ConstructProp_140DF1C80(prop);
    prop->methods = &methods_141547BC8;
    prop->secondary = &secondary_141564728;
    prop->entries[0] = nullptr;
    prop->entries[1] = nullptr;
    prop->entries[2] = nullptr;
    prop->size = 0;
    prop->count = 0;
    prop->frame = 0;
    if (prop->active)
    {
        Dirty(prop);
        prop->active = false;
    }
    ++propCount_14D4ECEF0;
    return prop;
}

// @decomp va=0x140dfb330 symbol=ConstructProp_140DFB330 status=cleaned name=ConstructProp subsys=server_and_world
extern "C" DECOMP_NOINLINE Prop* ConstructProp_140DFB330(Prop* prop)
{
    ConstructProp_140DF8510(prop);
    prop->methods = &methods_14153B960;
    prop->secondary = &secondary_14153EC50;
    prop->enabled = false;
    Dirty(prop);
    prop->first = 0;
    _ReadBarrier();
    Dirty(prop);
    prop->second = 0;
    _ReadBarrier();
    Dirty(prop);
    prop->type = 4;
    _ReadBarrier();
    Dirty(prop);
    if (transparent_14D4EBF4D && (prop->color[0] != 255 || prop->color[1] != 255 ||
        prop->color[2] != 255 || prop->color[3] != 0))
    {
        Dirty(prop);
        PointerOps::ThroughCarry(prop)->packedColor = 0xffffff;
    }
    return prop;
}
