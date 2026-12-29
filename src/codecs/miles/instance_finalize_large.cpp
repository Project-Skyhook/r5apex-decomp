// Source Engine vscript (codecs/miles): SQInstance::Finalize teardown helper.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Class : RefCounted { u8 padding[0x50]; u32 count; };
struct Instance
{
    u8 reserved[0x40];
    RefCounted* delegate;
    Class* type;
    u8 gap[0x18];
    Value fields[1];
};
static_assert(offsetof(Class, count) == 0x60, "class layout");
}

// @decomp va=0x1410685f0 symbol=Miles_FinalizeInstance_1410685F0 status=cleaned name=SQInstance::Finalize subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_FinalizeInstance_1410685F0(Instance* self)
{
    if (!self->type)
        return;

    u32 count = self->type->count;
    if (--self->type->refs == 0)
        self->type->Release();
    self->type = nullptr;

    for (u32 i = 0; i < count; ++i)
    {
        Value& slot = self->fields[i];
        u32 ref;
        _addcarry_u32(0, slot.type & 0x08000000, 0, &ref);
        slot.tag = 0x01000001;
        if (ref)
        {
            RefCounted* old = slot.object;
            slot.object = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
            slot.object = nullptr;
    }

    if (self->delegate)
    {
        if (--self->delegate->refs == 0)
            self->delegate->Release();
        self->delegate = nullptr;
    }
    self->delegate = nullptr;
}
