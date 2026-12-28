// @decomp-flags /d2ssa-sdsu-trees-
#include "tier0/platform.h"

namespace ClientFactory
{
struct IMemAlloc
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t bytes) = 0;
};

extern IMemAlloc* g_pMemAlloc; // 0x14d40b538
extern "C" IMemAlloc* CreateGlobalMemAlloc(); // 0x140462930

static FORCEINLINE void* Allocate(size_t bytes)
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc->Alloc(bytes);
}
}

extern "C" u8* Construct_140482F60(u8*);

extern "C" u8* Construct_140483E20(u8*);

extern const char g_Text_141335598[];

extern "C" u8* Construct_14049A740(u8*, void*, const char*, const char*);

extern "C" u8* Construct_14049E3A0(u8*, void*, const char*);

extern "C" u8* Construct_14049E5B0(u8*, void*, const char*);

extern "C" u8* Construct_1404A9110(u8*, void*, const char*);

extern const char g_Text_141370BBC[];

extern "C" u8* Construct_1404AAA00(u8*, void*, const char*, const char*);

extern "C" u8* Construct_1404AED40(u8*, void*, const char*);

extern "C" u8* Construct_1404B7E90(u8*);

extern "C" u8* Construct_1404BA8D0(u8*);

extern const char g_Text_141376430[];

extern "C" u8* Construct_1404BB600(u8*, void*, const char*, const char*);

extern "C" u8* Construct_1404C1920(u8*, void*, const char*);

extern "C" u8* Construct_1404D7C00(u8*, void*, const char*);

extern const char g_Text_141385950[];

extern "C" u8* Construct_1404D8E50(u8*, void*, const char*, const char*);

namespace vgui { struct PanelBase3; }

extern "C" vgui::PanelBase3* RichText_Ctor(vgui::PanelBase3*, void*, const char*);

namespace vgui { struct RichTextThreadSafe3; }

extern "C" vgui::RichTextThreadSafe3* RichTextThreadSafe_Ctor(vgui::RichTextThreadSafe3*);

extern "C" u8* Construct_1404E8150(u8*, void*, const char*);

extern "C" u8* Construct_1404EC620(u8*, void*, const char*);

extern const char g_Text_1413718D8[];

namespace vgui { struct ToggleButton3; }

extern "C" vgui::ToggleButton3* ToggleButton_Ctor(vgui::ToggleButton3*, void*, const char*, const char*);

extern "C" u8* Construct_140507610(u8*, void*, const char*);

extern "C" u8* Construct_14050C1B0(u8*, void*, const char*);

// @decomp va=0x140482f10 symbol=CreateClientInstance_140482F10 status=cleaned name=sub_140482f10 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_140482F10()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x2A8));
    return storage ? Construct_140482F60(storage) : nullptr;
}

// @decomp va=0x140483dd0 symbol=CreateClientInstance_140483DD0 status=cleaned name=sub_140483dd0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_140483DD0()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x2B8));
    return storage ? Construct_140483E20(storage) : nullptr;
}

// @decomp va=0x14049a6f0 symbol=CreateClientInstance_14049A6F0 status=cleaned name=sub_14049a6f0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_14049A6F0()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x490));
    return storage ? Construct_14049A740(storage, nullptr, nullptr, g_Text_141335598) : nullptr;
}

// @decomp va=0x14049e350 symbol=CreateClientInstance_14049E350 status=cleaned name=sub_14049e350 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_14049E350()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x280));
    return storage ? Construct_14049E3A0(storage, nullptr, nullptr) : nullptr;
}

// @decomp va=0x14049e560 symbol=CreateClientInstance_14049E560 status=cleaned name=sub_14049e560 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_14049E560()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x2D0));
    return storage ? Construct_14049E5B0(storage, nullptr, nullptr) : nullptr;
}

// @decomp va=0x1404a90c0 symbol=CreateClientInstance_1404A90C0 status=cleaned name=sub_1404a90c0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1404A90C0()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x2D8));
    return storage ? Construct_1404A9110(storage, nullptr, nullptr) : nullptr;
}

// @decomp va=0x1404aa9b0 symbol=CreateClientInstance_1404AA9B0 status=cleaned name=sub_1404aa9b0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1404AA9B0()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x318));
    return storage ? Construct_1404AAA00(storage, nullptr, nullptr, g_Text_141370BBC) : nullptr;
}

