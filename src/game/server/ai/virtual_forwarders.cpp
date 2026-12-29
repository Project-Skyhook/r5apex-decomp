// Server AI behavior and interface forwarding thunks.
#include "tier0/platform.h"

namespace
{
// Forward the three integer argument registers unchanged. The concrete
// method signatures depend on the interface implementation.
struct VirtualObject
{
    using Method = u64 (*)(VirtualObject*, u64, u64, u64);
    const Method* methods;
};
}

// @decomp va=0x140ebf3e0 symbol=Interface_Forward_140EBF3E0 status=cleaned name=Interface_Forward subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u64 Interface_Forward_140EBF3E0(VirtualObject* self, u64 arg1, u64 arg2, u64 arg3)
{
    return self->methods[127](self, arg1, arg2, arg3);
}

// @decomp va=0x140e81660 symbol=CAI_PatrolBehavior_Forward_140E81660 status=cleaned name=CAI_PatrolBehavior::Forward subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u64 CAI_PatrolBehavior_Forward_140E81660(u8* owner, u64 arg1, u64 arg2, u64 arg3)
{
    auto* self = *reinterpret_cast<VirtualObject**>(owner + 0x40);
    return self->methods[0](self, arg1, arg2, arg3);
}

// @decomp va=0x140e81670 symbol=CAI_PatrolBehavior_Forward_140E81670 status=cleaned name=CAI_PatrolBehavior::Forward subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u64 CAI_PatrolBehavior_Forward_140E81670(u8* owner, u64 arg1, u64 arg2, u64 arg3)
{
    auto* self = *reinterpret_cast<VirtualObject**>(owner + 0x40);
    return self->methods[1](self, arg1, arg2, arg3);
}

// @decomp va=0x140e81680 symbol=CAI_PatrolBehavior_Forward_140E81680 status=cleaned name=CAI_PatrolBehavior::Forward subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u64 CAI_PatrolBehavior_Forward_140E81680(u8* owner, u64 arg1, u64 arg2, u64 arg3)
{
    auto* self = *reinterpret_cast<VirtualObject**>(owner + 0x40);
    return self->methods[2](self, arg1, arg2, arg3);
}

// @decomp va=0x140e81690 symbol=Interface_Forward_140E81690 status=cleaned name=Interface_Forward subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u64 Interface_Forward_140E81690(u8* owner, u64 arg1, u64 arg2, u64 arg3)
{
    auto* self = *reinterpret_cast<VirtualObject**>(owner + 0x40);
    return self->methods[3](self, arg1, arg2, arg3);
}

// @decomp va=0x140e816d0 symbol=Interface_Forward_140E816D0 status=cleaned name=Interface_Forward subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u64 Interface_Forward_140E816D0(u8* owner, u64 arg1, u64 arg2, u64 arg3)
{
    auto* self = *reinterpret_cast<VirtualObject**>(owner + 0x30);
    return self->methods[4](self, arg1, arg2, arg3);
}

// @decomp va=0x140e816e0 symbol=Interface_Forward_140E816E0 status=cleaned name=Interface_Forward subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u64 Interface_Forward_140E816E0(u8* owner, u64 arg1, u64 arg2, u64 arg3)
{
    auto* self = *reinterpret_cast<VirtualObject**>(owner + 0x30);
    return self->methods[5](self, arg1, arg2, arg3);
}

// @decomp va=0x140e816f0 symbol=Interface_Forward_140E816F0 status=cleaned name=Interface_Forward subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u64 Interface_Forward_140E816F0(u8* owner, u64 arg1, u64 arg2, u64 arg3)
{
    auto* self = *reinterpret_cast<VirtualObject**>(owner + 0x30);
    return self->methods[6](self, arg1, arg2, arg3);
}

// @decomp va=0x140e85e40 symbol=CAI_FollowBehavior_Forward_140E85E40 status=cleaned name=CAI_FollowBehavior::Forward subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u64 CAI_FollowBehavior_Forward_140E85E40(u8* owner, u64 arg1, u64 arg2, u64 arg3)
{
    auto* self = *reinterpret_cast<VirtualObject**>(owner + 0x40);
    return self->methods[5](self, arg1, arg2, arg3);
}

// @decomp va=0x140edec30 symbol=CAI_PatrolBehavior_Forward_140EDEC30 status=cleaned name=CAI_PatrolBehavior::Forward subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u64 CAI_PatrolBehavior_Forward_140EDEC30(u8* owner, u64 arg1, u64 arg2, u64 arg3)
{
    auto* self = *reinterpret_cast<VirtualObject**>(owner + 0x40);
    return self->methods[4](self, arg1, arg2, arg3);
}

// @decomp va=0x140edec60 symbol=CAI_PatrolBehavior_Forward_140EDEC60 status=cleaned name=CAI_PatrolBehavior::Forward subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u64 CAI_PatrolBehavior_Forward_140EDEC60(u8* owner, u64 arg1, u64 arg2, u64 arg3)
{
    auto* self = *reinterpret_cast<VirtualObject**>(owner + 0x40);
    return self->methods[6](self, arg1, arg2, arg3);
}

// @decomp va=0x140edec70 symbol=Interface_Forward_140EDEC70 status=cleaned name=Interface_Forward subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u64 Interface_Forward_140EDEC70(u8* owner, u64 arg1, u64 arg2, u64 arg3)
{
    auto* self = *reinterpret_cast<VirtualObject**>(owner + 0x40);
    return self->methods[7](self, arg1, arg2, arg3);
}
