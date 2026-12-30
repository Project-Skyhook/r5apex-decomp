// @decomp-flags /fp:precise
#include "game/server/entity_handle_lookup.h"

namespace
{
struct Entity;

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    auto& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    return slot.serial == (handle >> 16) ? reinterpret_cast<Entity*>(slot.entity) : nullptr;
}

struct Entity
{
    struct Methods
    {
        void* pad[0x2e8 / 8];
        bool (*IsPlayer)(Entity*);
    }* methods;
    byte gap[0x6d24 - 8];
    bool alternate;
};
struct Globals
{
    byte pad[0x28];
    float time;
    byte gap[0x78 - 0x2c];
    short* flags;
};

extern "C" Globals* g_WeaponGlobals_14D4EC368;
extern "C" void SetState_141007750(byte*, int);
extern "C" int SelectActivity_14101ABA0(byte*, int);
extern "C" bool TrySequence_140FF8F00(byte*, int);
extern "C" void Emit_1410101C0(byte*, const char*);

template<typename T>
static FORCEINLINE T& Field(byte* self, int offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE void Transition(byte* self, int state, int action)
{
    if (Field<int>(self, 0x1234) == state)
        return;
    SetState_141007750(self, state);
    int sequence = SelectActivity_14101ABA0(self, action);
    if (sequence == action || !TrySequence_140FF8F00(self, sequence))
        TrySequence_140FF8F00(self, action);
}
}

// @decomp va=0x141009460 size=379 symbol=UpdateTimedWeaponAction status=cleaned subsys=weapons_and_combat
extern "C" void UpdateTimedWeaponAction(byte* self)
{
    // Timed actions run only on weapons held by a player.
    Entity* player = Resolve(Field<u32>(self, 0x11f0));
    if (!player || !player->methods->IsPlayer(player))
        player = nullptr;
    if (player->alternate)
        Transition(self, 18, 0x223);
    else
        Transition(self, 17, 0x222);

    float duration = Field<float>(self, 0x1dc4);
    if (duration >= 0.0f)
    {
        float left = duration + Field<float>(self, 0x297c) - g_WeaponGlobals_14D4EC368->time;
        if (left <= 0.0f)
        {
            if (self[0x1240] != 1)
            {
                s16 index = Field<s16>(self, 0x58);
                if (index != -1)
                    _InterlockedOr16(g_WeaponGlobals_14D4EC368->flags + index + 32, 0x200);
                self[0x1240] = 1;
            }
        }
        else if (!self[0x2965] && left - 1.0f <= 0.0f)
        {
            const char* sound = Field<const char*>(self, 0x2688);
            self[0x2965] = 1;
            if (*sound)
                Emit_1410101C0(self, sound);
        }
    }
}
