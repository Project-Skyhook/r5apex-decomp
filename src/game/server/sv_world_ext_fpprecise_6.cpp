// @decomp-flags /fp:precise
// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include <cstring>
#include "tier0/platform.h"

// --- Merged from sw3_player_punch_large.cpp ---
namespace src_u0 {
// Server apply player punch.
namespace PlayerPunch
{
struct Vector
{
    float x, y, z;
    Vector operator+(const Vector& v) const { return {x + v.x, y + v.y, z + v.z}; }
    Vector operator*(float f) const { return {x * f, y * f, z * f}; }
};
struct Local
{
    struct Methods { void (*Changed)(Local*, void*); };
    Methods* methods;
};
template<int Offset>
struct NetworkVector
{
    Vector value;
    __forceinline void operator+=(const Vector& v)
    {
        Vector result = value + v;
        if (result.x != value.x || result.y != value.y || result.z != value.z)
        {
            Local* owner = reinterpret_cast<Local*>(reinterpret_cast<char*>(this) - Offset);
            owner->methods->Changed(owner, this);
            value.x = result.x;
            value.y = result.y;
            value.z = result.z;
        }
    }
};
struct Player
{
    char pad[0x6b74];
    NetworkVector<0x2c> angles;
    NetworkVector<0x38> velocity;
    Vector Calculate_140DB97E0(Vector direction, float amount, float scale);
};
}
using namespace PlayerPunch;

// @decomp va=0x140db9b90 symbol=ApplyPlayerPunch status=cleaned name=ApplyPlayerPunch subsys=server_and_world
extern "C" void ApplyPlayerPunch(Player* self, const Vector& direction, float impulse, float angle, float scale)
{
    {
        Vector velocity = self->Calculate_140DB97E0(direction, impulse, scale);
        self->velocity += velocity * 20.0f;
    }
    self->angles += self->Calculate_140DB97E0(direction, angle, scale);
}
} // namespace src_u0

// --- Merged from sw3_reset_linked_large.cpp ---
namespace src_u1 {
// Server reset linked player.
namespace PlayerDetach
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Entity { void* methods; unsigned handle; char gap[0x58 - 0xc]; short index; };
struct Entry { Entity* entity; unsigned serial; char gap[0x30 - 0xc]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};
struct Player
{
    char pad[0x58];
    short index;
    char gap[0x2f8 - 0x5a];
    int type, attachment;
    char gap2[0x1704 - 0x300];
    int mode;
    float time;
    char gap3[2];
    bool blocked;
    char gap4[0x633c - 0x170f];
    Handle owner;
    char gap5[0x6914 - 0x6340];
    int state;
    char gap6[0x6d44 - 0x6918];
    bool enabled, linked;
    void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
    template<class T>
    void Set(T& field, T value)
    {
        if (field != value)
        {
            Changed();
            field = value;
        }
    }
};
extern void Reset_140DC5320(Player*, bool);
extern void Update_140B55190(Player*, bool);
extern void Release_140B468C0(Entity*);
extern void Detach_140F937B0(Entity*);
extern void SetParent_140CE6680(Player*, Entity*, int, int);
extern void Finish_140DDCF50(Player*);
}
using namespace PlayerDetach;

// @decomp va=0x140ddc420 symbol=ResetLinkedPlayer status=cleaned name=ResetLinkedPlayer subsys=server_and_world
extern "C" void ResetLinkedPlayer(Player* self, bool keep)
{
    Reset_140DC5320(self, keep);
    if (!keep)
    {
        if (!self->blocked)
        {
            bool sameTime = self->time == -1;
            if (self->mode || !sameTime)
            {
                self->Set(self->mode, 0);
                self->Set(self->time, -1.0f);
                Update_140B55190(self, false);
            }
        }
        Entity* owner = self->owner.Get();
        if (owner)
        {
            Release_140B468C0(owner);
            Detach_140F937B0(owner);
        }
    }
    self->Set(self->enabled, false);
    self->Set(self->linked, false);
    self->Changed();
    self->state = 0;
}
} // namespace src_u1

