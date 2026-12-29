// @decomp-flags /fp:precise
// Network state change notification helpers marking edict property slots dirty.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace NetworkScript
{
struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368
}

namespace
{
// The entity index is stored at a fixed displacement from each network variable.
static FORCEINLINE void MarkNetworkChange(const u8* indexAddress)
{
    int index = *reinterpret_cast<const u16*>(indexAddress);
    if ((short)index != -1)
        _InterlockedOr16(NetworkScript::g_entityList->flags + (short)index + 32, 0x200);
}
}

// @decomp va=0x140b38590 symbol=Net_MarkChanged_140b38590 status=cleaned name=Net_MarkChanged_140b38590 subsys=particles
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140b38590(const u8* entity)
{
    MarkNetworkChange(entity - 0x80);
}

// @decomp va=0x140b38b80 symbol=Net_MarkChanged_140b38b80 status=cleaned name=Net_MarkChanged_140b38b80 subsys=particles
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140b38b80(const u8* entity)
{
    MarkNetworkChange(entity - 0x676d);
}

// @decomp va=0x140b38bb0 symbol=Net_MarkChanged_140b38bb0 status=cleaned name=Net_MarkChanged_140b38bb0 subsys=particles
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140b38bb0(const u8* entity)
{
    MarkNetworkChange(entity - 0x676e);
}

// @decomp va=0x140bcbb70 symbol=Net_MarkChanged_140bcbb70 status=cleaned name=Net_MarkChanged_140bcbb70 subsys=particles
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140bcbb70(const u8* entity)
{
    MarkNetworkChange(entity - 0x1564);
}

// @decomp va=0x140bcbcf0 symbol=Net_MarkChanged_140bcbcf0 status=cleaned name=Net_MarkChanged_140bcbcf0 subsys=particles
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140bcbcf0(const u8* entity)
{
    MarkNetworkChange(entity - 0x6200);
}

// @decomp va=0x140bcbd20 symbol=Net_MarkChanged_140bcbd20 status=cleaned name=Net_MarkChanged_140bcbd20 subsys=particles
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140bcbd20(const u8* entity)
{
    MarkNetworkChange(entity - 0x65a4);
}

// @decomp va=0x140bcbd50 symbol=Net_MarkChanged_140bcbd50 status=cleaned name=Net_MarkChanged_140bcbd50 subsys=particles
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140bcbd50(const u8* entity)
{
    MarkNetworkChange(entity - 0x65b0);
}

// @decomp va=0x140bcbd80 symbol=Net_MarkChanged_140bcbd80 status=cleaned name=Net_MarkChanged_140bcbd80 subsys=particles
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140bcbd80(const u8* entity)
{
    MarkNetworkChange(entity - 0x65bc);
}

// @decomp va=0x140bcbdb0 symbol=Net_MarkChanged_140bcbdb0 status=cleaned name=Net_MarkChanged_140bcbdb0 subsys=particles
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140bcbdb0(const u8* entity)
{
    MarkNetworkChange(entity - 0x65c8);
}

// @decomp va=0x140bcbde0 symbol=Net_MarkChanged_140bcbde0 status=cleaned name=Net_MarkChanged_140bcbde0 subsys=particles
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140bcbde0(const u8* entity)
{
    MarkNetworkChange(entity - 0x676c);
}

// @decomp va=0x140bcbf10 symbol=Net_MarkChanged_140bcbf10 status=cleaned name=Net_MarkChanged_140bcbf10 subsys=particles
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140bcbf10(const u8* entity)
{
    MarkNetworkChange(entity - 0x6ef4);
}

// @decomp va=0x140c96190 symbol=Net_MarkChanged_140c96190 status=cleaned name=Net_MarkChanged_140c96190 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140c96190(const u8* entity)
{
    MarkNetworkChange(entity - 0x2d0);
}

// @decomp va=0x140c961f0 symbol=Net_MarkChanged_140c961f0 status=cleaned name=Net_MarkChanged_140c961f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140c961f0(const u8* entity)
{
    MarkNetworkChange(entity - 0xa08);
}

// @decomp va=0x140c962f0 symbol=Net_MarkChanged_140c962f0 status=cleaned name=Net_MarkChanged_140c962f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140c962f0(const u8* entity)
{
    MarkNetworkChange(entity - 0xde0);
}

