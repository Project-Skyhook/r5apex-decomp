// @decomp-flags /fp:precise
// Server networked field change setters for CScriptNetData tables and entity flags.
#include "tier0/platform.h"
#include <intrin.h>

namespace EntityFieldChanges
{
struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368
extern "C" void SetProgressLimit_140D0C0C0(u8*, int);
extern "C" void Prepare_140CC91B0(u8*);
extern "C" void Reset_140B468C0(u8*);

static FORCEINLINE bool NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
    {
        _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
        return true;
    }
    return false;
}

}
using namespace EntityFieldChanges;

// @decomp va=0x140c15860 symbol=SetIndexedField_140C15860 status=cleaned name=SetIndexedField_140C15860 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetIndexedField_140C15860(u8* entity, int index, u8 value)
{
    u8& field = reinterpret_cast<u8*>(entity + 0xb10)[index];
    if (field != value)
    {
        u8 updated = value;
        if (NetworkStateChanged(entity))
            updated = static_cast<volatile u8&>(value);
        field = updated;
    }
}

// @decomp va=0x140c15950 symbol=SetIndexedField_140C15950 status=cleaned name=CScriptNetData_SNDC_GLOBAL::vfunc_289 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetIndexedField_140C15950(u8* entity, int index, float value)
{
    float& field = reinterpret_cast<float*>(entity + 0xb80)[index];
    if (reinterpret_cast<volatile u32&>(field) != reinterpret_cast<u32&>(value))
    {
        float updated = value;
        if (NetworkStateChanged(entity))
            updated = static_cast<volatile float&>(value);
        field = updated;
    }
}

// @decomp va=0x140c161e0 symbol=SetIndexedField_140C161E0 status=cleaned name=CScriptNetData_SNDC_PLAYER_GLOBAL::vfunc_289 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetIndexedField_140C161E0(u8* entity, int index, float value)
{
    float& field = reinterpret_cast<float*>(entity + 0xb88)[index];
    if (reinterpret_cast<volatile u32&>(field) != reinterpret_cast<u32&>(value))
    {
        float updated = value;
        if (NetworkStateChanged(entity))
            updated = static_cast<volatile float&>(value);
        field = updated;
    }
}

// @decomp va=0x140c17170 symbol=SetIndexedField_140C17170 status=cleaned name=CScriptNetData_SNDC_TITAN_SOUL::vfunc_289 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetIndexedField_140C17170(u8* entity, int index, float value)
{
    float& field = reinterpret_cast<float*>(entity + 0xb40)[index];
    if (reinterpret_cast<volatile u32&>(field) != reinterpret_cast<u32&>(value))
    {
        float updated = value;
        if (NetworkStateChanged(entity))
            updated = static_cast<volatile float&>(value);
        field = updated;
    }
}

// @decomp va=0x140c17a00 symbol=SetIndexedField_140C17A00 status=cleaned name=CScriptNetData_SNDC_DEATH_BOX::vfunc_289 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetIndexedField_140C17A00(u8* entity, int index, float value)
{
    float& field = reinterpret_cast<float*>(entity + 0xb38)[index];
    if (reinterpret_cast<volatile u32&>(field) != reinterpret_cast<u32&>(value))
    {
        float updated = value;
        if (NetworkStateChanged(entity))
            updated = static_cast<volatile float&>(value);
        field = updated;
    }
}

// @decomp va=0x140cc92b0 symbol=EnableEntityFlag_140CC92B0 status=cleaned name=EnableEntityFlag subsys=server_and_world
extern "C" DECOMP_NOINLINE void EnableEntityFlag_140CC92B0(u8* entity)
{
    Prepare_140CC91B0(entity);
    if (entity[0xdc2] != 1)
    {
        NetworkStateChanged(entity);
        entity[0xdc2] = 1;
    }
}

// @decomp va=0x140d0c1a0 symbol=SetProgress_140D0C1A0 status=cleaned name=SetProgress subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetProgress_140D0C1A0(u8* entity, int value)
{
    int& progress = *reinterpret_cast<int*>(entity + 0xabc);
    if (progress != value)
    {
        NetworkStateChanged(entity);
        progress = value;
    }
    if (*reinterpret_cast<int*>(entity + 0xab8) < progress)
        SetProgressLimit_140D0C0C0(entity, progress);
}

// @decomp va=0x140ddc3d0 symbol=ResetEntityValue_140DDC3D0 status=cleaned name=ResetEntityValue subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResetEntityValue_140DDC3D0(u8* entity)
{
    Reset_140B468C0(entity);
    NetworkStateChanged(entity);
    *reinterpret_cast<int*>(entity + 0x6914) = 0;
}
