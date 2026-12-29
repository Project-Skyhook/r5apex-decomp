// Server gib wait till land.
// @decomp-flags /fp:precise
#include <intrin.h>
namespace GibThink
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
struct Entity
{
    void* methods;
    char gap[0x30];
    void (*think)(Entity*);
    char network[0x18];
    short index;
    char gap2[0xdd - 0x5a];
    unsigned char renderMode;
    char gap3[5];
    unsigned char alpha;
    char gap4[0x230 - 0xe4];
    unsigned flags;
    char gap5[0x308 - 0x234];
    unsigned char moveType;
    char gap6[0x328 - 0x309];
    Collision collision;
    char gap7[0x3dc - 0x354];
    Vector velocity;
    char gap8[0x11f8 - 0x3e8];
    float life;
    int unused;
    Handle sprite;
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

struct Random
{
    struct Methods { void* pad[2]; float (*Float)(Random*, float, float); };
    Methods* methods;
};
extern Random g_Random_14241D000;
extern Vector g_Zero_167215060, g_Angles_167215070;
extern bool InWorld_140CF95F0(Entity*);
extern void Remove_140E37010(void*);
extern void Calc_140D00F10(Entity*);
extern void CollisionFlags_140B72A90(Collision*, unsigned);
extern void Angular_140D026B0(Entity*, const Vector&);
extern void Think_140B5CEC0(Entity*, float, const char*);
extern void Fade_140D04200(Entity*);
extern void SpriteFade_140C305F0(void*, float);
extern char g_EntityType_142895798, g_SpriteType_142896B18;
extern void* DynamicCast_14119FA5C(Entity*, int, void*, void*, int);
inline void MakeNonSolid(Collision* collision)
{
    CollisionFlags_140B72A90(collision, collision->flags | 4);
}
}
using namespace GibThink;

// @decomp va=0x140d631c0 symbol=GibWaitTillLand status=cleaned name=GibWaitTillLand subsys=server_and_world
extern "C" void GibWaitTillLand(Entity* self)
{
    if (!InWorld_140CF95F0(self))
    {
        if (self)
            Remove_140E37010(self->network);
        return;
    }
    unsigned char dirty = self->flags >> 12;
    _ReadWriteBarrier();
    if (dirty & 1)
        Calc_140D00F10(self);
    if (g_Zero_167215060.x == self->velocity.x && g_Zero_167215060.y == self->velocity.y && g_Zero_167215060.z == self->velocity.z)
    {
        self->Set(self->alpha, (unsigned char)255);
        self->Set(self->renderMode, (unsigned char)2);
        if (self->moveType != 7)
            MakeNonSolid(&self->collision);
        Angular_140D026B0(self, g_Angles_167215070);
        Think_140B5CEC0(self, gpGlobals_14D4EC368->time + self->life, nullptr);
        self->think = Fade_140D04200;
        if (self->sprite.Get())
        {
            void* sprite = DynamicCast_14119FA5C(self->sprite.Get<unsigned>(), 0, &g_EntityType_142895798, &g_SpriteType_142896B18, 0);
            if (sprite)
            {
                if (self->life == 0)
                    self->life = g_Random_14241D000.methods->Float(&g_Random_14241D000, 1, 3);
                SpriteFade_140C305F0(sprite, self->life);
            }
        }
    }
    else
        Think_140B5CEC0(self, gpGlobals_14D4EC368->time + 0.5f, nullptr);
}
