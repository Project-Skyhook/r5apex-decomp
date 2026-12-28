#include "tier0/platform.h"

namespace AIRegistration
{
struct Arguments
{
    int* memory;
    s64 capacity;
    s64 growSize;
    int count;
};

struct Signature
{
    u8 reserved[0x3c];
    int returnType;
    union
    {
        Arguments args;
        struct
        {
            u8 reserved40[16];
            s64 argumentGrowth;
        };
    };
};

extern void EnsureCapacity_140317430(Arguments*, int);
extern void Grow_1401E9C50(Arguments*, s64);

static FORCEINLINE void Append(Arguments& args, int type)
{
    const int index = args.count;
    const s64 extra = s64(index + 1) - args.capacity;
    int count = index;
    if (extra > 0)
    {
        Grow_1401E9C50(&args, extra);
        count = args.count;
    }
    args.count = count + 1;
    args.memory[index] = type;
}

template<class... Types>
static FORCEINLINE void Initialize(Signature* signature, int result, Types... types)
{
    signature->returnType = result;
    signature->argumentGrowth = 1;
    EnsureCapacity_140317430(&signature->args, sizeof...(types));
    int unused[] = { (Append(signature->args, types), 0)... };
    (void)unused;
}
}

// @decomp va=0x140f369d0 symbol=AI_InitScriptSignature_140f369d0 status=cleaned name=sub_140f369d0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_InitScriptSignature_140f369d0(AIRegistration::Signature* signature)
{
    AIRegistration::Initialize(signature, 6, 3, 1, 5, 1, 1, 6);
}

// @decomp va=0x140f368d0 symbol=AI_InitScriptSignature_140f368d0 status=cleaned name=sub_140f368d0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_InitScriptSignature_140f368d0(AIRegistration::Signature* signature)
{
    AIRegistration::Initialize(signature, 6, 5, 1, 1, 6);
}

// @decomp va=0x140f36cb0 symbol=AI_InitScriptSignature_140f36cb0 status=cleaned name=sub_140f36cb0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_InitScriptSignature_140f36cb0(AIRegistration::Signature* signature)
{
    AIRegistration::Initialize(signature, 0, 34, 6, 1);
}

// @decomp va=0x140f36830 symbol=AI_InitScriptSignature_140f36830 status=cleaned name=sub_140f36830 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_InitScriptSignature_140f36830(AIRegistration::Signature* signature)
{
    AIRegistration::Initialize(signature, 0, 3, 6);
}

// @decomp va=0x140f36c10 symbol=AI_InitScriptSignature_140f36c10 status=cleaned name=sub_140f36c10 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_InitScriptSignature_140f36c10(AIRegistration::Signature* signature)
{
    AIRegistration::Initialize(signature, 0, 13, 3);
}