// @decomp va=0x1404aecf0 symbol=CreateClientInstance_1404AECF0 status=cleaned name=sub_1404aecf0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1404AECF0()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x420));
    return storage ? Construct_1404AED40(storage, nullptr, nullptr) : nullptr;
}

// @decomp va=0x1404b7e40 symbol=CreateClientInstance_1404B7E40 status=cleaned name=sub_1404b7e40 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1404B7E40()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x330));
    return storage ? Construct_1404B7E90(storage) : nullptr;
}

// @decomp va=0x1404ba880 symbol=CreateClientInstance_1404BA880 status=cleaned name=sub_1404ba880 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1404BA880()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x2A8));
    return storage ? Construct_1404BA8D0(storage) : nullptr;
}

// @decomp va=0x1404bb5b0 symbol=CreateClientInstance_1404BB5B0 status=cleaned name=sub_1404bb5b0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1404BB5B0()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x498));
    return storage ? Construct_1404BB600(storage, nullptr, nullptr, g_Text_141376430) : nullptr;
}

// @decomp va=0x1404bf190 symbol=CreateClientInstance_1404BF190 status=cleaned name=sub_1404bf190 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1404BF190()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x278));
    return storage ? Construct_1404C1920(storage, nullptr, nullptr) : nullptr;
}

// @decomp va=0x1404d7bb0 symbol=CreateClientInstance_1404D7BB0 status=cleaned name=sub_1404d7bb0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1404D7BB0()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x2A0));
    return storage ? Construct_1404D7C00(storage, nullptr, nullptr) : nullptr;
}

// @decomp va=0x1404d8e00 symbol=CreateClientInstance_1404D8E00 status=cleaned name=sub_1404d8e00 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1404D8E00()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x490));
    return storage ? Construct_1404D8E50(storage, nullptr, nullptr, g_Text_141385950) : nullptr;
}

// @decomp va=0x1404da250 symbol=CreateClientInstance_1404DA250 status=cleaned name=sub_1404da250 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::PanelBase3* CreateClientInstance_1404DA250()
{
    auto* storage = static_cast<vgui::PanelBase3*>(ClientFactory::Allocate(0x3C8));
    return storage ? RichText_Ctor(storage, nullptr, nullptr) : nullptr;
}

// @decomp va=0x1404da2a0 symbol=CreateClientInstance_1404DA2A0 status=cleaned name=sub_1404da2a0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::RichTextThreadSafe3* CreateClientInstance_1404DA2A0()
{
    auto* storage = static_cast<vgui::RichTextThreadSafe3*>(ClientFactory::Allocate(0x3F0));
    return storage ? RichTextThreadSafe_Ctor(storage) : nullptr;
}

// @decomp va=0x1404e8100 symbol=CreateClientInstance_1404E8100 status=cleaned name=sub_1404e8100 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1404E8100()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x3A8));
    return storage ? Construct_1404E8150(storage, nullptr, nullptr) : nullptr;
}

// @decomp va=0x1404ec5d0 symbol=CreateClientInstance_1404EC5D0 status=cleaned name=sub_1404ec5d0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1404EC5D0()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x2F8));
    return storage ? Construct_1404EC620(storage, nullptr, nullptr) : nullptr;
}

// @decomp va=0x1405018d0 symbol=CreateClientInstance_1405018D0 status=cleaned name=sub_1405018d0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::ToggleButton3* CreateClientInstance_1405018D0()
{
    auto* storage = static_cast<vgui::ToggleButton3*>(ClientFactory::Allocate(0x470));
    return storage ? ToggleButton_Ctor(storage, nullptr, nullptr, g_Text_1413718D8) : nullptr;
}

// @decomp va=0x1405075c0 symbol=CreateClientInstance_1405075C0 status=cleaned name=sub_1405075c0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_1405075C0()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x320));
    return storage ? Construct_140507610(storage, nullptr, nullptr) : nullptr;
}

// @decomp va=0x14050c160 symbol=CreateClientInstance_14050C160 status=cleaned name=sub_14050c160 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8* CreateClientInstance_14050C160()
{
    auto* storage = static_cast<u8*>(ClientFactory::Allocate(0x598));
    return storage ? Construct_14050C1B0(storage, nullptr, nullptr) : nullptr;
}
