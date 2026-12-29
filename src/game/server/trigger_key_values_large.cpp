// @decomp-flags /fp:precise
// KeyValue handlers for server movers, triggers, cameras, and water LOD control entities.
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerKeyValues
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

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

extern "C" char g_strings_1657893A8;
extern "C" const char* Intern_14047BDA0(void*, const char*);
extern "C" bool BaseKeyValue_140B5B2E0(u8*, const char*, const char*);
extern "C" double ToDouble_1411B2F0C(const char*);
extern "C" int ToInt_1411ADD80(const char*);

extern "C" bool TriggerKeyValue_140E27040(u8*, const char*, const char*);
static FORCEINLINE const char* Pool(const char* text)
{
    if (text && *text)
    {
        auto* pooled = Intern_14047BDA0(&g_strings_1657893A8, text);
        if (pooled && *pooled)
            return pooled;
    }
    return nullptr;
}
}
using namespace ServerKeyValues;

// @decomp va=0x140c2e5c0 symbol=CScriptMoverTrainNode_KeyValue_140C2E5C0 status=cleaned name=CScriptMoverTrainNode::KeyValue subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CScriptMoverTrainNode_KeyValue_140C2E5C0(u8* entity, const char* key, const char* value)
{
    if (!Compare_140466D30(key, "num_smooth_points"))
    {
        int next = ToInt_1411ADD80(value);
        NetworkStateChanged(entity);
        *reinterpret_cast<int*>(entity + 0xb10) = next;
        return true;
    }
    if (!Compare_140466D30(key, "tangent_type"))
    {
        int next = ToInt_1411ADD80(value);
        NetworkStateChanged(entity);
        *reinterpret_cast<int*>(entity + 0xb18) = next;
        return true;
    }
    if (!Compare_140466D30(key, "perfect_circular_rotation"))
    {
        int next = ToInt_1411ADD80(value);
        NetworkStateChanged(entity);
        entity[0xb1c] = next != 0;
        return true;
    }
    return BaseKeyValue_140B5B2E0(entity, key, value);
}

// @decomp va=0x140e10550 symbol=CFuncMoveLinear_KeyValue_140E10550 status=cleaned name=CFuncMoveLinear::KeyValue subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CFuncMoveLinear_KeyValue_140E10550(u8* entity, const char* key, const char* value)
{
    if (!Compare_140466D30(key, "lip"))
    {
        *reinterpret_cast<float*>(entity + 0xb1c) = float(ToDouble_1411B2F0C(value));
        return true;
    }
    if (!Compare_140466D30(key, "wait"))
    {
        *reinterpret_cast<float*>(entity + 0xb18) = float(ToDouble_1411B2F0C(value));
        return true;
    }
    if (!Compare_140466D30(key, "master"))
    {
        *reinterpret_cast<const char**>(entity + 0xb88) = Pool(value);
        return true;
    }
    if (!Compare_140466D30(key, "distance"))
    {
        *reinterpret_cast<float*>(entity + 0xb14) = float(ToDouble_1411B2F0C(value));
        return true;
    }
    return BaseKeyValue_140B5B2E0(entity, key, value);
}

