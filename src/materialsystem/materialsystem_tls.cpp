// CMaterialSystem thread-local state accessors
#include "tier0/platform.h"
#include <intrin.h>

namespace MaterialDispatch
{
struct Context;
struct Methods
{
    void (*addRef)(Context*);
    void* reserved[25];
    u64 (*slot26)(Context*, u64, u64, u64);
    void* reserved2[137];
    u64 (*slot164)(Context*);
    void* reserved3[27];
    u64 (*slot192)(Context*);
};

struct Context
{
    Methods* methods;
};

extern "C" int ContextMode_14171A9B4;

template<typename T, size_t Offset>
static FORCEINLINE T& Local()
{
    auto* slots = reinterpret_cast<u64*>(__readgsqword(0x58));
    u64 offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(Offset));
    const u64 block = slots[0];
    return *reinterpret_cast<T*>(offset + block);
}

static FORCEINLINE Context*& ThreadContext()
{
    return Local<Context*, 0x18>();
}
}

using namespace MaterialDispatch;

// @decomp va=0x1403ba500 symbol=MaterialSystem_vfunc_125 status=cleaned name=CMaterialSystem::vfunc_125 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE u64 MaterialSystem_vfunc_125(void*, u64 a, u64 b, u64 c)
{
    auto* context = ThreadContext();
    return context->methods->slot26(context, a, b, c);
}

// @decomp va=0x1403ba520 symbol=MaterialSystem_vfunc_180 status=cleaned name=CMaterialSystem::vfunc_180 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE u64 MaterialSystem_vfunc_180(void*)
{
    auto* context = ThreadContext();
    return context->methods->slot164(context);
}

// @decomp va=0x1403ba540 symbol=MaterialSystem_vfunc_181 status=cleaned name=CMaterialSystem::vfunc_181 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE u64 MaterialSystem_vfunc_181(void*)
{
    auto* context = ThreadContext();
    return context->methods->slot192(context);
}

// @decomp va=0x1403bd290 symbol=MaterialSystem_vfunc_24 status=cleaned name=CMaterialSystem::vfunc_24 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MaterialSystem_vfunc_24(void*, bool enabled)
{
    Local<bool, 0x30>() = enabled;
}

// @decomp va=0x1403bd480 symbol=MaterialSystem_vfunc_126 status=cleaned name=CMaterialSystem::vfunc_126 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Context* MaterialSystem_vfunc_126(void*)
{
    if (ContextMode_14171A9B4 >= 2)
        return nullptr;
    auto* slots = reinterpret_cast<u64*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(__readgsqword(0x58))));
    u64 offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(0x18));
    auto& context = *reinterpret_cast<Context**>(slots[0] + offset);
    context->methods->addRef(context);
    return context;
}

// @decomp va=0x1403bd4c0 symbol=MaterialSystem_vfunc_127 status=cleaned name=CMaterialSystem::vfunc_127 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool MaterialSystem_vfunc_127(void*)
{
    auto* slots = reinterpret_cast<volatile u64*>(__readgsqword(0x58));
    const u64 block = slots[0];
    u64 offset;
    _addcarry_u64(0, 0x18, 0, &offset);
    return *reinterpret_cast<Context**>(block + offset) != nullptr;
}