// --- Merged from sw3_spawn_movie_display_large.cpp ---
namespace src_u2 {
// Server CMovieDisplay helper: spawn movie display.
namespace MovieSpawn
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
template<int Offset, int Size>
struct Label
{
    char value[Size];
    __forceinline void Set(const char* text)
    {
        if (Offset != 0xbac)
            _ReadWriteBarrier();
        short index = *reinterpret_cast<short*>(reinterpret_cast<char*>(this) - Offset + 0x58);
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
        std::strcpy(value, text);
    }
};
struct Movie
{
    char pad[0x58];
    short index;
    char gap[0xb10 - 0x5a];
    bool active;
    char gap2[4];
    bool startEnabled, hidden, preload, paused;
    float u0, u1, v0, v1;
    char gap3[0xbac - 0xb2c];
    Label<0xbac, 128> movie;
    const char* movieName;
    Label<0xc38, 128> audio;
    const char* audioName;
    Label<0xcc0, 64> group;
    const char* groupName;
    char gap4[8];
    bool ready;
    template<class T>
    __forceinline void Set(T& field, T value)
    {
        if (field != value)
        {
            Changed();
            field = value;
        }
    }
    __forceinline void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
};

struct StringTable
{
    struct Methods { void* pad[8]; int (*Add)(StringTable*, bool, const char*, int, const void*); };
    Methods* methods;
    void Add(const char* name) { methods->Add(this, true, name, -1, nullptr); }
};
struct ConVar { char gap[0x6c]; int value; };
extern StringTable *g_Screens_14D4ECC10, *g_Movies_14D4ECAF8;
extern ConVar* g_Warn_14231B898;
extern bool g_Precache_14D4E6F1B;
extern void Warning_1408DDB70(const char*, ...);
extern void Spawn_140CFA810(Movie*);
extern void CreateScreens_140D6E570(Movie*);
extern void Enable_140D6E040(Movie*, bool);
inline const char* String(const char* text) { if (!text) return ""; return text; }
}
using namespace MovieSpawn;

// @decomp va=0x140d6dba0 symbol=SpawnMovieDisplay status=cleaned name=CMovieDisplay::vfunc_23 subsys=server_and_world
extern "C" void SpawnMovieDisplay(Movie* self)
{
    self->movie.Set(String(self->movieName));
    self->audio.Set(String(self->audioName));
    self->group.Set(String(self->groupName));
    g_Screens_14D4ECC10->Add("movie_display_screen");
    if (self->preload)
    {
        if (!g_Precache_14D4E6F1B && g_Warn_14231B898->value)
            Warning_1408DDB70("Attempted to use \"%s\" which has not been precached", self->movie.value);
        g_Movies_14D4ECAF8->Add(self->movie.value);
    }
    Spawn_140CFA810(self);
    self->Set(self->active, false);
    CreateScreens_140D6E570(self);
    Enable_140D6E040(self, self->startEnabled);
    self->ready = true;
    self->Set(self->paused, false);
    self->Set(self->u0, 0.0f);
    self->Set(self->u1, 1.0f);
    self->Set(self->v0, 0.0f);
    self->Set(self->v1, 1.0f);
}
} // namespace src_u2

// --- Merged from sw4_survival_spawn_large.cpp ---
namespace src_u3 {
// Server CPropSurvival helper: spawn survival prop.

namespace SurvivalProp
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

extern EntityList* list_14D4EC368;


static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(list_14D4EC368->flags + (short)index + 32, 0x200);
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

static FORCEINLINE void Change(unsigned* flags, u32 value)
{
    if (*flags != value)
    {
        auto self = reinterpret_cast<byte*>(flags) - 0x234;
        using Notify = void (*)(byte*, u32*);
        (*reinterpret_cast<Notify**>(self))[223](self, flags);
        *flags = value;
    }
}

extern void Spawn_140CFA810(u8*);
extern void Precache_140CFDCC0(const char*);
extern void SetModel_140B61AB0(u8*, const char*);
extern void SetFlags_140D07730(u8*, int);
extern __declspec(noalias) int Add_1401E97E0(void*, u8* const*);
extern byte props_14238C830[];
extern bool allowEmpty_14D4EBF4D;
extern byte strings_1657893A8[];
extern const char* Intern_14047BDA0(void*, const char*);
extern void SetNextThink_140B5CEC0(u8*, float, const char*);
extern void SetMoveType_140CFA4A0(u8*, int, int);
extern void Remove_140E37010(u8*);
}
using namespace SurvivalProp;