// @decomp va=0x140c96320 symbol=Net_MarkChanged_140c96320 status=cleaned name=Net_MarkChanged_140c96320 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140c96320(const u8* entity)
{
    MarkNetworkChange(entity - 0xe70);
}

// @decomp va=0x140c96500 symbol=Net_MarkChanged_140c96500 status=cleaned name=Net_MarkChanged_140c96500 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140c96500(const u8* entity)
{
    MarkNetworkChange(entity - 0x1630);
}

// @decomp va=0x140d2a3b0 symbol=Net_MarkChanged_140d2a3b0 status=cleaned name=Net_MarkChanged_140d2a3b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140d2a3b0(const u8* entity)
{
    MarkNetworkChange(entity - 0x5e1d);
}

// @decomp va=0x140d2a3e0 symbol=Net_MarkChanged_140d2a3e0 status=cleaned name=Net_MarkChanged_140d2a3e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140d2a3e0(const u8* entity)
{
    MarkNetworkChange(entity - 0x5e5d);
}

// @decomp va=0x140d2a410 symbol=Net_MarkChanged_140d2a410 status=cleaned name=Net_MarkChanged_140d2a410 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140d2a410(const u8* entity)
{
    MarkNetworkChange(entity - 0x5e6d);
}

// @decomp va=0x140d34450 symbol=Net_MarkChanged_140d34450 status=cleaned name=Net_MarkChanged_140d34450 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140d34450(const u8* entity)
{
    MarkNetworkChange(entity - 0xab8);
}

// @decomp va=0x140d88fa0 symbol=Net_MarkChanged_140d88fa0 status=cleaned name=Net_MarkChanged_140d88fa0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140d88fa0(const u8* entity)
{
    MarkNetworkChange(entity - 0x5a38);
}

// @decomp va=0x140d88fd0 symbol=Net_MarkChanged_140d88fd0 status=cleaned name=Net_MarkChanged_140d88fd0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140d88fd0(const u8* entity)
{
    MarkNetworkChange(entity - 0x5d88);
}

// @decomp va=0x140d89000 symbol=Net_MarkChanged_140d89000 status=cleaned name=Net_MarkChanged_140d89000 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140d89000(const u8* entity)
{
    MarkNetworkChange(entity - 0x6538);
}

// @decomp va=0x140d89030 symbol=Net_MarkChanged_140d89030 status=cleaned name=Net_MarkChanged_140d89030 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140d89030(const u8* entity)
{
    MarkNetworkChange(entity - 0x66e0);
}

// @decomp va=0x140d89070 symbol=Net_MarkChanged_140d89070 status=cleaned name=Net_MarkChanged_140d89070 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140d89070(const u8* entity)
{
    MarkNetworkChange(entity - 0x6790);
}

// @decomp va=0x140d890a0 symbol=Net_MarkChanged_140d890a0 status=cleaned name=Net_MarkChanged_140d890a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140d890a0(const u8* entity)
{
    MarkNetworkChange(entity - 0x6818);
}

// @decomp va=0x140d890d0 symbol=Net_MarkChanged_140d890d0 status=cleaned name=Net_MarkChanged_140d890d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140d890d0(const u8* entity)
{
    MarkNetworkChange(entity - 0x6830);
}

// @decomp va=0x140d89100 symbol=Net_MarkChanged_140d89100 status=cleaned name=Net_MarkChanged_140d89100 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140d89100(const u8* entity)
{
    MarkNetworkChange(entity - 0x68b8);
}

// @decomp va=0x140d89130 symbol=Net_MarkChanged_140d89130 status=cleaned name=Net_MarkChanged_140d89130 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140d89130(const u8* entity)
{
    MarkNetworkChange(entity - 0x68bc);
}

// @decomp va=0x140d89160 symbol=Net_MarkChanged_140d89160 status=cleaned name=Net_MarkChanged_140d89160 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140d89160(const u8* entity)
{
    MarkNetworkChange(entity - 0x68c0);
}

