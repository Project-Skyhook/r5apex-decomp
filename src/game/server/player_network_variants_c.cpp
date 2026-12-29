// Server player networked state setters and CFunctor3 release helper.
#include "tier0/platform.h"
#include <intrin.h>

extern "C" void ScriptError(const char*, ...);
extern "C" void*** g_pEngineServer;

namespace
{
template<unsigned Slot>
FORCEINLINE void NotifyPlayer(void*** entity)
{
    using IsPlayer = bool (*)(void*);
    if (!entity || !reinterpret_cast<IsPlayer>((*entity)[0x2e8 / 8])(entity))
    {
        ScriptError("Given ent isn't a player.");
        return;
    }

    using Notify = void (*)(void*, u16);
    u16 index = *reinterpret_cast<u16*>(reinterpret_cast<u8*>(entity) + 0x58);
    reinterpret_cast<Notify>((*g_pEngineServer)[Slot / 8])(g_pEngineServer, index);
}

struct NetworkFields
{
    virtual void OnFieldChanged(void*) = 0;
};

template<unsigned Owner, unsigned Offset, class T>
FORCEINLINE void SetNetworkField(u8* self, T value)
{
    auto* field = reinterpret_cast<T*>(self + Offset);
    if (*field != value)
    {
        auto* owner = reinterpret_cast<NetworkFields*>(reinterpret_cast<u8*>(field) - (Offset - Owner));
        owner->OnFieldChanged(field);
        *field = value;
    }
}

struct FunctorReference
{
    virtual void ScalarDelete(u32 flags) = 0;
    virtual bool OnFinalRelease() = 0;
    long refs;
};
}

// @decomp va=0x140e48180 symbol=Player_Notify4A0 status=cleaned name=Player_Notify4A0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_Notify4A0(void*** entity)
{
    NotifyPlayer<0x4a0>(entity);
}

// @decomp va=0x140e481d0 symbol=Player_Notify4A8 status=cleaned name=Player_Notify4A8 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_Notify4A8(void*** entity)
{
    NotifyPlayer<0x4a8>(entity);
}

// @decomp va=0x140d85550 symbol=CFunctor3_Release status=cleaned name=CFunctor3::Release subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CFunctor3_Release(u8* self)
{
    auto* ref = reinterpret_cast<FunctorReference*>(self + 0x10);
    long count = _InterlockedExchangeAdd(&ref->refs, -1) - 1;
    if (!count)
    {
        if (ref->OnFinalRelease())
            ref->ScalarDelete(1);
        return 0;
    }
    return count;
}

// @decomp va=0x140dd58c0 symbol=Player_SetNetByte5CB8 status=cleaned name=Player_SetNetByte5CB8 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_SetNetByte5CB8(u8* self, u8 value)
{
    SetNetworkField<0x5a90, 0x5cb8>(self, value);
}

// @decomp va=0x140dc48e0 symbol=Player_SetNetByte65A4 status=cleaned name=Player_SetNetByte65A4 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_SetNetByte65A4(u8* self, u8 value)
{
    SetNetworkField<0x6590, 0x65a4>(self, value);
}

// @decomp va=0x140dc5280 symbol=Player_SetNetByte65A9 status=cleaned name=Player_SetNetByte65A9 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_SetNetByte65A9(u8* self, u8 value)
{
    SetNetworkField<0x6590, 0x65a9>(self, value);
}

// @decomp va=0x140dd55c0 symbol=Player_SetNetInt5CC8 status=cleaned name=Player_SetNetInt5CC8 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_SetNetInt5CC8(u8* self, s32 value)
{
    SetNetworkField<0x5a90, 0x5cc8>(self, value);
}

// @decomp va=0x140dd5600 symbol=Player_SetNetInt5CA8 status=cleaned name=Player_SetNetInt5CA8 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_SetNetInt5CA8(u8* self, s32 value)
{
    SetNetworkField<0x5a90, 0x5ca8>(self, value);
}

// @decomp va=0x140dd5700 symbol=Player_SetNetInt5CB4 status=cleaned name=Player_SetNetInt5CB4 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_SetNetInt5CB4(u8* self, s32 value)
{
    SetNetworkField<0x5a90, 0x5cb4>(self, value);
}
