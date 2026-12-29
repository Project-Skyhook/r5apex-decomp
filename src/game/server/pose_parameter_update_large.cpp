// @decomp-flags /fp:precise
// Server entity pose parameter animation cancel, update, and setter helpers.
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>
#include <string.h>

namespace ServerPoseUpdate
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



extern "C" int FindContext_140B5CCB0(u8*, const char*);
extern "C" int AddContext_140B5CD50(u8*, const char*);
extern "C" void UpdateThink_140B5D0B0(u8*, int);
extern "C" float EncodePose_1401D4800(u8*, int, float, float*);
extern "C" void Invalidate_140B5DFD0(u8*, int);

static FORCEINLINE void ClearAnimation(u8* entity, int index)
{
    float& selected = *reinterpret_cast<float*>(entity + size_t(index) * 4 + 0xd6c);
    if (selected != 0.0f)
    {
        selected = 0.0f;
        for (int i = 0; i < 12; ++i)
            if (reinterpret_cast<float*>(entity + 0xd6c)[i] != 0.0f)
                return;
        entity[0xd38] = 0;
        int context = FindContext_140B5CCB0(entity, "PPOT");
        if (context == -1)
            context = AddContext_140B5CD50(entity, "PPOT");
        u8* contexts = *reinterpret_cast<u8**>(entity + 0x98);
        int& tick = *reinterpret_cast<int*>(contexts + context * size_t(32) + 0x18);
        if (tick != -1)
            tick = -1;
        UpdateThink_140B5D0B0(entity, 0);
    }
}

static FORCEINLINE void Store(u8* entity, int index, const float& encoded)
{
    float& old = reinterpret_cast<float*>(entity + 0xd08)[index];
    if (float(fabs(double(old - encoded))) > 0.001f)
    {
        if (memcmp(&old, &encoded, sizeof(float)) != 0)
        {
            NetworkStateChanged(entity);
            old = encoded;
        }
        Invalidate_140B5DFD0(entity, 8);
    }
}
}
using namespace ServerPoseUpdate;

// @decomp va=0x140cc66f0 symbol=CancelPoseAnimation_140CC66F0 status=cleaned name=CancelPoseAnimation subsys=server_and_world
extern "C" DECOMP_NOINLINE void CancelPoseAnimation_140CC66F0(u8* entity, int index)
{
    ClearAnimation(entity, index);
}

// @decomp va=0x140cc6b10 symbol=UpdatePoseParameter_140CC6B10 status=cleaned name=UpdatePoseParameter subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdatePoseParameter_140CC6B10(u8* entity, u8* header, int index, float value)
{
    float encoded;
    if (index >= 0)
        EncodePose_1401D4800(header, index, value, &encoded);
    else
        encoded = 0.0f;
    Store(entity, index, encoded);
}

// @decomp va=0x140cc6bd0 symbol=SetPoseParameter_140CC6BD0 status=cleaned name=SetPoseParameter subsys=server_and_world
extern "C" DECOMP_NOINLINE float SetPoseParameter_140CC6BD0(u8* entity, u8* header, int index, float value)
{
    if (header && index >= 0)
    {
        struct alignas(8) PoseValue { float encoded; } result;
        EncodePose_1401D4800(header, index, value, &result.encoded);
        Store(entity, index, result.encoded);
        ClearAnimation(entity, index);
    }
    return value;
}