// @decomp va=0x140d89300 symbol=Net_MarkChanged_140d89300 status=cleaned name=Net_MarkChanged_140d89300 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140d89300(const u8* entity)
{
    MarkNetworkChange(entity - 0x6ab0);
}

// @decomp va=0x140d89330 symbol=Net_MarkChanged_140d89330 status=cleaned name=Net_MarkChanged_140d89330 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140d89330(const u8* entity)
{
    MarkNetworkChange(entity - 0x6af0);
}

// @decomp va=0x140d89360 symbol=Net_MarkChanged_140d89360 status=cleaned name=Net_MarkChanged_140d89360 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140d89360(const u8* entity)
{
    MarkNetworkChange(entity - 0x6b8c);
}

// @decomp va=0x140d89390 symbol=Net_MarkChanged_140d89390 status=cleaned name=Net_MarkChanged_140d89390 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140d89390(const u8* entity)
{
    MarkNetworkChange(entity - 0x6b90);
}

// @decomp va=0x140d893c0 symbol=Net_MarkChanged_140d893c0 status=cleaned name=Net_MarkChanged_140d893c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140d893c0(const u8* entity)
{
    MarkNetworkChange(entity - 0x6bc8);
}

// @decomp va=0x140d89400 symbol=Net_MarkChanged_140d89400 status=cleaned name=Net_MarkChanged_140d89400 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140d89400(const u8* entity)
{
    MarkNetworkChange(entity - 0x6e68);
}

// @decomp va=0x140d89430 symbol=Net_MarkChanged_140d89430 status=cleaned name=Net_MarkChanged_140d89430 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140d89430(const u8* entity)
{
    MarkNetworkChange(entity - 0x7208);
}

// @decomp va=0x140d89460 symbol=Net_MarkChanged_140d89460 status=cleaned name=Net_MarkChanged_140d89460 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140d89460(const u8* entity)
{
    MarkNetworkChange(entity - 0x7448);
}

// @decomp va=0x140d89490 symbol=Net_MarkChanged_140d89490 status=cleaned name=Net_MarkChanged_140d89490 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140d89490(const u8* entity)
{
    MarkNetworkChange(entity - 0x7640);
}

// @decomp va=0x140d894c0 symbol=Net_MarkChanged_140d894c0 status=cleaned name=Net_MarkChanged_140d894c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140d894c0(const u8* entity)
{
    MarkNetworkChange(entity - 0x7894);
}

// @decomp va=0x140d89540 symbol=Net_MarkChanged_140d89540 status=cleaned name=Net_MarkChanged_140d89540 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140d89540(const u8* entity)
{
    MarkNetworkChange(entity - 0x7a38);
}

// @decomp va=0x140fea840 symbol=Net_MarkChanged_140fea840 status=cleaned name=Net_MarkChanged_140fea840 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140fea840(const u8* entity)
{
    MarkNetworkChange(entity - 0x1200);
}

// @decomp va=0x140fea870 symbol=Net_MarkChanged_140fea870 status=cleaned name=Net_MarkChanged_140fea870 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140fea870(const u8* entity)
{
    MarkNetworkChange(entity - 0x12e8);
}

// @decomp va=0x14102d7f0 symbol=Net_MarkChanged_14102d7f0 status=cleaned name=Net_MarkChanged_14102d7f0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Net_MarkChanged_14102d7f0(const u8* entity)
{
    MarkNetworkChange(entity - 0x6a90);
}

// @decomp va=0x140b38310 symbol=Net_MarkChanged_140b38310 status=cleaned name=Net_MarkChanged_140b38310 subsys=particles
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140b38310(const u8* entity)
{
    MarkNetworkChange(entity + 0x18);
}

// @decomp va=0x140b38a00 symbol=Net_MarkChanged_140b38a00 status=cleaned name=Net_MarkChanged_140b38a00 subsys=particles
extern "C" DECOMP_NOINLINE void Net_MarkChanged_140b38a00(const u8* entity)
{
    MarkNetworkChange(entity + 0x58);
}

// @decomp va=0x140c2d2c0 symbol=Net_Set_140c2d2c0 status=cleaned name=Net_Set_140c2d2c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140c2d2c0(u8* entity, u32 value)
{
    if (*reinterpret_cast<u32*>(entity + 0x15e0) == value)
        return;
    MarkNetworkChange(entity + 0x58);
    *reinterpret_cast<u32*>(entity + 0x15e0) = value;
}

