// @decomp-ltcg
#include "tier1/stricmp.h"
#include <intrin.h>

extern "C"
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}
}

namespace
{
struct Camera
{
    void** methods;
    u8 pad[0x15 - 8];
    u8 modes[2];
};
struct Player
{
    u8 reserved[0x6590];
    Camera camera;
};
extern "C" void Warning_1408DDB70(const char*, ...);

template<int index>
static FORCEINLINE void SetMode(Player* self, u8 mode)
{
    if (self->camera.modes[index] != mode)
    {
        // Keep the player base live while the camera is notified of the field change.
        u64 address;
        _addcarry_u64(0, reinterpret_cast<u64>(self), 0, &address);
        using Notify = void (*)(Camera*, u8*);
        reinterpret_cast<Notify>(self->camera.methods[0])(&self->camera, &reinterpret_cast<Player*>(address)->camera.modes[index]);
        self->camera.modes[index] = mode;
    }
}
}

// @decomp va=0x140dc4920 size=154 symbol=SetCameraMode_140DC4920 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetCameraMode_140DC4920(Player* self, const char* name)
{
    if (Compare_140466D30(name, "freelook") == 0)
        SetMode<0>(self, 1);
    else if (Compare_140466D30(name, "orbit") == 0)
        SetMode<0>(self, 0);
    else
        Warning_1408DDB70("Invalid mode. Valid modes: freelook, orbit.\n");
}

// @decomp va=0x140dc49c0 size=154 symbol=SetCameraMode_140DC49C0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetCameraMode_140DC49C0(Player* self, const char* name)
{
    if (Compare_140466D30(name, "freelook") == 0)
        SetMode<1>(self, 1);
    else if (Compare_140466D30(name, "orbit") == 0)
        SetMode<1>(self, 0);
    else
        Warning_1408DDB70("Invalid mode. Valid modes: freelook, orbit.\n");
}
