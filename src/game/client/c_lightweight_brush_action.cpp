// @decomp-ltcg
#include "game/client/entity_root_parent.h"

namespace
{
struct BrushInterface
{
    struct Methods
    {
        void* reserved[0x110 / 8];
        int (*GetAction)(BrushInterface*);
    }* methods;
};

static DECOMP_NOINLINE u8* FindRootParent_1407D8850(u8* entity)
{
    return FindRootParent(entity);
}
}

// @decomp va=0x14063be70 symbol=GetLightweightBrushAction_14063BE70 status=matched name=C_FuncBrushLightweight::vfunc_34 subsys=client_entities
extern "C" DECOMP_NOINLINE int GetLightweightBrushAction_14063BE70(u8* sub)
{
    auto* self = sub - 0x10;
    auto* root = FindRootParent_1407D8850(self);
    if (root != self)
    {
        auto* interface = reinterpret_cast<BrushInterface*>(root + 0x10);
        return interface->methods->GetAction(interface);
    }
    return 3;
}