// @decomp va=0x140d8a650 symbol=Net_Set_140d8a650 status=cleaned name=Net_Set_140d8a650 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140d8a650(u8* entity, u32 value)
{
    if (*reinterpret_cast<u32*>(entity + 0x13a0) == value)
        return;
    MarkNetworkChange(entity + 0x58);
    *reinterpret_cast<u32*>(entity + 0x13a0) = value;
}

// @decomp va=0x140d8a6a0 symbol=Net_Set_140d8a6a0 status=cleaned name=Net_Set_140d8a6a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140d8a6a0(u8* entity, u32 value)
{
    if (*reinterpret_cast<u32*>(entity + 0x139c) == value)
        return;
    MarkNetworkChange(entity + 0x58);
    *reinterpret_cast<u32*>(entity + 0x139c) = value;
}

// @decomp va=0x140d8f130 symbol=Net_Set_140d8f130 status=cleaned name=Net_Set_140d8f130 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140d8f130(u8* entity, u32 value)
{
    if (*reinterpret_cast<u32*>(entity + 0xc74) == value)
        return;
    MarkNetworkChange(entity + 0x58);
    *reinterpret_cast<u32*>(entity + 0xc74) = value;
}

// @decomp va=0x140dc5a90 symbol=Net_Set_140dc5a90 status=cleaned name=Net_Set_140dc5a90 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140dc5a90(u8* entity, u32 value)
{
    if (*reinterpret_cast<u32*>(entity + 0x6348) == value)
        return;
    MarkNetworkChange(entity + 0x58);
    *reinterpret_cast<u32*>(entity + 0x6348) = value;
}

// @decomp va=0x140dd8920 symbol=Net_Set_140dd8920 status=cleaned name=Net_Set_140dd8920 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140dd8920(u8* entity, u32 value)
{
    if (*reinterpret_cast<u32*>(entity + 0x74a0) == value)
        return;
    MarkNetworkChange(entity + 0x58);
    *reinterpret_cast<u32*>(entity + 0x74a0) = value;
}

// @decomp va=0x140dfb700 symbol=Net_Set_140dfb700 status=cleaned name=Net_Set_140dfb700 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140dfb700(u8* entity, u32 value)
{
    if (*reinterpret_cast<u32*>(entity + 0x1398) == value)
        return;
    MarkNetworkChange(entity + 0x58);
    *reinterpret_cast<u32*>(entity + 0x1398) = value;
}

// @decomp va=0x140e980f0 symbol=Net_Set_140e980f0 status=cleaned name=Net_Set_140e980f0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Net_Set_140e980f0(u8* entity, u32 value)
{
    if (*reinterpret_cast<u32*>(entity + 0x5b44) == value)
        return;
    MarkNetworkChange(entity + 0x58);
    *reinterpret_cast<u32*>(entity + 0x5b44) = value;
}

// @decomp va=0x140b5f270 symbol=Net_Set_140b5f270 status=cleaned name=Net_Set_140b5f270 subsys=particles
extern "C" DECOMP_NOINLINE void Net_Set_140b5f270(u8* entity, u8 value)
{
    if (*reinterpret_cast<u8*>(entity + 0xfc) == value)
        return;
    MarkNetworkChange(entity + 0x58);
    *reinterpret_cast<u8*>(entity + 0xfc) = value;
}

// @decomp va=0x140becea0 symbol=Net_Set_140becea0 status=cleaned name=Net_Set_140becea0 subsys=particles
extern "C" DECOMP_NOINLINE void Net_Set_140becea0(u8* entity, u8 value)
{
    if (*reinterpret_cast<u8*>(entity + 0x6956) == value)
        return;
    MarkNetworkChange(entity + 0x58);
    *reinterpret_cast<u8*>(entity + 0x6956) = value;
}

// @decomp va=0x140cdc030 symbol=Net_Set_140cdc030 status=cleaned name=Net_Set_140cdc030 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140cdc030(u8* entity, u8 value)
{
    if (*reinterpret_cast<u8*>(entity + 0x170d) == value)
        return;
    MarkNetworkChange(entity + 0x58);
    *reinterpret_cast<u8*>(entity + 0x170d) = value;
}

