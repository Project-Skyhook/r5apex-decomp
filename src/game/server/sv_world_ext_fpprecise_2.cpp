// @decomp-flags /fp:precise
// Consolidated Source Engine decompilation unit.
#include <intrin.h>

// --- Merged from sw3_play_first_person_animation_large.cpp ---
namespace src_u0 {
// Server play first person animation.
namespace FirstPerson
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x10]; float time; char gap[0x64]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Vector { float x, y, z; };

struct Player;
struct Entry { Player* entity; unsigned serial; char gap[36]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Player* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};

struct View
{
    struct Methods { void (*Changed)(View*, float*); };
    Methods* methods;
    int index;
    float blend;
};
struct Player
{
    struct Methods { void* pad[0xf8/8]; void (*Reset)(Player*, int, int); };
    Methods* methods;
    char gap[0x50];
    short index;
    char gap2[0xfc - 0x5a];
    unsigned char active;
    char gap3[0x230 - 0xfd];
    unsigned flags;
    char gap4[0x450 - 0x234];
    Vector origin;
    char gap5[0xb60 - 0x45c];
    char animation[0x1230 - 0xb60];
    float start;
    char gap6[0x16cc - 0x1234];
    Handle owner;
    char gap7[0x1704 - 0x16d0];
    int state;
    char gap8[0x633c - 0x1708];
    Handle target;
    char gap9[0x6870 - 0x6340];
    View view;
    char gap10[0x6914 - 0x6880];
    int mode;
    __forceinline void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
};
extern void Warning_1408DDB70(const char*, ...);
extern void StopFirstPerson_140BF5750(Player*);
extern void Reset_140BF0BA0(Player*);
extern void StopThirdPerson_140DDC3D0(Player*);
extern void StopLinked_140DDC420(Player*, bool);
extern void StopAttached_140DDC5D0(Player*, bool);
extern void StopSpecial_140F9CD60(Player*);

extern void Prepare_140BF1500(Player*);
extern void Update_140B55190(Player*, bool);
extern void Calc_140D00790(Player*);
extern void SetOrigin_140D01340(Player*, const Vector&);
extern void Clear_140C2F740(void*);
extern void GetAngles_140BE0A20(Player*, Vector*);
extern void SetAngles_140D018F0(Player*, const Vector&);
extern void Play_140B46D60(Player*, const char*);
extern void SetStart_140B47900(Player*, float);
extern void Update_140F93800(Player*);
extern void Attach_140BF55E0(Player*, Player*);
}
using namespace FirstPerson;

// @decomp va=0x140ddb4c0 symbol=PlayFirstPersonAnimation status=cleaned name=PlayFirstPersonAnimation subsys=server_and_world
extern "C" void PlayFirstPersonAnimation(Player* self, const char* name)
{
    Prepare_140BF1500(self);
    switch (self->mode)
    {
    case 1:
        StopFirstPerson_140BF5750(self);
        self->Changed();
        self->mode = 0;
        break;
    case 2: StopThirdPerson_140DDC3D0(self); break;
    case 3: StopLinked_140DDC420(self, true); break;
    case 4: StopAttached_140DDC5D0(self, true); break;
    case 5: StopSpecial_140F9CD60(self); break;
    }
    if (self->state != 2)
    {
        self->Changed();
        self->state = 2;
        Update_140B55190(self, true);
    }
    float start = gpGlobals_14D4EC368->time;
    if (Player* owner = self->owner.Get())
        start = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(start), _mm_load_ss(&owner->start)));
    Player* target = self->target.Get();
    unsigned char dirty = self->flags >> 11;
    _ReadWriteBarrier();
    if (dirty & 1)
        Calc_140D00790(self);
    SetOrigin_140D01340(target, self->origin);
    Clear_140C2F740(target->animation);
    Vector angles;
    GetAngles_140BE0A20(self, &angles);
    SetAngles_140D018F0(target, angles);
    target->methods->Reset(target, 0, -1);
    Play_140B46D60(target, name);
    SetStart_140B47900(target, start);
    if (target->active != 1)
    {
        target->Changed();
        target->active = 1;
    }
    Update_140F93800(target);
    Attach_140BF55E0(self, target);
    if (self->view.blend != 0.3f)
    {
        self->view.methods->Changed(&self->view, &self->view.blend);
        self->view.blend = 0.3f;
    }
    self->Changed();
    self->mode = 1;
}
} // namespace src_u0

// --- Merged from sw3_play_linked_animation_large.cpp ---
namespace src_u1 {
// Server play linked animation.
namespace LinkedAnimation
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x10]; float time; char gap[0x64]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Vector { float x, y, z; };

struct Player;
struct Entry { Player* entity; unsigned serial; char gap[36]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Player* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};

