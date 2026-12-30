#include "tier0/platform.h"

namespace
{
struct NetworkOwner
{
    virtual void NetworkStateChanged() = 0;
    virtual void NetworkStateChanged(void* field) = 0;
};

struct RandomStream
{
    virtual void SetSeed(int seed) = 0;
    virtual float RandomFloat(float low, float high) = 0;
};

struct MoveHelper
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void ResetTouchList() = 0;

    void* host;
};

struct BoundCallback
{
    void* vtable;
    void (*callback)(void*);
    void* context;
};
}

extern "C" void SizedDelete_14117FCF0(void*, size_t);
extern "C" void Method_140CFC360(void*);
extern "C" s32 PrecacheModelByName_140CFDCC0(const char*);
extern "C" void BreakTouch_140D4B920(void*, void*);
extern "C" u64 ForwardTo_140DC5C90(u64, u64, int, bool);

// @decomp va=0x140d88db0 symbol=NotifyFogChanged status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void NotifyFogChanged(u8* member)
{
    reinterpret_cast<NetworkOwner*>(member - 0x18)->NetworkStateChanged();
}

// @decomp va=0x140d88dc0 symbol=NotifyFogFieldChanged status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void NotifyFogFieldChanged(u8* member, void* field)
{
    reinterpret_cast<NetworkOwner*>(member - 0x18)->NetworkStateChanged(field);
}

// @decomp va=0x140d88dd0 symbol=NotifySkyboxChanged status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void NotifySkyboxChanged(u8* member)
{
    reinterpret_cast<NetworkOwner*>(member - 0x88)->NetworkStateChanged();
}

// @decomp va=0x140d88de0 symbol=NotifySkyboxFieldChanged status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void NotifySkyboxFieldChanged(u8* member, void* field)
{
    reinterpret_cast<NetworkOwner*>(member - 0x88)->NetworkStateChanged(field);
}

// @decomp va=0x140d88df0 symbol=NotifyAudioChanged status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void NotifyAudioChanged(u8* member)
{
    reinterpret_cast<NetworkOwner*>(member - 0x140)->NetworkStateChanged();
}

// @decomp va=0x140d88e00 symbol=NotifyAudioFieldChanged status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void NotifyAudioFieldChanged(u8* member, void* field)
{
    reinterpret_cast<NetworkOwner*>(member - 0x140)->NetworkStateChanged(field);
}

// @decomp va=0x140d54e80 symbol=ServerRandom_SetSeed status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerRandom_SetSeed(u8* self, int seed)
{
    reinterpret_cast<RandomStream*>(self + 8)->SetSeed(seed);
}

// @decomp va=0x140d54e90 symbol=ServerRandom_RandomFloat status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE float ServerRandom_RandomFloat(u8* self, float low, float high)
{
    return reinterpret_cast<RandomStream*>(self + 8)->RandomFloat(low, high);
}

// @decomp va=0x140d6b5c0 symbol=MoveHelperServer_SetHost status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void MoveHelperServer_SetHost(MoveHelper* helper, void* host)
{
    helper->host = host;
    helper->ResetTouchList();
}

// @decomp va=0x140c8fba0 symbol=InvokeBoundCallback status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void InvokeBoundCallback(BoundCallback* self)
{
    self->callback(self->context);
}

// @decomp va=0x140c8e460 symbol=DestroyBoundCallback status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroyBoundCallback(BoundCallback* self, bool freeMemory)
{
    if (freeMemory)
        SizedDelete_14117FCF0(self, sizeof(*self));
}

// @decomp va=0x140e487b0 symbol=Method_140E487B0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Method_140E487B0(void* entity)
{
    if (entity)
        Method_140CFC360(entity);
}

// @decomp va=0x140c31e50 symbol=SpriteOriented_Precache status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SpriteOriented_Precache(u8* self)
{
    const char* model = *reinterpret_cast<const char**>(self + 0x68);
    if (model)
        PrecacheModelByName_140CFDCC0(model);
}

// @decomp va=0x140d52510 symbol=BreakableSurface_BreakTouch status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void BreakableSurface_BreakTouch(u8* self, void* other)
{
    if (!self[0xc44])
        BreakTouch_140D4B920(self, other);
}

// @decomp va=0x140dc5f70 symbol=Player_Forward_DC5F70 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE u64 Player_Forward_DC5F70(u64 self, u64 arg)
{
    return ForwardTo_140DC5C90(self, arg, -1, false);
}

// @decomp va=0x140cc5800 symbol=ForwardThirdArgument_CC5800 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE u64 ForwardThirdArgument_CC5800(void* self, void*, void* value)
{
    using Method = u64 (*)(void*, void*);
    return (*reinterpret_cast<Method**>(self))[0x8c8 / 8](self, value);
}
