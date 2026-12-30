#include "tier0/platform.h"

namespace
{
struct ToggleVar
{
    byte pad00[0x6C];
    int value;
};
struct ToggleHolder
{
    byte pad00[8];
    ToggleVar* parent;
};
struct MaterialEngine
{
    void** methods;
};
extern "C" MaterialEngine* g_pEngine_14187E2F8;
}

// @decomp va=0x1403be2d0 symbol=MatSys_NotifyToggle_1403BE2D0 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatSys_NotifyToggle_1403BE2D0(ToggleHolder* self)
{
    MaterialEngine* engine = g_pEngine_14187E2F8;
    byte* base = self ? reinterpret_cast<byte*>(self) - 0x40 : nullptr;
    ToggleVar* parent = *reinterpret_cast<ToggleVar**>(base + 0x48);
    using Notify = void (*)(MaterialEngine*, int);
    reinterpret_cast<Notify>(engine->methods[0x80 / 8])(engine, parent->value == 0);
}
