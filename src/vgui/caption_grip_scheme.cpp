#include "tier0/platform.h"

namespace
{
struct Parent
{
    struct Methods
    {
        void* pad00[290];
        bool (*IsSmall)(Parent*);
    }* methods;
};
struct Scheme
{
    struct Methods
    {
        void* pad00[1];
        const char* (*GetResourceString)(Scheme*, const char*);
        void* pad10[1];
        int (*GetFont)(Scheme*, const char*, bool);
    }* methods;
};
struct Grip
{
    struct Methods
    {
        void* pad00[27];
        bool (*IsProportional)(Grip*);
        void* padE0[18];
        Parent* (*GetParent)(Grip*);
        void* pad178[19];
        void (*SetBgColor)(Grip*, u32);
        void (*SetFgColor)(Grip*, u32);
        void* pad220[25];
        u32* (*GetColor)(Grip*, u32*, const char*, Scheme*);
    }* methods;
    byte pad08[0x29c];
    int snap;
    int font;
};
extern "C" void Panel_ApplyScheme_1404C98C0(Grip*, Scheme*);
extern "C" int ParseInt_1411ADD80(const char*);
}

// @decomp va=0x1404a2970 symbol=CaptionGripPanel_ApplyScheme status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CaptionGripPanel_ApplyScheme(Grip* self, Scheme* scheme)
{
    Panel_ApplyScheme_1404C98C0(self, scheme);
    auto parent = self->methods->GetParent(self);
    bool small = parent->methods->IsSmall(parent);

    self->font = scheme->methods->GetFont(scheme, small ? "MarlettSmall" : "Marlett", self->methods->IsProportional(self));
    u32 color;
    self->methods->SetFgColor(self, *self->methods->GetColor(self, &color, "FrameGrip.Color1", scheme));
    self->methods->SetBgColor(self, *self->methods->GetColor(self, &color, "FrameGrip.Color2", scheme));
    const char* snap = scheme->methods->GetResourceString(scheme, "Frame.AutoSnapRange");
    if (snap && *snap)
        self->snap = ParseInt_1411ADD80(snap);
}
