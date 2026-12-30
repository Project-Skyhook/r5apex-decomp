#include "tier0/platform.h"

namespace
{
struct Primary
{
    struct Methods
    {
        void* pad[13];
        void (*Stop)(Primary*);
        void* pad70[77];
        void (*Release)(Primary*);
    }* methods;
};
struct Secondary
{
    struct Methods
    {
        void* pad[15];
        void (*Select)(Secondary*, int);
        void (*Reset)(Secondary*, int, bool);
        void* pad88[13];
        void (*Release)(Secondary*);
    }* methods;
};
struct Owner
{
    struct Methods { void (*Destroy)(Owner*, int); }* methods;
};
struct Resources
{
    byte pad[16];
    Primary* primary;
    Secondary* secondary;
    byte pad20[24];
    u32 flags;
    Owner* owner;
};
}

// @decomp va=0x140539630 symbol=PanelResources_Shutdown status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PanelResources_Shutdown(Resources* self)
{
    if (self->primary)
    {
        self->primary->methods->Stop(self->primary);
        self->primary->methods->Release(self->primary);
        self->primary = nullptr;
    }
    if (self->secondary)
    {
        self->secondary->methods->Reset(self->secondary, 0, true);
        self->secondary->methods->Select(self->secondary, -1);
        self->secondary->methods->Release(self->secondary);
        self->secondary = nullptr;
    }
    if (self->owner)
    {
        if (!(byte(self->flags >> 1) & 1))
            self->owner->methods->Destroy(self->owner, 1);
        self->owner = nullptr;
    }
}
