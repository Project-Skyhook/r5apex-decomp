// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client render interface helpers: frame, advance, and vector queries.
// ---------------------------------------------------------------------------

namespace
{
struct Animated;
struct AnimatedMethods
{
    void* reserved[114];
    float (*frame)(Animated*);
    void (*advance)(Animated*);
};
struct Animated { AnimatedMethods* methods; };
struct Unknown;
struct UnknownMethods
{
    void* reserved[6];
    Animated* (*animated)(Unknown*);
};
struct Unknown { UnknownMethods* methods; };
struct Renderable;
struct RenderableMethods
{
    void* reserved;
    Unknown* (*unknown)(Renderable*);
    void* gap[79];
    void (*angles)(Renderable*, void*, void*, void*);
};
struct Renderable { RenderableMethods* methods; };
struct Panel;
struct PanelMethods { void* gap[14]; bool (*blur)(Panel*); };
struct Panel { PanelMethods* methods; };
struct Export;
struct ExportMethods { void* gap[6]; Panel* (*panel)(Export*); };
struct Export { ExportMethods* methods; };
struct KeyMap;
struct KeyMethods { void* gap[53]; const char* (*binding)(KeyMap*, int, int); };
struct KeyMap { KeyMethods* methods; };
}
extern "C" Export* Export_1693EF480;
extern "C" KeyMap Bindings_1422D0710;
extern "C" float First_1696DA978[3];
extern "C" float Second_1696D0460[3];
extern "C" float Third_1696CDE20[3];

// @decomp va=0x1405b4380 symbol=RenderInterface_Frame status=cleaned name=CAnimatedEntityTextureProxy::vfunc_6 subsys=physics
extern "C" DECOMP_NOINLINE float RenderInterface_Frame(void*, Renderable* item)
{
    if (item)
    {
        Unknown* owner = item->methods->unknown(item);
        Animated* entity = owner->methods->animated(owner);
        if (entity)
            return entity->methods->frame(entity);
    }
    return 0;
}

// @decomp va=0x1405b43c0 symbol=RenderInterface_Advance status=cleaned name=CAnimatedEntityTextureProxy::vfunc_7 subsys=physics
extern "C" DECOMP_NOINLINE void RenderInterface_Advance(void*, Renderable* item)
{
    if (item)
    {
        Unknown* owner = item->methods->unknown(item);
        Animated* entity = owner->methods->animated(owner);
        if (entity)
            entity->methods->advance(entity);
    }
}

// @decomp va=0x1405a9590 symbol=RenderInterface_FirstVector status=cleaned name=RenderInterface_FirstVector subsys=physics
extern "C" DECOMP_NOINLINE float* RenderInterface_FirstVector(Renderable* self)
{
    self->methods->angles(self, First_1696DA978, nullptr, nullptr);
    return First_1696DA978;
}

// @decomp va=0x1405a95c0 symbol=RenderInterface_SecondVector status=cleaned name=RenderInterface_SecondVector subsys=physics
extern "C" DECOMP_NOINLINE float* RenderInterface_SecondVector(Renderable* self)
{
    self->methods->angles(self, nullptr, Second_1696D0460, nullptr);
    return Second_1696D0460;
}

// @decomp va=0x1405a95f0 symbol=RenderInterface_ThirdVector status=cleaned name=RenderInterface_ThirdVector subsys=physics
extern "C" DECOMP_NOINLINE float* RenderInterface_ThirdVector(Renderable* self)
{
    self->methods->angles(self, nullptr, nullptr, Third_1696CDE20);
    return Third_1696CDE20;
}

// @decomp va=0x1405b9390 symbol=RenderInterface_WantsBlur status=cleaned name=CGameClientExports::ClientWantsBlurEffect subsys=physics
extern "C" DECOMP_NOINLINE bool RenderInterface_WantsBlur(void*)
{
    if (Export_1693EF480->methods->panel(Export_1693EF480))
    {
        Panel* panel = Export_1693EF480->methods->panel(Export_1693EF480);
        if (panel->methods->blur(panel))
            return true;
    }
    return false;
}

// @decomp va=0x1405baf80 symbol=RenderInterface_Binding status=cleaned name=CHLClient::vfunc_26 subsys=physics
extern "C" DECOMP_NOINLINE const char* RenderInterface_Binding(void*, int user, int key)
{
    const char* text = Bindings_1422D0710.methods->binding(&Bindings_1422D0710, key, user);
    // '+' and '-' differ by bit 1 after subtracting '+'.
    if ((u8(*text - '+') & 0xfd) == 0)
        text++;
    return text;
}