// @decomp va=0x140d6e2f0 symbol=Net_Set_140d6e2f0 status=cleaned name=Net_Set_140d6e2f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140d6e2f0(u8* entity, u8 value)
{
    if (*reinterpret_cast<u8*>(entity + 0xb18) == value)
        return;
    MarkNetworkChange(entity + 0x58);
    *reinterpret_cast<u8*>(entity + 0xb18) = value;
}

// @decomp va=0x140d6f8e0 symbol=Net_Set_140d6f8e0 status=cleaned name=Net_Set_140d6f8e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140d6f8e0(u8* entity, u8 value)
{
    if (*reinterpret_cast<u8*>(entity + 0x6a8c) == value)
        return;
    MarkNetworkChange(entity + 0x58);
    *reinterpret_cast<u8*>(entity + 0x6a8c) = value;
}

// @decomp va=0x140dfe390 symbol=Net_Set_140dfe390 status=cleaned name=Net_Set_140dfe390 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140dfe390(u8* entity, u8 value)
{
    if (*reinterpret_cast<u8*>(entity + 0x1425) == value)
        return;
    MarkNetworkChange(entity + 0x58);
    *reinterpret_cast<u8*>(entity + 0x1425) = value;
}

// @decomp va=0x14102d7a0 symbol=Net_Set_14102d7a0 status=cleaned name=Net_Set_14102d7a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Net_Set_14102d7a0(u8* entity, u8 value)
{
    if (*reinterpret_cast<u8*>(entity + 0x6b69) == value)
        return;
    MarkNetworkChange(entity + 0x58);
    *reinterpret_cast<u8*>(entity + 0x6b69) = value;
}

// @decomp va=0x140b62ed0 symbol=Net_Set_140b62ed0 status=cleaned name=Net_Set_140b62ed0 subsys=particles
extern "C" DECOMP_NOINLINE void Net_Set_140b62ed0(u8* entity, float value)
{
    float& current = *reinterpret_cast<float*>(entity + 0x2548);
    if (current != value)
    {
        MarkNetworkChange(entity + 0x58);
        current = value;
    }
}

// @decomp va=0x140ccb150 symbol=Net_Set_140ccb150 status=cleaned name=Net_Set_140ccb150 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140ccb150(u8* entity, float value)
{
    float& current = *reinterpret_cast<float*>(entity + 0xb44);
    if (current != value)
    {
        MarkNetworkChange(entity + 0x58);
        current = value;
    }
}

// @decomp va=0x140d6e330 symbol=Net_Set_140d6e330 status=cleaned name=Net_Set_140d6e330 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140d6e330(u8* entity, float value)
{
    float& current = *reinterpret_cast<float*>(entity + 0xb1c);
    if (current != value)
    {
        MarkNetworkChange(entity + 0x58);
        current = value;
    }
}

// @decomp va=0x140d6e380 symbol=Net_Set_140d6e380 status=cleaned name=Net_Set_140d6e380 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140d6e380(u8* entity, float value)
{
    float& current = *reinterpret_cast<float*>(entity + 0xb20);
    if (current != value)
    {
        MarkNetworkChange(entity + 0x58);
        current = value;
    }
}

// @decomp va=0x140d6e3d0 symbol=Net_Set_140d6e3d0 status=cleaned name=Net_Set_140d6e3d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140d6e3d0(u8* entity, float value)
{
    float& current = *reinterpret_cast<float*>(entity + 0xb24);
    if (current != value)
    {
        MarkNetworkChange(entity + 0x58);
        current = value;
    }
}

// @decomp va=0x140d6e420 symbol=Net_Set_140d6e420 status=cleaned name=Net_Set_140d6e420 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140d6e420(u8* entity, float value)
{
    float& current = *reinterpret_cast<float*>(entity + 0xb28);
    if (current != value)
    {
        MarkNetworkChange(entity + 0x58);
        current = value;
    }
}

