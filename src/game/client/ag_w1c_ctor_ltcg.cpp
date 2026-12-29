// Client entities (< 200 B): LTCG IPRA entity constructors sharing the 0x1406161b0 base initializer.
// @decomp-ltcg
#include "tier0/platform.h"

namespace AgW1cCtorLtcg
{

extern "C"
{
    extern u8 g_Vtbl638B_0_1413DA460[];
    extern u8 g_Vtbl638B_1_1413D7240[];
    extern u8 g_Vtbl638B_2_1413DB878[];
    extern u8 g_Vtbl638B_3_1413DB3D8[];
    extern u8 g_Vtbl638B_4_1413CB408[];

    extern u8 g_Vtbl638A_0_1413D9578[];
    extern u8 g_Vtbl638A_1_1413D1490[];
    extern u8 g_Vtbl638A_2_1413D7AA0[];
    extern u8 g_Vtbl638A_3_1413D6C30[];
    extern u8 g_Vtbl638A_4_1413CE748[];

    extern u8 g_Vtbl6C8_0_1413FAB90[];
    extern u8 g_Vtbl6C8_1_1413FF208[];
    extern u8 g_Vtbl6C8_2_1413FB378[];
    extern u8 g_Vtbl6C8_3_1413F2B60[];
    extern u8 g_Vtbl6C8_4_1413F7040[];

    void Ctor616_1406161B0(void* self);
    void Unreg_Inner(u16 id);
}

static DECOMP_NOINLINE void Unreg_1405C8870(void* self, u16 id)
{
    (void)self;
    Unreg_Inner(id);
}

static DECOMP_FORCEINLINE void ResetSlot(u8* self)
{
    u16 id = *reinterpret_cast<u16*>(self + 0x742);
    if ((static_cast<u16>(id + 3u) & static_cast<u16>(0xfffdu)) != 0)
        Unreg_1405C8870(self, id);
    *reinterpret_cast<u16*>(self + 0x742) = 0xfffdu;
}

} // namespace AgW1cCtorLtcg

using namespace AgW1cCtorLtcg;

// @decomp va=0x1406381b0 symbol=Ctor638B_1406381B0 status=cleaned name=sub_1406381b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Ctor638B_1406381B0(u8* self)
{
    Ctor616_1406161B0(self);
    *reinterpret_cast<void**>(self + 0x00) = g_Vtbl638B_0_1413DA460;
    *reinterpret_cast<void**>(self + 0x10) = g_Vtbl638B_1_1413D7240;
    *reinterpret_cast<void**>(self + 0x18) = g_Vtbl638B_2_1413DB878;
    *reinterpret_cast<void**>(self + 0x20) = g_Vtbl638B_3_1413DB3D8;
    *reinterpret_cast<void**>(self + 0x28) = g_Vtbl638B_4_1413CB408;
    ResetSlot(self);
    *reinterpret_cast<u64*>(self + 0xa00) = 0;
    *reinterpret_cast<u64*>(self + 0xa08) = 0;
    *reinterpret_cast<u64*>(self + 0xa10) = 0;
    return self;
}

// @decomp va=0x140638110 symbol=Ctor638A_140638110 status=cleaned name=sub_140638110 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Ctor638A_140638110(u8* self)
{
    Ctor616_1406161B0(self);
    *reinterpret_cast<void**>(self + 0x00) = g_Vtbl638A_0_1413D9578;
    *reinterpret_cast<void**>(self + 0x10) = g_Vtbl638A_1_1413D1490;
    *reinterpret_cast<void**>(self + 0x18) = g_Vtbl638A_2_1413D7AA0;
    *reinterpret_cast<void**>(self + 0x20) = g_Vtbl638A_3_1413D6C30;
    *reinterpret_cast<void**>(self + 0x28) = g_Vtbl638A_4_1413CE748;
    ResetSlot(self);
    self[0xa00] = 0;
    *reinterpret_cast<u32*>(self + 0xa28) = 0x3f800000u;
    *reinterpret_cast<u32*>(self + 0xa64) = 0;
    return self;
}

// @decomp va=0x1406c8690 symbol=Ctor6C8_1406C8690 status=cleaned name=sub_1406c8690 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Ctor6C8_1406C8690(u8* self)
{
    Ctor616_1406161B0(self);
    *reinterpret_cast<void**>(self + 0x00) = g_Vtbl6C8_0_1413FAB90;
    *reinterpret_cast<void**>(self + 0x10) = g_Vtbl6C8_1_1413FF208;
    *reinterpret_cast<void**>(self + 0x18) = g_Vtbl6C8_2_1413FB378;
    *reinterpret_cast<void**>(self + 0x20) = g_Vtbl6C8_3_1413F2B60;
    *reinterpret_cast<void**>(self + 0x28) = g_Vtbl6C8_4_1413F7040;
    ResetSlot(self);
    *reinterpret_cast<u64*>(self + 0xa98) = 0;
    *reinterpret_cast<u16*>(self + 0xb70) = 0xffffu;
    *reinterpret_cast<u64*>(self + 0xaa0) = 0;
    *reinterpret_cast<u64*>(self + 0xacc) = 0;
    *reinterpret_cast<u32*>(self + 0xad4) = 0;
    *reinterpret_cast<u64*>(self + 0xad8) = 0;
    *reinterpret_cast<u32*>(self + 0xb60) = 0;
    *reinterpret_cast<u64*>(self + 0xb68) = 0;
    self[0xb72] = 0;
    *reinterpret_cast<u64*>(self + 0xa00) = 0;
    return self;
}

extern "C" __declspec(dllexport) void AgW1cCtorLtcg_Keeper(void* p, u16 id)
{
    Unreg_1405C8870(p, id);
}