struct View
{
    struct Methods { void (*Changed)(View*, float*); };
    Methods* methods;
    int index;
    float blend;
};
struct Player
{
    struct Methods { void* pad[0xf8/8]; void (*Reset)(Player*, Player*, int); };
    Methods* methods;
    char gap[0x50];
    short index;
    char gap2[0xd8 - 0x5a];
    int effects;
    char pad[0xfc - 0xdc];
    unsigned char active;
    char gap3[0x230 - 0xfd];
    unsigned flags;
    char gap4[0x450 - 0x234];
    Vector origin;
    char gap5[0xb60 - 0x45c];
    char animation[0xdbc - 0xb60];
    int options;
    short unused;
    unsigned char enabled;
    char gap11[0x1230 - 0xdc3];
    float start;
    char gap6[0x16cc - 0x1234];
    Handle owner;
    char gap7[0x1704 - 0x16d0];
    int state;
    float time;
    char gap8[0x5e60 - 0x170c];
    Vector angles;
    char gap12[0x6338 - 0x5e6c];
    Handle target;
    char gap9[0x6870 - 0x633c];
    View view;
    char gap10[0x6914 - 0x6880];
    int mode;
    char gap13[0x6d54 - 0x6918];
    bool pending;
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
extern void Warning_1408DDB70(const char*, ...);
extern void StopFirstPerson_140BF5750(Player*);
extern void Reset_140BF0BA0(Player*);
extern void StopThirdPerson_140DDC3D0(Player*);
extern void StopLinked_140DDC420(Player*, bool);
extern void StopAttached_140DDC5D0(Player*, bool);
extern void StopSpecial_140F9CD60(Player*);

extern void Prepare_140BF1500(Player*);
extern void Update_140B55190(Player*, bool);
extern void Calc_140D00790(Player*);
extern void SetOrigin_140D01340(Player*, const Vector&);
extern void Clear_140C2F740(void*);
extern void GetAngles_140BE0A20(Player*, Vector*);
extern void SetAngles_140D018F0(Player*, const Vector&);
extern void Play_140B46D60(Player*, const char*);
extern void SetStart_140B47900(Player*, float);
extern void Update_140F93800(Player*);
extern void Attach_140DDA3A0(Player*, Player*);
extern Vector g_Origin_167215060, g_Angles_167215070;
extern void Transform_140D02400(Player*, const Vector&, const Vector&);
extern void GetAngles_140BF6D60(Player*, Vector*, const Vector&);
extern void Update_140CC91B0(Player*);
extern void Activate_140DD4800(Player*, bool);
extern void Blend_140DD4C00(Player*, float);
}
using namespace LinkedAnimation;

// @decomp va=0x140ddb960 symbol=PlayLinkedAnimation status=cleaned name=PlayLinkedAnimation subsys=server_and_world
extern "C" void PlayLinkedAnimation(Player* self, const char* name, const char* playerName)
{
    switch (self->mode)
    {
    case 1:
        StopFirstPerson_140BF5750(self);
        self->Changed();
        self->mode = 0;
        break;
    case 2: StopThirdPerson_140DDC3D0(self); break;
    case 3: StopLinked_140DDC420(self, true); break;
    case 4: StopAttached_140DDC5D0(self, true); break;
    case 5: StopSpecial_140F9CD60(self); break;
    }
    Reset_140BF0BA0(self);
    bool sameTime = self->time == -1;
    if (self->state != 1 || !sameTime)
    {
        self->Set(self->state, 1);
        self->Set(self->time, -1.0f);
        Update_140B55190(self, false);
    }
    float start = gpGlobals_14D4EC368->time;
    if (Player* owner = self->owner.Get())
        start = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(start), _mm_load_ss(&owner->start)));
    Player* target = self->target.Get();
    Clear_140C2F740(target->animation);
    target->methods->Reset(target, self, -1);
    Transform_140D02400(target, g_Origin_167215060, g_Angles_167215070);
    target->Set(target->effects, target->effects | 8);
    Play_140B46D60(target, name);
    SetStart_140B47900(target, start);
    target->Set(target->options, target->options & ~0x408);
    if (target->active != 1)
    {
        target->Changed();
        target->active = 1;
    }
    Update_140F93800(target);
    Attach_140DDA3A0(self, target);
    Vector angles;
    GetAngles_140BF6D60(self, &angles, self->angles);
    angles.z = angles.x = 0;
    SetAngles_140D018F0(self, angles);
    Play_140B46D60(self, playerName);
    Update_140CC91B0(self);
    self->Set(self->enabled, (unsigned char)1);
    Activate_140DD4800(self, true);
    self->pending = false;
    Blend_140DD4C00(self, 0.5f);
    self->Set(self->options, self->options & ~0x10);
    self->Changed();
    self->mode = 3;
}
} // namespace src_u1