// @decomp va=0x140dd64f0 symbol=Net_Set_140dd64f0 status=cleaned name=Net_Set_140dd64f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140dd64f0(u8* entity, float value)
{
    float& current = *reinterpret_cast<float*>(entity + 0x6130);
    if (current != value)
    {
        MarkNetworkChange(entity + 0x58);
        current = value;
    }
}

// @decomp va=0x140c159b0 symbol=Net_Set_140c159b0 status=cleaned name=Net_Set_140c159b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140c159b0(u8* entity, int slot, const u32& value)
{
    u32& current = reinterpret_cast<u32*>(entity + 0xbe0)[slot];
    if (std::memcmp(&current, &value, sizeof(current)) != 0)
    {
        MarkNetworkChange(entity + 0x58);
        current = value;
    }
}

// @decomp va=0x140c16240 symbol=Net_Set_140c16240 status=cleaned name=Net_Set_140c16240 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140c16240(u8* entity, int slot, const u32& value)
{
    u32& current = reinterpret_cast<u32*>(entity + 0xba8)[slot];
    if (std::memcmp(&current, &value, sizeof(current)) != 0)
    {
        MarkNetworkChange(entity + 0x58);
        current = value;
    }
}

// @decomp va=0x140c169a0 symbol=Net_Set_140c169a0 status=cleaned name=Net_Set_140c169a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140c169a0(u8* entity, int slot, const u32& value)
{
    u32& current = reinterpret_cast<u32*>(entity + 0xba0)[slot];
    if (std::memcmp(&current, &value, sizeof(current)) != 0)
    {
        MarkNetworkChange(entity + 0x58);
        current = value;
    }
}

// @decomp va=0x140c171d0 symbol=Net_Set_140c171d0 status=cleaned name=Net_Set_140c171d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140c171d0(u8* entity, int slot, const u32& value)
{
    u32& current = reinterpret_cast<u32*>(entity + 0xb60)[slot];
    if (std::memcmp(&current, &value, sizeof(current)) != 0)
    {
        MarkNetworkChange(entity + 0x58);
        current = value;
    }
}

// @decomp va=0x140c17a60 symbol=Net_Set_140c17a60 status=cleaned name=Net_Set_140c17a60 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140c17a60(u8* entity, int slot, const u32& value)
{
    u32& current = reinterpret_cast<u32*>(entity + 0xb3c)[slot];
    if (std::memcmp(&current, &value, sizeof(current)) != 0)
    {
        MarkNetworkChange(entity + 0x58);
        current = value;
    }
}

// @decomp va=0x140df9e50 symbol=Net_Set_140df9e50 status=cleaned name=Net_Set_140df9e50 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140df9e50(u8* entity)
{
    if (*reinterpret_cast<u8*>(entity + 0x12f4) == 1)
        return;
    MarkNetworkChange(entity + 0x58);
    *reinterpret_cast<u8*>(entity + 0x12f4) = 1;
}

// @decomp va=0x140df9e90 symbol=Net_Set_140df9e90 status=cleaned name=Net_Set_140df9e90 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140df9e90(u8* entity)
{
    if (*reinterpret_cast<u8*>(entity + 0x12f4) == 0)
        return;
    MarkNetworkChange(entity + 0x58);
    *reinterpret_cast<u8*>(entity + 0x12f4) = 0;
}

// @decomp va=0x140e337d0 symbol=Net_Set_140e337d0 status=cleaned name=Net_Set_140e337d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140e337d0(u8* entity)
{
    if (*reinterpret_cast<u8*>(entity + 0xd3c) == 1)
        return;
    MarkNetworkChange(entity + 0x58);
    *reinterpret_cast<u8*>(entity + 0xd3c) = 1;
}

// @decomp va=0x140ec03b0 symbol=Net_Set_140ec03b0 status=cleaned name=Net_Set_140ec03b0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Net_Set_140ec03b0(u8* entity)
{
    if (*reinterpret_cast<u8*>(entity + 0x64ac) == 1)
        return;
    MarkNetworkChange(entity + 0x58);
    *reinterpret_cast<u8*>(entity + 0x64ac) = 1;
}

// @decomp va=0x140ec03f0 symbol=Net_Set_140ec03f0 status=cleaned name=Net_Set_140ec03f0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Net_Set_140ec03f0(u8* entity)
{
    if (*reinterpret_cast<u8*>(entity + 0x64ac) == 0)
        return;
    MarkNetworkChange(entity + 0x58);
    *reinterpret_cast<u8*>(entity + 0x64ac) = 0;
}

