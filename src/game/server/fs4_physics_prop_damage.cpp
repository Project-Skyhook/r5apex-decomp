// @decomp-flags /fp:precise
// CPhysicsProp::vfunc_176: updates sleep state, fires sleep/damage outputs, wakes physics, and updates collision flags.
#include "tier0/platform.h"
#include <intrin.h>

namespace PhysicsPropUpdate
{
struct Globals
{
    u8 pad0[0x10];
    float curtime;
    u8 pad14[0x64];
    short* entityFlags;
};

struct ConVarRef
{
    u8 pad[0x6c];
    int value;
};

struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() = default;

    void Assign(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};

extern "C"
{
    extern Globals* g_globals_14D4EC368;
    extern ConVarRef* g_cvar_1427BC988;

    void BaseVFunc176_140B5D260(u8* self, void* arg);
    void FireOutput_140D0D140(u8* output, const Variant& val, u8* activator, u8* caller, float delay);
    bool CheckPropState_140CF95F0(u8* self);
    void UpdatePhysicsProp_140B5E8C0(u8* self, int flag);
}

static FORCEINLINE void NetworkStateChanged(u8* self)
{
    int index = *reinterpret_cast<u16*>(self + 0x58);
    if (short(index) != -1)
        _InterlockedOr16(g_globals_14D4EC368->entityFlags + short(index) + 32, 0x200);
}

static FORCEINLINE void NetworkStateChanged(u8* self, Globals* globals)
{
    int index = *reinterpret_cast<u16*>(self + 0x58);
    if (short(index) != -1)
        _InterlockedOr16(globals->entityFlags + short(index) + 32, 0x200);
}

template<typename T>
static FORCEINLINE void SetNetField(u8* self, size_t offset, T value)
{
    T& field = *reinterpret_cast<T*>(self + offset);
    if (field != value)
    {
        NetworkStateChanged(self);
        field = value;
    }
}
}
using namespace PhysicsPropUpdate;

// @decomp va=0x140dff340 symbol=PhysicsProp_VFunc176_140DFF340 status=cleaned name=CPhysicsProp::vfunc_176 subsys=server_and_world
extern "C" DECOMP_NOINLINE void PhysicsProp_VFunc176_140DFF340(u8* self, void* arg)
{
    BaseVFunc176_140B5D260(self, arg);

    using IsAwakeFn = bool (*)(void*);
    bool sleeping = !(*reinterpret_cast<IsAwakeFn**>(arg))[2](arg);
    SetNetField<u8>(self, 0x1424, sleeping);

    void* physObj = *reinterpret_cast<void**>(self + 0x3b8);
    NetworkStateChanged(self);

    Variant values[2], arguments[2];
    if ((self[0x5b4] & 1) && self[0x1424])
    {
        Variant& value = values[0];
        value.integer = 0;
        value.handle = ~0u;
        value.type = 0;
        arguments[0].Assign(value);
        FireOutput_140D0D140(self + 0x1320, arguments[0], self, self, 0.0f);

        SetNetField<u32>(self, 0x5b4, *reinterpret_cast<u32*>(self + 0x5b4) & ~1u);

        if (physObj)
        {
            using CheckPhysFn = bool (*)(void*);
            if ((*reinterpret_cast<CheckPhysFn**>(physObj))[7](physObj))
                self[0x1418] = 1;
        }
    }

    Globals* globals = g_globals_14D4EC368;
    u8 recentlyMoved = (globals->curtime - *reinterpret_cast<float*>(self + 0x1420) < 0.5f) && self[0x1424] != 0;
    if (self[0x1426] != recentlyMoved)
    {
        NetworkStateChanged(self, globals);
        self[0x1426] = recentlyMoved;
    }

    if (self[0x1410] && !self[0x1424])
        self[0x1410] = 0;

    if (!CheckPropState_140CF95F0(self))
    {
        Variant& value = values[1];
        value.integer = 0;
        value.handle = ~0u;
        value.type = 0;
        arguments[1].Assign(value);
        FireOutput_140D0D140(self + 0x13c0, arguments[1], self, self, 0.0f);
    }

    using CheckPhysFn = bool (*)(void*);
    if (!(self[0x1424] && physObj && (*reinterpret_cast<CheckPhysFn**>(physObj))[7](physObj)))
    {
        if (self[0x1418] && (self[0x5b6] & 1))
        {
            if (g_globals_14D4EC368->curtime < *reinterpret_cast<float*>(self + 0x141c))
                goto after_wake;
            void* obj = *reinterpret_cast<void**>(self + 0x3b8);
            *reinterpret_cast<float*>(self + 0x141c) = g_globals_14D4EC368->curtime + 0.5f;
            using SetPhysFn = void (*)(void*, int);
            (*reinterpret_cast<SetPhysFn**>(obj))[12](obj, 0);
        }
    }
after_wake:

    if (g_cvar_1427BC988->value == 0)
        return;

    if (u8(*reinterpret_cast<u32*>(self + 0x5b4) >> 2) & 1)
        return;

    if (self[0x1424])
    {
        SetNetField<u32>(self, 0x3a4, 0x11);
    }
    else
    {
        if (*reinterpret_cast<int*>(self + 0x1278) == 2)
            UpdatePhysicsProp_140B5E8C0(self, 1);
        else
            UpdatePhysicsProp_140B5E8C0(self, 0);
    }
}