// @decomp va=0x140e240e0 symbol=ParseTriggerFilters_140E240E0 status=cleaned name=ServerKeyValues::ParseTriggerFilters subsys=server_and_world
extern "C" DECOMP_NOINLINE bool ParseTriggerFilters_140E240E0(u64* mask, bool* flip, const char* key, const char* value)
{
    if (!Compare_140466D30(key, "triggerFilterPlayer"))
    {
        if (!Compare_140466D30(value, "all"))
            *mask |= 0x7ull;
        else if (!Compare_140466D30(value, "none"))
            *mask &= ~0x7ull;
        else if (!Compare_140466D30(value, "pilot"))
            *mask = (*mask & ~0x7ull) | 0x1ull;
        else if (!Compare_140466D30(value, "titan"))
            *mask = (*mask & ~0x7ull) | 0x2ull;
        else
            *mask &= ~0x7ull;
        return false;
    }
    if (!Compare_140466D30(key, "triggerFilterNpc"))
    {
        if (!Compare_140466D30(value, "all"))
            *mask |= 0x38ull;
        else if (!Compare_140466D30(value, "none"))
            *mask &= ~0x38ull;
        else if (!Compare_140466D30(value, "soldier"))
            *mask = (*mask & ~0x38ull) | 0x8ull;
        else if (!Compare_140466D30(value, "titan"))
            *mask = (*mask & ~0x38ull) | 0x10ull;
        else if (!Compare_140466D30(value, "etc"))
            *mask = (*mask & ~0x38ull) | 0x20ull;
        else
            *mask &= ~0x38ull;
        return true;
    }
    if (!Compare_140466D30(key, "triggerFilterNpcFlip"))
    {
        *flip = ToInt_1411ADD80(value) != 0;
        return true;
    }
    if (!Compare_140466D30(key, "triggerFilterNpcOwnedByPlayer"))
    {
        if (!Compare_140466D30(value, "any"))
            *mask |= 0xc0ull;
        else if (!Compare_140466D30(value, "owned"))
            *mask = (*mask & ~0xc0ull) | 0x40ull;
        else if (!Compare_140466D30(value, "notowned"))
            *mask = (*mask & ~0xc0ull) | 0x80ull;
        else
            *mask &= ~0xc0ull;
        return true;
    }
    if (!Compare_140466D30(key, "triggerFilterNonCharacter"))
    {
        constexpr u64 bit = 1ull << 8;
        if (ToInt_1411ADD80(value))
            *mask |= bit;
        else
            *mask &= ~bit;
        return true;
    }
    if (!Compare_140466D30(key, "triggerFilterPlayerDecoys"))
    {
        constexpr u64 bit = 1ull << 9;
        if (ToInt_1411ADD80(value))
            *mask |= bit;
        else
            *mask &= ~bit;
        return true;
    }
    if (!Compare_140466D30(key, "triggerFilterPlayerVehicles"))
    {
        constexpr u64 bit = 1ull << 10;
        if (ToInt_1411ADD80(value))
            *mask |= bit;
        else
            *mask &= ~bit;
        return true;
    }
    if (!Compare_140466D30(key, "triggerFilterTeamMilitia"))
    {
        constexpr u64 bit = 1ull << 11;
        if (ToInt_1411ADD80(value))
            *mask |= bit;
        else
            *mask &= ~bit;
        return true;
    }
    if (!Compare_140466D30(key, "triggerFilterTeamIMC"))
    {
        constexpr u64 bit = 1ull << 12;
        if (ToInt_1411ADD80(value))
            *mask |= bit;
        else
            *mask &= ~bit;
        return true;
    }
    if (!Compare_140466D30(key, "triggerFilterTeamNeutral"))
    {
        constexpr u64 bit = 1ull << 13;
        if (ToInt_1411ADD80(value))
            *mask |= bit;
        else
            *mask &= ~bit;
        return true;
    }
    if (!Compare_140466D30(key, "triggerFilterTeamBeast"))
    {
        constexpr u64 bit = 1ull << 14;
        if (ToInt_1411ADD80(value))
            *mask |= bit;
        else
            *mask &= ~bit;
        return true;
    }
    if (!Compare_140466D30(key, "triggerFilterTeamOther"))
    {
        constexpr u64 bit = 1ull << 15;
        if (ToInt_1411ADD80(value))
            *mask |= bit;
        else
            *mask &= ~bit;
        return true;
    }
    if (!Compare_140466D30(key, "triggerFilterPhaseShift"))
    {
        if (!Compare_140466D30(value, "any"))
            *mask |= 0x30000ull;
        else if (!Compare_140466D30(value, "phaseshift"))
            *mask = (*mask & ~0x30000ull) | 0x10000ull;
        else if (!Compare_140466D30(value, "nonphaseshift"))
            *mask = (*mask & ~0x30000ull) | 0x20000ull;
        else
            *mask &= ~0x30000ull;
        return true;
    }
    if (!Compare_140466D30(key, "triggerFilterLifeState"))
    {
        if (!Compare_140466D30(value, "any"))
            *mask |= 0xc0000ull;
        else if (!Compare_140466D30(value, "alive"))
            *mask = (*mask & ~0xc0000ull) | 0x40000ull;
        else if (!Compare_140466D30(value, "dead"))
            *mask = (*mask & ~0xc0000ull) | 0x80000ull;
        else
            *mask &= ~0xc0000ull;
        return true;
    }
    return false;
}

// @decomp va=0x140e2bcd0 symbol=CTriggerCamera_KeyValue_140E2BCD0 status=cleaned name=CTriggerCamera::KeyValue subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CTriggerCamera_KeyValue_140E2BCD0(u8* entity, const char* key, const char* value)
{
    if (!Compare_140466D30(key, "wait"))
    {
        *reinterpret_cast<float*>(entity + 0xb28) = float(ToDouble_1411B2F0C(value));
        return true;
    }
    if (!Compare_140466D30(key, "moveto"))
    {
        *reinterpret_cast<const char**>(entity + 0xb20) = Pool(value);
        return true;
    }
    if (!Compare_140466D30(key, "acceleration"))
    {
        *reinterpret_cast<float*>(entity + 0xb40) = float(ToDouble_1411B2F0C(value));
        return true;
    }
    if (!Compare_140466D30(key, "deceleration"))
    {
        *reinterpret_cast<float*>(entity + 0xb44) = float(ToDouble_1411B2F0C(value));
        return true;
    }
    return BaseKeyValue_140B5B2E0(entity, key, value);
}

// @decomp va=0x140e31290 symbol=CTriggerSlip_KeyValue_140E31290 status=cleaned name=CTriggerSlip::KeyValue subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CTriggerSlip_KeyValue_140E31290(u8* entity, const char* key, const char* value)
{
    if (TriggerKeyValue_140E27040(entity, key, value))
        return true;
    if (!Compare_140466D30(key, "slipSpeed"))
    {
        Set(entity, 0xcec, float(ToDouble_1411B2F0C(value)));
        return true;
    }
    if (!Compare_140466D30(key, "slipAcceleration"))
    {
        Set(entity, 0xcf0, float(ToDouble_1411B2F0C(value)));
        return true;
    }
    return false;
}

// @decomp va=0x140e54d70 symbol=CWaterLODControl_KeyValue_140E54D70 status=cleaned name=CWaterLODControl::KeyValue subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CWaterLODControl_KeyValue_140E54D70(u8* entity, const char* key, const char* value)
{
    if (!Compare_140466D30(key, "cheapwaterstartdistance"))
    {
        Set(entity, 0xb10, float(ToDouble_1411B2F0C(value)));
        return true;
    }
    if (!Compare_140466D30(key, "cheapwaterenddistance"))
    {
        Set(entity, 0xb14, float(ToDouble_1411B2F0C(value)));
        return true;
    }
    return BaseKeyValue_140B5B2E0(entity, key, value);
}
