#include "tier0/index_bits.h"
#include "tier0/platform.h"
namespace
{
struct Scheme
{
    virtual void Slot00() = 0;
    virtual void Slot08() = 0;
    virtual void* GetBorder(const char*) = 0;
    virtual u32 GetFont(const char*, bool proportional) = 0;
};

struct Arrow
{
    struct Methods
    {
        void* reserved[0x7f0 / 8];
        void (*SetFont)(Arrow*, u32);
    }* methods;
};

struct Color { u32 rgba; };
struct Panel
{
    virtual void Slot000() = 0;
    virtual void Slot008() = 0;
    virtual void Slot010() = 0;
    virtual void Slot018() = 0;
    virtual void Slot020() = 0;
    virtual void Slot028() = 0;
    virtual void Slot030() = 0;
    virtual void Slot038() = 0;
    virtual void Slot040() = 0;
    virtual void Slot048() = 0;
    virtual void Slot050() = 0;
    virtual void Slot058() = 0;
    virtual void Slot060() = 0;
    virtual void Slot068() = 0;
    virtual void Slot070() = 0;
    virtual void Slot078() = 0;
    virtual void Slot080() = 0;
    virtual void Slot088() = 0;
    virtual void Slot090() = 0;
    virtual void Slot098() = 0;
    virtual void Slot0A0() = 0;
    virtual void Slot0A8() = 0;
    virtual void Slot0B0() = 0;
    virtual void Slot0B8() = 0;
    virtual void Slot0C0() = 0;
    virtual void Slot0C8() = 0;
    virtual void Slot0D0() = 0;
    virtual void Slot0D8() = 0;
    virtual void Slot0E0() = 0;
    virtual void Slot0E8() = 0;
    virtual void Slot0F0() = 0;
    virtual void Slot0F8() = 0;
    virtual void Slot100() = 0;
    virtual void Slot108() = 0;
    virtual void Slot110() = 0;
    virtual void Slot118() = 0;
    virtual void Slot120() = 0;
    virtual void Slot128() = 0;
    virtual void Slot130() = 0;
    virtual void Slot138() = 0;
    virtual void Slot140() = 0;
    virtual void Slot148() = 0;
    virtual void Slot150() = 0;
    virtual void Slot158() = 0;
    virtual void Slot160() = 0;
    virtual void Slot168() = 0;
    virtual void Slot170() = 0;
    virtual void Slot178() = 0;
    virtual void Slot180() = 0;
    virtual void Slot188() = 0;
    virtual void Slot190() = 0;
    virtual void Slot198() = 0;
    virtual void Slot1A0() = 0;
    virtual void Slot1A8() = 0;
    virtual void Slot1B0() = 0;
    virtual void Slot1B8() = 0;
    virtual void Slot1C0() = 0;
    virtual void Slot1C8() = 0;
    virtual void Slot1D0() = 0;
    virtual void Slot1D8() = 0;
    virtual void Slot1E0() = 0;
    virtual void Slot1E8() = 0;
    virtual void Slot1F0() = 0;
    virtual void Slot1F8() = 0;
    virtual void Slot200() = 0;
    virtual void Slot208() = 0;
    virtual void SetBgColor(Color) = 0;
    virtual void Slot218() = 0;
    virtual void Slot220() = 0;
    virtual void Slot228() = 0;
    virtual void Slot230() = 0;
    virtual void Slot238() = 0;
    virtual void Slot240() = 0;
    virtual void Slot248() = 0;
    virtual void SetBorder(void*) = 0;
    virtual void Slot258() = 0;
    virtual void Slot260() = 0;
    virtual void Slot268() = 0;
    virtual void Slot270() = 0;
    virtual void Slot278() = 0;
    virtual void Slot280() = 0;
    virtual void Slot288() = 0;
    virtual void Slot290() = 0;
    virtual void Slot298() = 0;
    virtual void Slot2A0() = 0;
    virtual void Slot2A8() = 0;
    virtual void Slot2B0() = 0;
    virtual void Slot2B8() = 0;
    virtual void Slot2C0() = 0;
    virtual void Slot2C8() = 0;
    virtual void Slot2D0() = 0;
    virtual void Slot2D8() = 0;
    virtual void Slot2E0() = 0;
    virtual Color GetSchemeColor(const char*, Scheme*) = 0;
    u8 reserved[0x300];
    char name[0x80];
    u8 more[0x18];
    Arrow* downArrow;
    Arrow* upArrow;
};
extern "C" void BaseScheme_1404C98C0(Panel*, Scheme*);
}

// @decomp va=0x140942f00 symbol=ApplyPanelListScheme_140942F00 status=cleaned name=GenericPanelList::ApplySchemeSettings subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ApplyPanelListScheme_140942F00(Panel* self, Scheme* scheme)
{
    BaseScheme_1404C98C0(self, scheme);
    Color color{0xffffffff};
    if (self->name[0])
        color.rgba = IndexOps::ThroughCarry(self->GetSchemeColor(self->name, scheme).rgba);
    else
        color.rgba = IndexOps::ThroughCarry(self->GetSchemeColor("GenericPanelList.BgColor", scheme).rgba);
    self->SetBorder(scheme->GetBorder("GenericPanelListBorder"));
    self->SetBgColor(color);
    auto* first = self->downArrow->methods;
    u32 font = scheme->GetFont("GameUIButtons", false);
    first->SetFont(self->downArrow, font);
    auto* second = self->upArrow->methods;
    font = scheme->GetFont("GameUIButtons", false);
    second->SetFont(self->upArrow, font);
}