// @decomp va=0x140e01120 symbol=SpawnSurvivalProp_140E01120 status=cleaned name=CPropSurvival::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SpawnSurvivalProp_140E01120(u8* self)
{
    Spawn_140CFA810(self);
    auto& name = *reinterpret_cast<const char**>(self + 0x68);
    auto model = name ? name : "";
    if (!*model && !allowEmpty_14D4EBF4D)
    {
        Remove_140E37010(self + 0x40);
        return;
    }
    Precache_140CFDCC0(model);
    SetModel_140B61AB0(self, model);
    SetFlags_140D07730(self, 0x2c000);
    auto prop = self;
    Add_1401E97E0(props_14238C830, &prop);
    if (!allowEmpty_14D4EBF4D && !name)
    {
        auto fallback = Intern_14047BDA0(strings_1657893A8, "mdl/error.rmdl");
        name = fallback && *fallback ? fallback : nullptr;
    }
    SetNextThink_140B5CEC0(self, -1.0f, nullptr);
    SetMoveType_140CFA4A0(self, 8, 0);
    Set(self, 0x4a4, u8(0));
    auto flags = reinterpret_cast<unsigned*>(self + 0x234);
    Change(flags, *flags & ~0x800u);
    Set(self, 0x4a8, 0);
    auto index = *reinterpret_cast<short*>(self + 0x58);
    _InterlockedOr16(list_14D4EC368->flags + index + 32, 0x800);
}
} // namespace src_u3

// --- Merged from sw4_vgui_screen_large.cpp ---
namespace src_u4 {
// Server CVGuiScreen helper: spawn v gui screen.

namespace ServerScreen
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

extern EntityList* list_14D4EC368;


static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(list_14D4EC368->flags + (short)index + 32, 0x200);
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

static FORCEINLINE void Change(unsigned* flags, u32 value)
{
    if (*flags != value)
    {
        auto self = reinterpret_cast<byte*>(flags) - 0x234;
        using Notify = void (*)(byte*, u32*);
        (*reinterpret_cast<Notify**>(self))[223](self, flags);
        *flags = value;
    }
}

extern void SetSolid_140B72690(void*, int);
extern void SetSolidFlags_140B72A90(void*, int);
extern void SetActualSize_140E3FF50(byte*, float, float);
}
using namespace ServerScreen;

// @decomp va=0x140e3fb30 symbol=SpawnVGuiScreen_140E3FB30 status=cleaned name=CVGuiScreen::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SpawnVGuiScreen_140E3FB30(u8* self)
{
    using Precache = void (*)(u8*);
    (*reinterpret_cast<Precache**>(self))[24](self);
    Set(self, 0xb28, 0);
    SetSolid_140B72690(self + 0x328, 3);
    SetSolidFlags_140B72A90(self + 0x328, *reinterpret_cast<int*>(self + 0x350) | 4);
    SetActualSize_140E3FF50(self, *reinterpret_cast<float*>(self + 0xb1c), *reinterpret_cast<float*>(self + 0xb20));
    Set(self, 0xb30, 1);
    Set(self, 0x4a4, u8(0));
    auto flags = reinterpret_cast<unsigned*>(self + 0x234);
    Change(flags, *flags & ~0x800u);
    Set(self, 0x4a8, 0);
    Change(flags, *flags | 0x8000u);
    if (!self[0xb18])
        Set(self, 0xb30, *reinterpret_cast<unsigned*>(self + 0xb30) & ~8u);
    else
        Set(self, 0xb30, *reinterpret_cast<unsigned*>(self + 0xb30) | 8u);
}
} // namespace src_u4
