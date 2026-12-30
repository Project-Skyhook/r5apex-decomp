// Server CVGuiScreen material, panel name, and size setters.
// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerVGuiScreen
{
struct EntityList
{
    u8 reserved[0x10];
    float time;
    u8 reserved2[0x2c];
    int tick;
    u8 reserved3[0x34];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368


static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
}


template<typename T>
static FORCEINLINE void Set(u8* entity, size_t offset, T next)
{
    T& field = *reinterpret_cast<T*>(entity + offset);
    if (field != next)
    {
        NetworkStateChanged(entity);
        field = next;
    }
}

struct Vector { float x, y, z; };

struct StringTable;
struct Methods
{
    void* reserved[8];
    int (*add)(StringTable*, bool, const char*, int, const void*);
    int (*lookup)(StringTable*, const char*);
};

struct StringTable { Methods* methods; };
extern "C" StringTable* g_screenNames_14D4ECC10;
extern "C" StringTable* g_materials_14D4EC4B8;
extern "C" void SetBounds_140B73330(u8*, const Vector*, const Vector*);
}
using namespace ServerVGuiScreen;

// @decomp va=0x140e3fd00 symbol=VGuiScreen_UpdateMaterial_140E3FD00 status=cleaned name=CVGuiScreen::UpdateMaterial subsys=server_and_world
extern "C" DECOMP_NOINLINE void VGuiScreen_UpdateMaterial_140E3FD00(u8* entity)
{
    if (*reinterpret_cast<int*>(entity + 0xb2c) == 0x3ff)
    {
        const char* name = *reinterpret_cast<const char**>(entity + 0xb10);
        if (name)
        {
            int rawIndex = g_materials_14D4EC4B8->methods->lookup(g_materials_14D4EC4B8, name);
            int index = rawIndex != 0xffff ? rawIndex : 0;
            if (!index)
                Set(entity, 0xb2c, 0x3ff);
            else
                Set(entity, 0xb2c, index);
        }
    }
}

// @decomp va=0x140e3fee0 symbol=VGuiScreen_SetPanelName_140E3FEE0 status=cleaned name=VGuiScreen_SetPanelName subsys=server_and_world
extern "C" DECOMP_NOINLINE void VGuiScreen_SetPanelName_140E3FEE0(u8* entity, const char* name)
{
    int index = g_screenNames_14D4ECC10->methods->add(g_screenNames_14D4ECC10, true, name, -1, nullptr);
    Set(entity, 0xb24, index);
}

// @decomp va=0x140e3ff50 symbol=VGuiScreen_SetActualSize_140E3FF50 status=cleaned name=VGuiScreen_SetActualSize subsys=server_and_world
extern "C" DECOMP_NOINLINE void VGuiScreen_SetActualSize_140E3FF50(u8* entity, float width, float height)
{
    Set(entity, 0xb1c, width);
    Set(entity, 0xb20, height);
    Vector mins = {0, 0, -0.1f};
    Vector maxs = {0, 0, 0.1f};
    if (width > 0)
        maxs.x = width;
    else
        mins.x = width;
    if (height > 0)
        maxs.y = height;
    else
        mins.y = height;
    SetBounds_140B73330(entity + 0x328, &mins, &maxs);
}

// @decomp va=0x140e3fe40 size=76 symbol=VGuiScreen_Enable_140E3FE40 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void VGuiScreen_Enable_140E3FE40(u8* entity)
{
    if (!(*reinterpret_cast<byte*>(entity + 0xb30) & 1))
    {
        u32 flags = *reinterpret_cast<u32*>(entity + 0xb30);
        u32 next = flags | 1u;
        if (flags != next)
        {
            NetworkStateChanged(entity);
            *reinterpret_cast<u32*>(entity + 0xb30) = next;
        }
    }
}

// @decomp va=0x140e3fe90 size=76 symbol=VGuiScreen_Disable_140E3FE90 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void VGuiScreen_Disable_140E3FE90(u8* entity)
{
    if (*reinterpret_cast<byte*>(entity + 0xb30) & 1)
    {
        u32 flags = *reinterpret_cast<u32*>(entity + 0xb30);
        u32 next = flags & ~1u;
        if (flags != next)
        {
            NetworkStateChanged(entity);
            *reinterpret_cast<u32*>(entity + 0xb30) = next;
        }
    }
}
