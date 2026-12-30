#include "tier0/platform.h"

namespace
{
struct IScheme
{
    struct Methods
    {
        void* pad[5];
        const u32* (*getColor)(IScheme*, volatile u32*, const char*, u32);
    }* methods;
};

struct BackgroundPanel
{
    struct Methods
    {
        void* pad[66];
        void (*setBgColor)(BackgroundPanel*, uint32_t);
    }* methods;
};
} // namespace

extern "C" void Frame_ApplyScheme_1404A6860(BackgroundPanel* self, IScheme* scheme);

// @decomp va=0x140a6bd70 size=90 symbol=CBackGroundPanel_ApplySchemeSettings_140A6BD70 status=cleaned name=CBaseViewport::CBackGroundPanel::vfunc_94 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CBackGroundPanel_ApplySchemeSettings_140A6BD70(
    BackgroundPanel* self,
    IScheme* scheme)
{
    Frame_ApplyScheme_1404A6860(self, scheme);
    auto* schemeMethods = scheme->methods;
    auto* methods = self->methods;
    volatile u32 color = 0;
    const u32* selected = schemeMethods->getColor(scheme, &color, "ViewportBG", color);
    methods->setBgColor(self, *selected);
}
