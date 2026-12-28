// @decomp-flags /d2ssa-sdsu-trees-
#include "tier0/platform.h"

namespace
{
template<size_t Slot>
struct Child
{
    struct Methods
    {
        void* reserved[Slot];
        void (*destroy)(Child*, u32);
    };
    Methods* methods;
};

template<size_t Offset, size_t Slot>
struct Panel
{
    const void* vtable;
    u8 pad[Offset - sizeof(void*)];
    Child<Slot>* child;
};
}
extern "C" void DestroyButton_1404979A0(void*);
extern "C" void DestroyDialog_140927660(void*);
extern "C" void OperatorDelete_14117FCF0(void*, size_t);
extern "C" const u8 PanelMethods_141486EB0[];
extern "C" const u8 PanelMethods_141371B60[];
extern "C" const u8 PanelMethods_14137F3D8[];
extern "C" const u8 PanelMethods_141385B28[];

// @decomp va=0x14049aa60 symbol=CheckButton_Delete_14049AA60 status=cleaned name=vgui::CheckButton::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CheckButton_Delete_14049AA60(Panel<0x478, 6>* self, u32 flags)
{
    self->vtable = PanelMethods_141371B60;
    if (self->child)
        self->child->methods->destroy(self->child, 1);
    DestroyButton_1404979A0(self);
    if (flags & 1)
        OperatorDelete_14117FCF0(self, 0x490);
    return self;
}

// @decomp va=0x14049e1d0 symbol=CvarToggleCheckButton_Delete_14049E1D0 status=cleaned name=CvarToggleCheckButton::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CvarToggleCheckButton_Delete_14049E1D0(Panel<0x478, 6>* self, u32 flags)
{
    self->vtable = PanelMethods_141371B60;
    if (self->child)
        self->child->methods->destroy(self->child, 1);
    DestroyButton_1404979A0(self);
    if (flags & 1)
        OperatorDelete_14117FCF0(self, 0x4b0);
    return self;
}

// @decomp va=0x1404bb8b0 symbol=MenuButton_Delete_1404BB8B0 status=cleaned name=vgui::MenuButton::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* MenuButton_Delete_1404BB8B0(Panel<0x488, 6>* self, u32 flags)
{
    self->vtable = PanelMethods_14137F3D8;
    if (self->child)
        self->child->methods->destroy(self->child, 1);
    DestroyButton_1404979A0(self);
    if (flags & 1)
        OperatorDelete_14117FCF0(self, 0x498);
    return self;
}

// @decomp va=0x1404d9150 symbol=RadioButton_Delete_1404D9150 status=cleaned name=vgui::RadioButton::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* RadioButton_Delete_1404D9150(Panel<0x478, 6>* self, u32 flags)
{
    self->vtable = PanelMethods_141385B28;
    if (self->child)
        self->child->methods->destroy(self->child, 1);
    DestroyButton_1404979A0(self);
    if (flags & 1)
        OperatorDelete_14117FCF0(self, 0x490);
    return self;
}

// @decomp va=0x14093fc50 symbol=GenericConfirmation_Delete_14093FC50 status=cleaned name=BaseModUI::GenericConfirmation::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* GenericConfirmation_Delete_14093FC50(Panel<0x720, 37>* self, u32 flags)
{
    self->vtable = PanelMethods_141486EB0;
    if (self->child)
        self->child->methods->destroy(self->child, 1);
    DestroyDialog_140927660(self);
    if (flags & 1)
        OperatorDelete_14117FCF0(self, 0x7a8);
    return self;
}
