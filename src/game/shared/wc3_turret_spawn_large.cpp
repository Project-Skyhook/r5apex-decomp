// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: CTurret::SpawnTurret implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ThinkSlot
{
    void (*callback)(byte*);
    byte data[0x10];
    int tick;
    int lastTick;
};

struct GlobalState
{
    byte pad[0x10];
    float time;
    byte unused[0x30];
    float interval;
    byte gap[0x30];
    short* flags;
};
}

extern "C" GlobalState* g_ThinkGlobals_14D4EC368;
extern "C" int FindThink_140B5CCB0(byte*, const char*);
extern "C" int RegisterThink_140B5CD50(byte*, const char*);
extern "C" void UpdateThink_140B5D0B0(byte*, bool);

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE int GetIndex(byte* self, const char* name)
{
    int index = FindThink_140B5CCB0(self, name);
    if (index == -1)
        index = RegisterThink_140B5CD50(self, name);
    return index;
}

static FORCEINLINE void Schedule(byte* self, const char* name, void (*callback)(byte*))
{
    int index = GetIndex(self, name);
    Field<ThinkSlot*>(self, 0x98)[index].callback = callback;
    float time = g_ThinkGlobals_14D4EC368->time;
    int tick = time == -1.0f ? -1 : int(0.5f + time / g_ThinkGlobals_14D4EC368->interval);
    index = GetIndex(self, name);
    if (Field<ThinkSlot*>(self, 0x98)[index].tick != tick)
        Field<ThinkSlot*>(self, 0x98)[index].tick = tick;
    UpdateThink_140B5D0B0(self, tick != -1);
}

extern "C" bool g_SendAll_14D4EBF4D;
extern "C" int TurretLookup_140FBDE60(const char*);
extern "C" void BaseSpawn_140CDF910(byte*);
extern "C" void Precache_140CFDCC0(const char*);
extern "C" void SetModel_140B61AB0(byte*, const char*);
extern "C" void SetupTurret_140FBCFC0(byte*);
extern "C" void TurretThink_140FBCE30(byte*);

// @decomp va=0x140fbccb0 symbol=SpawnTurret_140FBCCB0 status=cleaned name=CTurret::SpawnTurret subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SpawnTurret_140FBCCB0(byte* self)
{
    const char* name = Field<const char*>(self, 0x5960);
    if (name && *name)
    {
        int value = TurretLookup_140FBDE60(name);
        if (Field<int>(self, 0x5968) != value)
        {
            short index = Field<short>(self, 0x58);
            if (index != -1)
                _InterlockedOr16(g_ThinkGlobals_14D4EC368->flags + index + 32, 0x200);
            Field<int>(self, 0x5968) = value;
        }
    }
    BaseSpawn_140CDF910(self);
    const char*& model = Field<const char*>(self, 0x68);
    if (!g_SendAll_14D4EBF4D && model && *model)
        Precache_140CFDCC0(model);
    const char* modelName = "";
    if (model)
        modelName = model;
    SetModel_140B61AB0(self, modelName);
    SetupTurret_140FBCFC0(self);
    Schedule(self, "TurretThink", TurretThink_140FBCE30);
}