// @decomp va=0x140c2d3a0 symbol=Net_Set_140c2d3a0 status=cleaned name=Net_Set_140c2d3a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140c2d3a0(u8* entity)
{
    if (*reinterpret_cast<u32*>(entity + 0x15e0) == 0)
        return;
    MarkNetworkChange(entity + 0x58);
    *reinterpret_cast<u32*>(entity + 0x15e0) = 0;
}

// @decomp va=0x140d8bbc0 symbol=Net_Set_140d8bbc0 status=cleaned name=Net_Set_140d8bbc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140d8bbc0(u8* entity)
{
    if (*reinterpret_cast<u32*>(entity + 0x3a4) == 1)
        return;
    MarkNetworkChange(entity + 0x58);
    *reinterpret_cast<u32*>(entity + 0x3a4) = 1;
}

// @decomp va=0x140f9ead0 symbol=Net_Set_140f9ead0 status=cleaned name=Net_Set_140f9ead0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Net_Set_140f9ead0(u8* entity)
{
    if (*reinterpret_cast<u32*>(entity + 0x4c4) == 0)
        return;
    MarkNetworkChange(entity + 0x58);
    *reinterpret_cast<u32*>(entity + 0x4c4) = 0;
}

// @decomp va=0x140f9eb10 symbol=Net_Set_140f9eb10 status=cleaned name=Net_Set_140f9eb10 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Net_Set_140f9eb10(u8* entity)
{
    if (*reinterpret_cast<u32*>(entity + 0x4c4) == 7)
        return;
    MarkNetworkChange(entity + 0x58);
    *reinterpret_cast<u32*>(entity + 0x4c4) = 7;
}

// @decomp va=0x140c1f350 symbol=Net_Set_140c1f350 status=cleaned name=Net_Set_140c1f350 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140c1f350(u8* entity, u8 value)
{
    u8& current = *reinterpret_cast<u8*>(entity + 0x15e0);
    MarkNetworkChange(entity + 0x58);
    current = value;
}

// @decomp va=0x140c2d300 symbol=Net_Set_140c2d300 status=cleaned name=Net_Set_140c2d300 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140c2d300(u8* entity, u32 mask)
{
    u32& current = *reinterpret_cast<u32*>(entity + 0x15e0);
    const u32 previous = current;
    const u32 value = previous | mask;
    if (previous != value)
    {
        MarkNetworkChange(entity + 0x58);
        current = value;
    }
}

// @decomp va=0x140c2d350 symbol=Net_Set_140c2d350 status=cleaned name=Net_Set_140c2d350 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140c2d350(u8* entity, u32 mask)
{
    u32& current = *reinterpret_cast<u32*>(entity + 0x15e0);
    const u32 previous = current;
    const u32 value = previous & ~mask;
    if (previous != value)
    {
        MarkNetworkChange(entity + 0x58);
        current = value;
    }
}

// @decomp va=0x140bf1f30 symbol=Net_SetString_140bf1f30 status=cleaned name=Net_SetString_140bf1f30 subsys=particles
extern "C" DECOMP_NOINLINE void Net_SetString_140bf1f30(u8* entity, const char* text)
{
    char* dest = reinterpret_cast<char*>(entity + 0x6e18);
    MarkNetworkChange(entity + 0x58);
    std::strncpy(dest, text, 32);
    dest[31] = 0;
}

// @decomp va=0x140cdf9b0 symbol=Net_SetString_140cdf9b0 status=cleaned name=Net_SetString_140cdf9b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_SetString_140cdf9b0(u8* entity, const char* text)
{
    char* dest = reinterpret_cast<char*>(entity + 0x5908);
    MarkNetworkChange(entity + 0x58);
    std::strncpy(dest, text, 64);
    dest[63] = 0;
}

// @decomp va=0x140d6e470 symbol=Net_SetString_140d6e470 status=cleaned name=Net_SetString_140d6e470 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_SetString_140d6e470(u8* entity, const char* text)
{
    char* dest = reinterpret_cast<char*>(entity + 0xbac);
    MarkNetworkChange(entity + 0x58);
    std::strncpy(dest, text, 128);
    dest[127] = 0;
}

