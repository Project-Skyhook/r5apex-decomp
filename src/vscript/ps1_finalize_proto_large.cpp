// Source Engine vscript: SQFunctionProto::Finalize implementation.
#include "tier0/platform.h"

namespace
{
struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
};

struct Object
{
    u32 type;
    u32 flags;
    RefCounted* ref;

    FORCEINLINE void Null()
    {
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
        {
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
        }
    }
};

struct Local
{
    byte info[24];
    Object name;
    byte reserved[8];
};
struct Proto
{
    byte reserved[0xa8];
    int literalCount;
    Object* literals;
    byte pad[16];
    int functionCount;
    Object* functions;
    byte code[16];
    int localCount;
    Local* locals;
    int defaultCount;
    Object* defaults;
};
}

// @decomp va=0x141083fe0 symbol=FinalizeProto_141083FE0 status=cleaned name=SQFunctionProto::Finalize subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void FinalizeProto_141083FE0(Proto* proto)
{
    for (int i = 0; i < proto->functionCount; ++i)
        proto->functions[i].Null();
    for (int i = 0; i < proto->literalCount; ++i)
        proto->literals[i].Null();
    for (int i = 0; i < proto->localCount; ++i)
        proto->locals[i].name.Null();
    for (int i = 0; i < proto->defaultCount; ++i)
        proto->defaults[i].Null();
    proto->defaultCount = 0;
}
