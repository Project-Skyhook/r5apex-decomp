// Server enter observer mode.
// @decomp-flags /fp:precise
#include <intrin.h>
namespace ObserverEnter
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x10]; float time; char gap[0x64]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Vector { float x, y, z; };

struct Entity;
struct Entry { Entity* entity; unsigned serial; char gap[36]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    template<class T = int>
    __forceinline Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value == ~0u ? T(65535) : T(value & 65535)];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};

struct Collision { char pad[0x28]; unsigned flags; };
struct State
{
    struct Methods { void (*Changed)(State*, int*); };
    Methods* methods;
    int mode;
};
struct Entity
{
    struct Methods
    {
        void* gap[0x230/8];
        bool (*IsNPC)(Entity*);
        void* gap2[(0x6f8 - 0x238)/8];
        void (*FlagsChanged)(Entity*, int*);
        void* gap3[2];
        void (*GroundChanged)(Entity*, Handle*);
    };
    Methods* methods;
    char gap[0x50];
    short index;
    char gap2[0x234 - 0x5a];
    int flags;
    char gap3[0x308 - 0x238];
    unsigned char moveType;
    char gap4[0x328 - 0x309];
    Collision collision;
    char gap5[0x3c4 - 0x354];
    Handle ground;
    char gap6[0x4a8 - 0x3c8];
    int status;
    char gap7[0x16cc - 0x4ac];
    Handle weapons[3];
    char gap8[0x5a90 - 0x16d8];
    State state;
    char gap9[0x65f0 - 0x5aa0];
    int action;
    __forceinline void RemoveFlags(int mask)
    {
        int next = flags & ~mask;
        if (flags != next)
        {
            methods->FlagsChanged(this, &flags);
            flags = next;
        }
    }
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

extern void Holster_141008170(Entity*, bool);
extern void SetMoveType_140CFA4A0(Entity*, int, int);
extern void Unlink_140BCC980(Entity*, Entity*);
extern void Link_140BCC7B0(Entity*, Entity*);
extern void Notify_140E8FCA0(Entity*, Entity*);
extern void SetMode_140DBCB00(Entity*, int);
extern void CollisionFlags_140B72A90(Collision*, unsigned);
inline void MakeNonSolid(Collision* collision)
{
    CollisionFlags_140B72A90(collision, collision->flags | 4);
}
}
using namespace ObserverEnter;

// @decomp va=0x140dbc760 symbol=EnterObserverMode status=cleaned name=EnterObserverMode subsys=server_and_world
extern "C" bool EnterObserverMode(Entity* self, int mode)
{
    for (Handle& weapon : self->weapons)
        if (Entity* entity = weapon.Get())
            Holster_141008170(entity, false);
    SetMoveType_140CFA4A0(self, 2, 0);
    if (self->ground.Get())
    {
        if (self->moveType == 12)
            SetMoveType_140CFA4A0(self, 2, 0);
        Entity* ground = self->ground.Get();
        if (self->ground.Get<unsigned>())
        {
            self->methods->GroundChanged(self, &self->ground);
            self->ground.value = ~0u;
        }
        Unlink_140BCC980(self, ground);
        if (!ground)
            Link_140BCC7B0(nullptr, self);
        if (self->methods->IsNPC(self))
            Notify_140E8FCA0(self, nullptr);
        self->RemoveFlags(1);
    }
    self->RemoveFlags(2);
    self->Set(self->action, 0);
    MakeNonSolid(&self->collision);
    SetMode_140DBCB00(self, mode);
    if (self->state.mode != 4)
    {
        self->state.methods->Changed(&self->state, &self->state.mode);
        self->state.mode = 4;
    }
    self->Set(self->status, 0);
    self->Set(self->status, self->status + 1);
    return true;
}