// @decomp va=0x140dfb520 symbol=Net_SetString_140dfb520 status=cleaned name=Net_SetString_140dfb520 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_SetString_140dfb520(u8* entity, const char* text)
{
    char* dest = reinterpret_cast<char*>(entity + 0x1330);
    MarkNetworkChange(entity + 0x58);
    std::strncpy(dest, text, 32);
    dest[31] = 0;
}

// @decomp va=0x140dfb570 symbol=Net_SetString_140dfb570 status=cleaned name=Net_SetString_140dfb570 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_SetString_140dfb570(u8* entity, const char* text)
{
    char* dest = reinterpret_cast<char*>(entity + 0x1350);
    MarkNetworkChange(entity + 0x58);
    std::strncpy(dest, text, 64);
    dest[63] = 0;
}

// @decomp va=0x140ebf290 symbol=Net_SetString_140ebf290 status=cleaned name=Net_SetString_140ebf290 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Net_SetString_140ebf290(u8* entity, const char* text)
{
    char* dest = reinterpret_cast<char*>(entity + 0x6560);
    MarkNetworkChange(entity + 0x58);
    std::strncpy(dest, text, 32);
    dest[31] = 0;
}

// @decomp va=0x140fbbeb0 symbol=Net_SetString_140fbbeb0 status=cleaned name=Net_SetString_140fbbeb0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Net_SetString_140fbbeb0(u8* entity, const char* text)
{
    char* dest = reinterpret_cast<char*>(entity + 0x5994);
    MarkNetworkChange(entity + 0x58);
    std::strncpy(dest, text, 32);
    dest[31] = 0;
}

// @decomp va=0x140b6cb80 symbol=Net_Set_140b6cb80 status=cleaned name=Net_Set_140b6cb80 subsys=particles
extern "C" DECOMP_NOINLINE void Net_Set_140b6cb80(u8* entity, float value)
{
    value = 102.3f < value ? 102.3f : value;
    float& current = *reinterpret_cast<float*>(entity + 0xb84);
    if (current != value)
    {
        MarkNetworkChange(entity + 0x58);
        current = value;
    }
}

// @decomp va=0x140b6cbd0 symbol=Net_Set_140b6cbd0 status=cleaned name=Net_Set_140b6cbd0 subsys=particles
extern "C" DECOMP_NOINLINE void Net_Set_140b6cbd0(u8* entity, float value)
{
    value = 102.3f < value ? 102.3f : value;
    float& current = *reinterpret_cast<float*>(entity + 0xb88);
    if (current != value)
    {
        MarkNetworkChange(entity + 0x58);
        current = value;
    }
}

// @decomp va=0x140ce5120 symbol=Net_Set_140ce5120 status=cleaned name=Net_Set_140ce5120 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140ce5120(u8* entity, float value)
{
    *reinterpret_cast<float*>(entity + 0x5bc) = value;
    float& current = *reinterpret_cast<float*>(entity + 0x5c4);
    if (current != value)
    {
        MarkNetworkChange(entity + 0x58);
        current = value;
    }
}

// @decomp va=0x140d8f170 symbol=Net_Set_140d8f170 status=cleaned name=Net_Set_140d8f170 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_Set_140d8f170(u8* entity)
{
    u32& current = *reinterpret_cast<u32*>(entity + 0xc74);
    const u32 previous = current;
    const u32 value = previous + 1;
    if (previous != value)
    {
        MarkNetworkChange(entity + 0x58);
        current = value;
    }
}

// @decomp va=0x14101cbf0 symbol=Net_Set_14101cbf0 status=cleaned name=Net_Set_14101cbf0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Net_Set_14101cbf0(u8* entity, u32 limit)
{
    const int count = *reinterpret_cast<int*>(entity + 0x1ac8);
    u32 value = count <= 0 ? 0 : count;
    if (limit < value)
        value = limit;
    u32& current = *reinterpret_cast<u32*>(entity + 0x1224);
    if (current != value)
    {
        MarkNetworkChange(entity + 0x58);
        current = value;
    }
}
