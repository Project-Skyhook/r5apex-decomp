// Source Engine gameui: C_Titan_Cockpit::vfunc_1 (DeleteTitanCockpit) implementation.
#include "tier1/utl_buffer_purge.h"

namespace
{
struct CockpitPanel
{
    struct Methods
    {
        void* slots[5];
        void (*Release)(CockpitPanel*, unsigned);
    }* methods;
};

struct TitanCockpit
{
    const void* primaryMethods;
    byte reserved1[8];
    const void* networkMethods;
    const void* renderMethods;
    const void* entityMethods;
    const void* thinkMethods;
    byte reserved2[0x1450];
    CockpitPanel* panel;
    void* resource;
    byte reserved3[0xb0];
};
static_assert(sizeof(TitanCockpit) == 0x1540, "TitanCockpit size");

extern "C" char g_TitanCockpitPrimary_141493030[];
extern "C" char g_TitanCockpitNetwork_141492698[];
extern "C" char g_TitanCockpitRender_141491C68[];
extern "C" char g_TitanCockpitEntity_141492658[];
extern "C" char g_TitanCockpitThink_141491BA8[];
extern "C" void ReleaseResource_1406207F0(void*);
extern "C" void DestroyBase_140692980(TitanCockpit*);
extern "C" void DeleteCockpit_1401B3280(void*, size_t);
}

// @decomp va=0x14096b640 symbol=DeleteTitanCockpit_14096B640 status=cleaned name=C_Titan_Cockpit::vfunc_1 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE TitanCockpit* DeleteTitanCockpit_14096B640(TitanCockpit* cockpit, unsigned flags)
{
    cockpit->primaryMethods = g_TitanCockpitPrimary_141493030;
    cockpit->networkMethods = g_TitanCockpitNetwork_141492698;
    cockpit->renderMethods = g_TitanCockpitRender_141491C68;
    cockpit->entityMethods = g_TitanCockpitEntity_141492658;
    cockpit->thinkMethods = g_TitanCockpitThink_141491BA8;
    if (cockpit->resource)
    {
        ReleaseResource_1406207F0(cockpit->resource);
        cockpit->resource = nullptr;
    }
    if (cockpit->panel)
        cockpit->panel->methods->Release(cockpit->panel, 1);
    cockpit->panel = nullptr;
    DestroyBase_140692980(cockpit);

    if (flags & 1)
    {
        if (!(flags & 4))
        {
            using namespace BufferCleanup;
            auto allocator = g_pMemAlloc;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                g_pMemAlloc = allocator;
            }
            allocator->Free(cockpit);
        }
        else
            DeleteCockpit_1401B3280(cockpit, sizeof(*cockpit));
    }
    return cockpit;
}
