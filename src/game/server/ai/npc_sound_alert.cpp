#include "tier0/pointer_bits.h"
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
extern "C" float g_MinLength_163FEA524;
struct Vector
{
    float x, y, z;
    Vector operator-(const Vector& v) const { return {x - v.x, y - v.y, z - v.z}; }
    float Dot(const Vector& v) const { return y*v.y + x*v.x + z*v.z; }
    float InverseLength() const
    {
        float len = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(Dot(*this))));
        float inv = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(len), _mm_load_ss(&g_MinLength_163FEA524)));
        return inv;
    }
};
struct Entity;
struct Entry { Entity* entity; unsigned serial; byte pad[36]; };
struct Sound
{
    unsigned owner, target;
    int volume;
    float expiration;
    int channel;
    unsigned flags;
    Vector position;
    short index;
    byte type, priority;

    __forceinline void Copy(const Sound& s)
    {
        owner = s.owner;
        target = s.target;
        volume = s.volume;
        expiration = s.expiration;
        channel = s.channel;
        flags = s.flags;
        position.x = s.position.x;
        position.y = s.position.y;
        position.z = s.position.z;
        index = s.index;
        type = s.type;
        priority = s.priority;
    }
};
static_assert(sizeof(Sound) == 40, "Sound record size");
static_assert(sizeof(Entry) == 48, "Entity list stride");
struct Senses { byte pad[0x430]; Sound stored; };
struct EnemyInfo { unsigned handle; Vector position; };
struct Node { byte pad[16]; EnemyInfo* info; };
struct Map { void* root; Node* data; };
struct Enemies { byte pad[24]; Map map; };
struct NPC
{
    struct Methods
    {
        void* slots[127];
        Entity* (*GetEnemy)(NPC*);
    }* methods;
    byte pad[0x5a34 - 8];
    unsigned conditions[3];
    byte pad2[0x5a6c - 0x5a40];
    int state;
    byte pad3[0x5b48 - 0x5a70];
    Senses* senses;
    byte pad4[0x5bfc - 0x5b50];
    unsigned flags;
    byte pad5[0x5cd0 - 0x5c00];
    Enemies* enemies;
    byte pad6[0x5d0c - 0x5cd8];
    float lastAlert;
    byte pad7[0x5f10 - 0x5d10];
    int chance;

    bool SeeEnemy() const { return (static_cast<byte>(conditions[0] >> 6) & 1) != 0; }
};
struct Globals { byte pad[16]; float curtime; };
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Entry g_Entities_14241F1A8[];
extern "C" bool ShouldReact_140E89220(NPC*, int);
extern "C" int IRelationType_140CDB7F0(NPC*, Entity*);
extern "C" byte Find_140F35900(Map*, Entity**);
extern "C" Vector* WorldSpaceCenter_140B38600(void*);
extern "C" bool UpdateEnemyMemory_140E94180(NPC*, Entity*, Vector*, int, void*);

__forceinline Entity* Resolve(unsigned h)
{
    if (h == ~0u)
        return nullptr;
    int index = static_cast<unsigned short>(h);
    unsigned serial = h >> 16;
    if (g_Entities_14241F1A8[index].serial != serial)
        return nullptr;
    return g_Entities_14241F1A8[index].entity;
}

__forceinline bool ShouldAlert(NPC* npc, Entity* source)
{
    Enemies* enemies = npc->enemies;
    Entity* key = source;
    if (key == reinterpret_cast<Entity*>(1))
        key = nullptr;
    byte index = Find_140F35900(&enemies->map, &key);
    EnemyInfo* info = index == 255 ? nullptr : enemies->map.data[index].info;
    if (npc->state != 1 && info)
    {
        Vector delta = *WorldSpaceCenter_140B38600(source) - info->position;
        if (!(delta.Dot(delta) > 262144.0f))
            return false;
    }
    if (npc->state >= 3 && npc->SeeEnemy())
        return false;
    Entity* enemy = npc->methods->GetEnemy(npc);
    if (!info && enemy)
    {
        const Vector& center = *WorldSpaceCenter_140B38600(npc);
        Vector a = *WorldSpaceCenter_140B38600(enemy) - center;
        float invA = a.InverseLength();
        Vector b = *WorldSpaceCenter_140B38600(source) - center;
        const float bx = b.x;
        const float by = b.y;
        const float bz = b.z;
        const float y2 = by * by;
        const float x2 = bx * bx;
        const float z2 = bz * bz;
        const float squared = (y2 + x2) + z2;
        const __m128 root = _mm_sqrt_ss(_mm_set_ss(squared));
        const float length = _mm_cvtss_f32(root);
        const float invB = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_set_ss(g_MinLength_163FEA524)));
        a.x *= invA;
        a.y *= invA;
        a.z *= invA;
        b.x = invB * b.x;
        b.y = invB * b.y;
        b.z = invB * b.z;
        if (a.Dot(b) > 0.5f)
            return false;
    }
    return true;
}
}

// @decomp va=0x140e88e00 symbol=OnSound_140E88E00 status=cleaned name=sub_140e88e00 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void OnSound_140E88E00(NPC* npc, Sound* sound)
{
    Entity* source = Resolve(sound->owner);
    if (!source)
        return;
    if (!(static_cast<byte>(npc->conditions[2] >> 5) & 1) && (sound->flags & 9) &&
        ShouldReact_140E89220(npc, npc->chance))
    {
        Globals* globals = gpGlobals_14D4EC368;
        Senses* senses = PointerOps::ThroughCarry(npc)->senses;
        if (globals->curtime > senses->stored.expiration)
        {
            senses->stored.Copy(*sound);
            senses->stored.expiration = globals->curtime;
        }
        if (IRelationType_140CDB7F0(npc, source) == 1 && ShouldAlert(npc, source))
        {
            npc->lastAlert = gpGlobals_14D4EC368->curtime;
            PointerOps::ThroughCarry(npc)->conditions[2] |= 0x20;
        }
    }
    if (sound->flags & 0x200000)
    {
        if (npc->state == 3 && source == npc->methods->GetEnemy(npc))
        {
            if (npc->SeeEnemy())
                return;
        }
        else if ((npc->state != 3 && !(npc->flags & 0x10000)) || IRelationType_140CDB7F0(npc, source) != 1)
            return;
        UpdateEnemyMemory_140E94180(npc, source, PointerOps::ThroughCarry(WorldSpaceCenter_140B38600(source)), 1, nullptr);
    }
}
