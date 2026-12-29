// Server: constructs a trigger entity and sets its initial flags.
// @decomp-flags /d2SSAOptimizer-
// @decomp-flags /volatile:ms /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace TriggerInit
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


struct Trigger
{
    struct Methods
    {
        void* slots[284];
        void (*onChange)(Trigger*, u64*);
    }* volatile methods;
    byte pad1[0x50];
    short index;
    byte pad2[0x230 - 0x5a];
    int flags;
    byte pad3[0xb60 - 0x234];
    int handle, state;
    void* data;
    byte pad4[0x10];
    volatile int count;
    byte pad5[0x14];
    Output outputs[6];
    void* volatile entries[3];
    volatile int size;
    byte pad6[4];
    bool disabled;
    u64 filter;
    struct ScriptRef
    {
        unsigned type;
        void* value;
    } refs[2];
};
static_assert(offsetof(Trigger, filter) == 0xcb0, "Trigger flags offset");
struct EntityList
{
    byte reserved[0x78];
    short* changeFlags;
};
extern EntityList* list_14D4EC368;
extern Trigger::Methods methods_141537FF0;
extern void Construct_140CE3770(Trigger*, int);
}
using namespace TriggerInit;

// @decomp va=0x140e269a0 symbol=ConstructTrigger_140E269A0 status=cleaned name=ConstructTrigger subsys=server_and_world
extern "C" DECOMP_NOINLINE Trigger* ConstructTrigger_140E269A0(Trigger* trigger)
{
    Construct_140CE3770(trigger, 0);
    trigger->handle = -1;
    trigger->data = nullptr;
    trigger->state = 0;
    trigger->count = 0;
    trigger->methods = &methods_141537FF0;
    trigger->outputs[0].Init();
    trigger->outputs[1].Init();
    trigger->outputs[2].Init();
    trigger->outputs[3].Init();
    trigger->outputs[4].Init();
    trigger->outputs[5].Init();
    trigger->entries[0] = nullptr;
    trigger->entries[1] = nullptr;
    trigger->entries[2] = nullptr;
    trigger->size = 0;
    _ReadWriteBarrier();
    trigger->flags |= 0x40000;
    if (trigger->disabled)
    {
        short index = trigger->index;
        if (index != -1)
            _InterlockedOr16(list_14D4EC368->changeFlags + 32 + index, 0x200);
        trigger->disabled = false;
    }
    trigger->refs[0].value = nullptr;
    trigger->refs[0].type = 0x1000001;
    trigger->refs[1].value = nullptr;
    trigger->refs[1].type = 0x1000001;
    if (trigger->filter != 0x718c7)
    {
        trigger->methods->onChange(trigger, &trigger->filter);
        trigger->filter = 0x718c7;
    }
    return trigger;
}
