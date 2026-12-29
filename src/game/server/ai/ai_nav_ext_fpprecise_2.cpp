// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <float.h>
#include <math.h>

// --- Merged from an1_actor_head_large.cpp ---
namespace src_u0 {
// Server AI eye direction 3D.

namespace
{
struct Vector { float x, y, z; };
struct Actor
{
    byte pad[0x230];
    unsigned flags;
    byte pad2[0x460 - 0x234];
    float yaw;
    byte pad3[0x5b78 - 0x464];
    Vector overrideDir;
    bool useOverride;
    byte pad4[0x5bfc - 0x5b85];
    byte movement;
    byte pad5[0x6668 - 0x5bfd];
    Vector eyeDirection;
    byte pad6[0x6680 - 0x6674];
    byte lock[40];
    byte pad7[0x6754 - 0x66a8];
    bool useViewTarget;
};
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" void CalculateAbsPosition_140D00790(Actor*);
extern "C" void UpdateLatchedValues_140E830F0(Actor*);
extern "C" void SinCos_1403184D0(float, float*, float*);
extern "C" Vector g_Zero_167215060;
extern "C" float g_MinLength_163FEA524;
}

// @decomp va=0x140e83e90 symbol=EyeDirection3D_140E83E90 status=cleaned name=EyeDirection3D subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* EyeDirection3D_140E83E90(Actor* actor, Vector* out)
{
    UpdateLatchedValues_140E830F0(actor);
    if (actor->useOverride)
    {
        *out = actor->overrideDir;
        return out;
    }
    EnterCriticalSection(actor->lock);
    if (g_Zero_167215060.x == actor->eyeDirection.x && g_Zero_167215060.y == actor->eyeDirection.y && g_Zero_167215060.z == actor->eyeDirection.z)
    {
        LeaveCriticalSection(actor->lock);
        if (static_cast<byte>(actor->flags >> 11) & 1)
            CalculateAbsPosition_140D00790(actor);
        float angle = actor->yaw * 0.01745329238474369f;
        out->z = 0;
        SinCos_1403184D0(angle, &out->y, &out->x);
        return out;
    }
    if (actor->useViewTarget)
    {
        LeaveCriticalSection(actor->lock);
        *out = actor->eyeDirection;
        return out;
    }
    LeaveCriticalSection(actor->lock);
    Vector dir = actor->eyeDirection;
    if (!(actor->movement & 0x40))
    {
        dir.z = 0;
        float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(dir.y*dir.y + dir.x*dir.x + dir.z*dir.z)));
        float inv = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_load_ss(&g_MinLength_163FEA524)));
        dir.x *= inv;
        dir.y *= inv;
        dir.z *= inv;
    }
    *out = dir;
    return out;
}
} // namespace src_u0

// --- Merged from an1_aim_point_large.cpp ---
namespace src_u1 {
// Server AI get enemy aim point.

namespace
{
struct Vector { float x, y, z; };
struct Matrix { float m[3][4]; };
struct Settings
{
    byte pad[0x19e8];
    int targetAttachment;
    byte pad2[0x1e10 - 0x19ec];
};
struct Entity
{
    struct Methods
    {
        void* slots[49];
        Entity* (*Animating)(Entity*);
        void* pad[70 - 50];
        bool (*IsNPC)(Entity*);
        void* pad2[292 - 71];
        bool (*GetAttachment)(Entity*, int, Matrix*);
        void* pad3[427 - 293];
        const Vector* (*GetEnemyPosition)(Entity*);
    }* methods;
    byte pad[0x230 - 8];
    unsigned flags;
    byte pad2[0x344 - 0x234];
    Vector maxs;
    byte pad3[0x450 - 0x350];
    Vector origin;
    byte pad4[0x56c - 0x45c];
    Vector viewOffset;
    byte pad5[0xf30 - 0x578];
    int eyeAttachment;
};
struct NPC : Entity
{
    byte pad[0x5a34 - sizeof(Entity)];
    unsigned conditions;
    byte pad2[0x5b40 - 0x5a38];
    int settings;
    byte pad3[0x5bfc - 0x5b44];
    unsigned capabilities;
};
extern "C" Settings* g_Settings_165E4B850;
extern "C" void CalcAbsolutePosition_140D00790(Entity*);
extern "C" const Vector* GetEnemyLKP_140EA46A0(NPC*);
extern "C" void LookupEyes_140B4D110(Entity*);
extern "C" const Vector* GetPosition_140B38600(Entity*);
}

// @decomp va=0x140ea1fd0 symbol=GetEnemyAimPoint_140EA1FD0 status=cleaned name=GetEnemyAimPoint subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void GetEnemyAimPoint_140EA1FD0(NPC* npc, Entity* enemy, unsigned flags, Vector* out)
{
    if (enemy->methods->IsNPC(enemy))
    {
        NPC* other = enemy->methods->IsNPC(enemy) ? static_cast<NPC*>(enemy) : nullptr;
        if (other->capabilities & 0x1000000)
        {
            int attachment = g_Settings_165E4B850[other->settings].targetAttachment;
            Matrix matrix;
            if (attachment && other->methods->GetAttachment(other, attachment, &matrix))
            {
                out->x = matrix.m[0][3];
                out->y = matrix.m[1][3];
                out->z = matrix.m[2][3];
                return;
            }
        }
    }
    Vector point;
    if (static_cast<byte>(npc->conditions >> 6) & 1)
    {
        if (static_cast<byte>(enemy->flags >> 11) & 1)
            CalcAbsolutePosition_140D00790(enemy);
        point.x = enemy->origin.x;
        point.y = enemy->origin.y;
        point.z = enemy->origin.z;
    }
    else if (static_cast<byte>(npc->conditions >> 14) & 1)
    {
        const Vector* pos = npc->methods->GetEnemyPosition(npc);
        point.x = pos->x;
        point.y = pos->y;
        point.z = pos->z;
    }
    else
    {
        const Vector* pos = GetEnemyLKP_140EA46A0(npc);
        point.x = pos->x;
        point.y = pos->y;
        point.z = pos->z;
    }
    if (!(flags & 4))
    {
        if (flags & 16)
        {
            Vector bounds = enemy->maxs;
            point.z += bounds.z;
        }
        else
        {
            Vector offset = enemy->viewOffset;
            if ((flags & 1) && (static_cast<byte>(npc->conditions >> 6) & 1))
            {
                Entity* anim = enemy->methods->Animating(enemy);
                if (anim)
                {
                    LookupEyes_140B4D110(anim);
                    Matrix matrix;
                    if (anim->eyeAttachment > 0 && anim->methods->GetAttachment(anim, anim->eyeAttachment, &matrix))
                    {
                        const Vector& origin = *GetPosition_140B38600(enemy);
                        offset.x = matrix.m[0][3] - origin.x;
                        offset.y = matrix.m[1][3] - origin.y;
                        offset.z = matrix.m[2][3] - origin.z;
                    }
                }
            }
            point.x += offset.x;
            point.y += offset.y;
            point.z += offset.z;
        }
    }
    out->x = point.x;
    out->y = point.y;
    out->z = point.z;
}
} // namespace src_u1

// --- Merged from an1_aim_vectors_large.cpp ---
namespace src_u2 {
// Server AI get aim up and get aim right.

namespace
{
struct Vector { float x, y, z; };
struct NPC
{
    struct Methods
    {
        void* reserved[310];
        Vector* (*GetAngles)(NPC*, Vector*);
    }* methods;
    byte pad[0x5c98 - 8];
    volatile float yaw, pitch;
};

extern "C" float Floor_141201848(float);
extern "C" void AngleVectors_14042C3A0(const Vector&, Vector*, Vector*, Vector*);
}

// @decomp va=0x140e89cf0 symbol=GetAimUp_140E89CF0 status=cleaned name=GetAimUp subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* GetAimUp_140E89CF0(NPC* self, Vector* result)
{
    struct { Vector angles, base; } aim;
    const Vector* facing = self->methods->GetAngles(self, &aim.base);
    float yaw = self->yaw;
    aim.angles.x = self->pitch;
    float turns = (yaw + facing->y) / 360.0f;
    aim.angles.y = (turns - Floor_141201848(turns)) * 360.0f;
    aim.angles.z = 0;
    AngleVectors_14042C3A0(aim.angles, nullptr, nullptr, result);
    return result;
}

// @decomp va=0x140e89d80 symbol=GetAimRight_140E89D80 status=cleaned name=GetAimRight subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* GetAimRight_140E89D80(NPC* self, Vector* result)
{
    struct { Vector angles, base; } aim;
    const Vector* facing = self->methods->GetAngles(self, &aim.base);
    float yaw = self->yaw;
    aim.angles.x = self->pitch;
    float turns = (yaw + facing->y) / 360.0f;
    aim.angles.y = (turns - Floor_141201848(turns)) * 360.0f;
    aim.angles.z = 0;
    AngleVectors_14042C3A0(aim.angles, nullptr, result, nullptr);
    return result;
}
} // namespace src_u2

// --- Merged from an1_animation_event_large.cpp ---
namespace src_u3 {
// Server AI handle anim event and stop gesture.

namespace
{
struct Weapon;
struct NPC;
struct AnimEvent
{
    union
    {
        int id;
        struct { unsigned short index, event; };
    };
    byte pad[0x18 - 4];
    unsigned type;
    NPC* source;
};
struct Entry
{
    Weapon* entity;
    unsigned serial;
    byte pad[36];
};
struct Inventory
{
    byte pad[0x44];
    unsigned activeWeapon;
};
struct NPC
{
    struct Methods
    {
        void* pad[127];
        void* (*GetEnemy)(NPC*);
        void* pad2[331 - 128];
        Inventory* (*GetInventory)(NPC*);
    }* methods;
    byte pad[0x11f0 - 8];
    int layerCount;
    byte pad2[0x13b5 - 0x11f4];
    bool activeLayer[16];

    __forceinline bool IsValidLayer(int layer) const
    {
        return layer >= 0 && layer < layerCount && activeLayer[layer];
    }
};
extern "C" bool HandleNPCEvent_140E9CF40(NPC*, AnimEvent*);
extern "C" void BaseAnimEvent_140CDF0E0(NPC*, AnimEvent*, int);
extern "C" void WeaponEvent_14101F6A0(Weapon*, AnimEvent*, NPC*);
extern "C" int FindLayer_140CCEBD0(NPC*, int);
extern "C" void SetLayerCycle_140B43DC0(NPC*, int, float);
extern "C" void SetLayerWeight_140B43E30(NPC*, int, float);
extern "C" void RemoveLayer_140CCED40(NPC*, int, float, float);
extern "C" Entry g_Entities_14241F1A8[];
__forceinline Weapon* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    unsigned index = static_cast<unsigned short>(handle);
    Entry& entry = g_Entities_14241F1A8[index];
    unsigned serial = handle >> 16;
    if (entry.serial != serial)
        return nullptr;
    return entry.entity;
}
}

// @decomp va=0x140e9ccc0 symbol=HandleAnimEvent_140E9CCC0 status=cleaned name=HandleAnimEvent subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void HandleAnimEvent_140E9CCC0(NPC* npc, AnimEvent* event, int layer)
{
    int id = event->type & 0x400 ? event->event : event->id;
    if ((event->type & 0x401) == 0x401 && HandleNPCEvent_140E9CF40(npc, event))
        return;

    if (event->source == npc && (event->type & 0x408) != 0x408 && (id < 3000 || id >= 4000))
        BaseAnimEvent_140CDF0E0(npc, event, layer);
    else
    {
        Weapon* weapon = Resolve(npc->methods->GetInventory(npc)->activeWeapon);
        if (weapon)
            WeaponEvent_14101F6A0(weapon, event, npc);
    }
}

// @decomp va=0x140e9cb20 symbol=StopGesture_140E9CB20 status=cleaned name=StopGesture subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void StopGesture_140E9CB20(NPC* npc, void*, int activity, float blend)
{
    int layer = FindLayer_140CCEBD0(npc, activity);
    if (layer >= 0)
    {
        if (npc->IsValidLayer(layer))
            SetLayerCycle_140B43DC0(npc, layer, 0.0f);
        if (npc->IsValidLayer(layer))
            SetLayerWeight_140B43E30(npc, layer, 0.0f);
        RemoveLayer_140CCED40(npc, layer, blend, 0.0f);
    }
}
} // namespace src_u3

// --- Merged from an1_assault_point_large.cpp ---
namespace src_u4 {
// Server AI init assault behavior and get assault point.

namespace
{
struct Vector { float x, y, z; };
struct NPC
{
    byte pad[0x15f4];
    int hull;
};
struct Hull
{
    Vector extents;
    byte pad[64 - 12];
};
struct Assault;
extern "C" Hull g_Hulls_1427C2878[];
extern "C" Vector g_Zero_167215060;
extern "C" bool GetAssault_140D10580(NPC*, Assault**);
extern "C" const char* DebugName_140B61E30(NPC*);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void InitAssaultBehavior_140EBD560(NPC*, const Vector&, const Vector&);
extern "C" Vector* GetPoint_140EE0210(Assault*);
}

// @decomp va=0x140ebd4f0 symbol=InitAssaultBehavior_140EBD4F0 status=cleaned name=InitAssaultBehavior subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void InitAssaultBehavior_140EBD4F0(NPC* npc, const Vector& point)
{
    Vector extents = g_Hulls_1427C2878[npc->hull].extents;
    extents.z *= 0.5f;
    extents.x += 64;
    extents.y += 64;
    InitAssaultBehavior_140EBD560(npc, point, extents);
}

// @decomp va=0x140ebd960 symbol=GetAssaultPoint_140EBD960 status=cleaned name=GetAssaultPoint subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* GetAssaultPoint_140EBD960(NPC* npc, Vector* result)
{
    __declspec(align(16)) Assault* assault;
    Vector point;
    if (!GetAssault_140D10580(npc, &assault))
    {
        Error_1408DDB70("AI %s does not support assault behavior\n", DebugName_140B61E30(npc));
        point = g_Zero_167215060;
    }
    else
        point = *GetPoint_140EE0210(assault);
    *result = point;
    return result;
}
} // namespace src_u4

// --- Merged from an1_barrel_position_large.cpp ---
namespace src_u5 {
// Server AI get barrel position.

namespace
{
struct Vector { float x, y, z; };
struct Matrix { float m[3][4]; };
struct NPC
{
    byte pad[0x230];
    unsigned flags;
    byte pad2[0x450 - 0x234];
    Vector origin, angles;
    byte pad3[0x63fd - 0x468];
    bool crouching;
};
extern "C" void CalculateAbsPosition_140D00790(NPC*);
extern "C" void GetBarrelOffset_140EBC790(NPC*, bool, Vector*);
extern "C" void AngleMatrix_14042CFC0(Vector*, Matrix*);

__forceinline void Update(NPC* npc)
{
    if (static_cast<byte>(npc->flags >> 11) & 1)
        CalculateAbsPosition_140D00790(npc);
}

__forceinline float TransformRow(const Vector& v, const float* row)
{
    return v.x*row[0] + v.y*row[1] + v.z*row[2] + row[3];
}
}

// @decomp va=0x140ebc630 symbol=GetBarrelPosition_140EBC630 status=cleaned name=GetBarrelPosition subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* GetBarrelPosition_140EBC630(NPC* npc, Vector* __restrict result)
{
    Vector offset;
    GetBarrelOffset_140EBC790(npc, npc->crouching, &offset);
    Update(npc);
    Matrix matrix;
    AngleMatrix_14042CFC0(&npc->angles, &matrix);
    float x = TransformRow(offset, matrix.m[0]);
    float y = TransformRow(offset, matrix.m[1]);
    float z = TransformRow(offset, matrix.m[2]);
    Update(npc);
    result->x = x + npc->origin.x;
    result->y = y + npc->origin.y;
    result->z = z + npc->origin.z;
    return result;
}
} // namespace src_u5

// --- Merged from an1_bullet_block_large.cpp ---
namespace src_u6 {
// Server AI reset ground check, compare score, and can block bullets.

namespace
{
struct Globals
{
    byte pad[16];
    float curtime;
};
struct Settings
{
    byte pad[0x19a0];
    float dodgeDelay;
    int maxDodges;
    byte pad2[4];
    int blockBullets;
    byte pad3[0x1e10 - 0x19b0];
};
struct NPC
{
    struct Methods
    {
        void* slots[218];
        bool (*IsBusy)(NPC*, bool);
    }* methods;
    byte pad[0x1688 - 8];
    byte inventory[0x5a38 - 0x1688];
    unsigned flags;
    byte pad2[0x5b40 - 0x5a3c];
    int settings;
    byte pad3[0x5c68 - 0x5b44];
    float checkOnGroundTimer;
    byte pad4[0x63f6 - 0x5c6c];
    bool allowBlockBullets;
    byte pad5[0x6580 - 0x63f7];
    bool tethered;
    byte pad6[0x65d8 - 0x6581];
    float lastDodgeTime;
    int dodgeCount;
};
struct Candidate
{
    byte pad[20];
    float score;
};
extern "C" Settings* g_Settings_165E4B850;
extern "C" void CheckOnGround_140E902D0(NPC*);
}

// @decomp va=0x140e902b0 symbol=ResetGroundCheck_140E902B0 status=cleaned name=ResetGroundCheck subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ResetGroundCheck_140E902B0(NPC* npc)
{
    npc->checkOnGroundTimer = -1.0f;
    _ReadWriteBarrier();
    npc->flags &= ~0x4000000u;
    CheckOnGround_140E902D0(npc);
}

// @decomp va=0x140e91530 symbol=CompareScore_140E91530 status=cleaned name=CompareScore subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int CompareScore_140E91530(const Candidate* a, const Candidate* b)
{
    return b->score > a->score;
}

// @decomp va=0x140e91600 symbol=CanBlockBullets_140E91600 status=cleaned name=CanBlockBullets subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CanBlockBullets_140E91600(NPC* npc)
{
    return npc->allowBlockBullets && g_Settings_165E4B850[npc->settings].blockBullets > 0
        && !npc->methods->IsBusy(npc, false);
}
} // namespace src_u6

// --- Merged from an1_bullets_large.cpp ---
namespace src_u7 {
// Server AI NPC fire bullets.

namespace
{
struct Weapon
{
    byte pad[0x1f34];
    float spread;
    byte pad2[0x1f64 - 0x1f38];
    float npcSpread;
};
struct FireBulletsInfo
{
    int shots;
    byte pad[0x1c - 4];
    float spread;
    byte pad2[0x38 - 0x20];
    Weapon* weapon;
    byte pad3[0x78 - 0x40];
};
struct Entity
{
    struct Methods
    {
        void* slots[61];
        int (*Classify)(Entity*);
        void* pad[127 - 62];
        Entity* (*GetEnemy)(Entity*);
    }* methods;
};
struct Bullseye : Entity
{
    byte pad[0x66ac - 8];
    bool perfectAccuracy;
};
extern "C" byte g_BaseEntity_142895798[];
extern "C" byte g_Bullseye_14289DAB8[];
extern "C" Bullseye* DynamicCast_14119FA5C(Entity*, int, void*, void*, int);
extern "C" void FireBullets_140B56520(Entity*, const FireBulletsInfo*);
}

// @decomp va=0x140e88070 symbol=NPCFireBullets_140E88070 status=cleaned name=NPCFireBullets subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void NPCFireBullets_140E88070(Entity* npc, const FireBulletsInfo* info)
{
    FireBulletsInfo burst;
    if (npc->methods->GetEnemy(npc))
    {
        Entity* enemy = npc->methods->GetEnemy(npc);
        if (enemy->methods->Classify(enemy) == 2)
        {
            Bullseye* target = DynamicCast_14119FA5C(npc->methods->GetEnemy(npc), 0,
                g_BaseEntity_142895798, g_Bullseye_14289DAB8, 0);
            if (target && target->perfectAccuracy)
            {
                FireBulletsInfo precise = *info;
                precise.spread = 0.0f;
                FireBullets_140B56520(npc, &precise);
                return;
            }
        }
    }
    burst = *info;
    if (info->shots > 1)
    {
        Weapon* weapon = info->weapon;
        float spread;
        if (weapon)
        {
            spread = weapon->npcSpread;
            if (!(spread >= 0.0f))
                spread = weapon->spread;
        }
        else
            spread = 1.0f;
        burst.spread = spread;
    }
    FireBullets_140B56520(npc, &burst);
}
} // namespace src_u7

// --- Merged from an1_capacity_large.cpp ---
namespace src_u8 {
// Server AI should reload.

namespace
{
struct Vector { float x, y, z; };
struct Weapon
{
    byte pad[0x1224];
    unsigned clip;
    byte pad2[0x1ac8 - 0x1228];
    int capacity;
};
struct Entry
{
    Weapon* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entities_14241F1A8[];
struct Handle
{
    unsigned value;

    Weapon* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entities_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        return entry.serial == (value >> 16) ? entry.entity : nullptr;
    }
};
struct Inventory
{
    byte pad[0x44];
    Handle active;
};
struct NPC
{
    struct Methods
    {
        void* slots[331];
        Inventory* (*GetInventory)(NPC*);
    }* methods;
};
extern "C" bool UsesClip_14101DFA0(Weapon*);
}

// @decomp va=0x140e89460 symbol=ShouldReload_140E89460 status=cleaned name=ShouldReload subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool ShouldReload_140E89460(NPC* npc, float fraction)
{
    Weapon* weapon = npc->methods->GetInventory(npc)->active.Get();
    if (!weapon || weapon->capacity <= 0)
        return false;
    if (!UsesClip_14101DFA0(weapon))
        return true;
    unsigned clip = weapon->clip;
    if (!clip)
        return true;
    unsigned capacity = weapon->capacity <= 0 ? 0 : weapon->capacity;
    unsigned needed = clip > capacity ? 0 : capacity - clip;
    if (needed && float(clip) < float(capacity) * fraction)
        return true;
    return false;
}
} // namespace src_u8

// --- Merged from an1_children_large.cpp ---
namespace src_u9 {
// Server AI has player child.

namespace
{
struct Entity;
struct Entry
{
    Entity* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entities_14241F1A8[];
struct Handle
{
    unsigned value;

    Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entities_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        Entity* entity = entry.serial == (value >> 16) ? entry.entity : nullptr;
        _ReadWriteBarrier();
        return entity;
    }
};
struct Entity
{
    struct Methods
    {
        void* slots[93];
        bool (*IsPlayer)(Entity*);
    }* methods;
    byte pad[0x314 - 8];
    Handle child, sibling;
};
}

// @decomp va=0x140e9ed90 symbol=HasPlayerChild_140E9ED90 status=cleaned name=HasPlayerChild subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool HasPlayerChild_140E9ED90(Entity* entity)
{
    for (Entity* child = entity->child.Get(); child; child = child->sibling.Get())
    {
        if (child->methods->IsPlayer(child) || HasPlayerChild_140E9ED90(child))
            return true;
    }
    return false;
}
} // namespace src_u9

// --- Merged from an1_cover_large.cpp ---
namespace src_u10 {
// Server AI can shoot cover and check ground speed.

namespace
{
struct Vector { float x, y, z; };
struct Weapon
{
    byte pad[0x221d];
    bool allowCover;
};
struct Entry
{
    void* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entities_14241F1A8[];
struct Handle
{
    unsigned value;

    void* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entities_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        return entry.serial == (value >> 16) ? entry.entity : nullptr;
    }
};
struct Inventory
{
    byte pad[0x44];
    Handle active;
};
struct Navigator
{
    byte pad[24];
    int type;
};
struct Globals
{
    byte pad[16];
    float curtime;
};
struct Settings
{
    byte pad[0x190c];
    float coverTime;
    byte pad2[0x1e10 - 0x1910];
};
struct NPC
{
    struct Methods
    {
        void* slots[331];
        Inventory* (*GetInventory)(NPC*);
        void* pad[426 - 332];
        const Vector* (*LastKnown)(NPC*);
        const Vector* (*LastSeen)(NPC*);
    }* methods;
    byte pad[0x3c4 - 8];
    Handle ground;
    byte pad2[0x470 - 0x3c8];
    float speed;
    byte pad3[0x5b40 - 0x474];
    int settings;
    byte pad4[0x5bfc - 0x5b44];
    unsigned flags;
    byte pad5[0x5c28 - 0x5c00];
    Navigator* navigator;
    byte pad6[0x5f30 - 0x5c30];
    void* shootingCover;
};
extern "C" Settings* g_Settings_165E4B850;
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" float LastTime_140EA47B0(NPC*);
}

// @decomp va=0x140e8f650 symbol=CanShootCover_140E8F650 status=cleaned name=CanShootCover subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CanShootCover_140E8F650(NPC* npc, bool force)
{
    float duration = g_Settings_165E4B850[npc->settings].coverTime;
    if (0.0f >= duration)
        return false;
    Weapon* weapon = static_cast<Weapon*>(npc->methods->GetInventory(npc)->active.Get());
    if (weapon && !weapon->allowCover)
        return false;
    if ((npc->flags & 0x2000000) && (force || npc->shootingCover))
        duration *= 2.0f;
    if (!(gpGlobals_14D4EC368->curtime - LastTime_140EA47B0(npc) < duration))
        return false;
    {
        const Vector* seen = npc->methods->LastSeen(npc);
        const Vector* known = npc->methods->LastKnown(npc);
        float x = seen->x - known->x, y = seen->y - known->y, z = seen->z - known->z;
        return y * y + x * x + z * z < 160000.0f;
    }
}

// @decomp va=0x140e8fc40 symbol=CheckGroundSpeed_140E8FC40 status=cleaned name=CheckGroundSpeed subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CheckGroundSpeed_140E8FC40(NPC* npc)
{
    if (npc->navigator->type != 0)
        return false;
    if (npc->ground.Get())
        return false;
    return !(npc->speed < 250.0f);
}
} // namespace src_u10

// --- Merged from an1_distance_large.cpp ---
namespace src_u11 {
// Server AI hull distance.

namespace
{
struct Entity
{
    struct Methods
    {
        void* slots[72];
        Entity* (*AsNPC)(Entity*);
        void* pad[288];
        float (*HullWidth)(Entity*);
    }* methods;
    byte reserved[0x338 - 8];
    float mins[3], maxs[3];
};
}

// @decomp va=0x140e8f790 symbol=HullDistance_140E8F790 status=cleaned name=HullDistance subsys=ai_and_nav
extern "C" DECOMP_NOINLINE float HullDistance_140E8F790(Entity* self, Entity* target, float distance)
{
    distance -= self->methods->HullWidth(self) * 0.5f;
    Entity* npc = target ? target->methods->AsNPC(target) : nullptr;
    if (npc)
        distance -= npc->methods->HullWidth(npc) * 0.5f;
    else
    {
        float dx = target->maxs[0] - target->mins[0];
        float dy = target->maxs[1] - target->mins[1];
        float dz = 0;
        distance -= _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(dy*dy + dx*dx + dz*dz))) * 0.5f * 0.5f;
    }
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(distance), _mm_set_ss(0.0f)));
}
} // namespace src_u11

// --- Merged from an1_enemy_queries_large.cpp ---
namespace src_u12 {
// Server AI get burst scale, get spread scale, get enemy memory, and related helpers.

namespace
{
struct Memory
{
    byte pad[0x5c];
    float time, burstScale;
};
struct Node
{
    void* links;
    void* key;
    Memory* value;
};
struct Enemies
{
    byte pad[0x10];
    int serial;
    void* compare;
    Node* nodes;
};
struct Settings
{
    byte pad[0x7b0];
    float burstScale;
    byte pad2[0x1e10 - 0x7b4];
};
struct Globals
{
    byte pad[16];
    float curtime;
};
struct CombatCharacter
{
    byte pad[0x1678];
    float accuracy;
};
struct Entity
{
    struct Methods
    {
        void* slots[72];
        CombatCharacter* (*AsCombatCharacter)(Entity*);
        void* pad[93 - 73];
        bool (*IsPlayer)(Entity*);
        void* pad2[127 - 94];
        Entity* (*GetEnemy)(Entity*);
    }* methods;
};
struct Path
{
    byte pad[16];
    void* goal;
    byte pad2[0x9c - 24];
    int activity;
};
struct Navigator
{
    byte pad[64];
    Path* path;
};
struct NPC : Entity
{
    byte pad[0x5aac - 8];
    int translated;
    byte pad2[0x5b40 - 0x5ab0];
    int settings;
    byte pad3[0x5c28 - 0x5b44];
    Navigator* navigator;
    byte pad4[0x5cd0 - 0x5c30];
    Enemies* enemies;
    byte pad5[0x63fd - 0x5cd8];
    bool crouching;
    byte pad6[0x6464 - 0x63fe];
    float accuracy, enemyAccuracy;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Settings* g_Settings_165E4B850;
extern "C" byte Find_140F35900(void*, Entity**);
extern "C" int GetSerial_140BE20A0(Entity*);
extern "C" int Translate_140E96610(NPC*, int, bool);
extern "C" void SetIdealActivity_140E96F40(NPC*, int);

__forceinline Memory* Lookup(Enemies* enemies, Entity* enemy)
{
    Entity* key = enemy == reinterpret_cast<Entity*>(1) ? nullptr : enemy;
    byte index = Find_140F35900(&enemies->compare, &key);
    return index == 0xff ? nullptr : enemies->nodes[index].value;
}
}

// @decomp va=0x140ea2ac0 symbol=GetBurstScale_140EA2AC0 status=cleaned name=GetBurstScale subsys=ai_and_nav
extern "C" DECOMP_NOINLINE float GetBurstScale_140EA2AC0(NPC* npc, Entity* enemy)
{
    Memory* memory = Lookup(npc->enemies, enemy);
    return memory ? memory->burstScale : g_Settings_165E4B850[npc->settings].burstScale;
}

// @decomp va=0x140ea2b60 symbol=GetSpreadScale_140EA2B60 status=cleaned name=GetSpreadScale subsys=ai_and_nav
extern "C" DECOMP_NOINLINE float GetSpreadScale_140EA2B60(NPC* npc)
{
    float scale = npc->accuracy * npc->enemyAccuracy;
    Entity* enemy = npc->methods->GetEnemy(npc);
    if (enemy)
    {
        CombatCharacter* target = enemy->methods->AsCombatCharacter(enemy);
        if (target)
            scale *= target->accuracy;
    }
    return 1.0f / (0.00001f > scale ? 0.00001f : scale);
}

// @decomp va=0x140ea3dd0 symbol=GetEnemyMemory_140EA3DD0 status=cleaned name=GetEnemyMemory subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Memory* GetEnemyMemory_140EA3DD0(NPC* npc)
{
    Entity* enemy = npc->methods->GetEnemy(npc);
    if (!enemy)
        return nullptr;
    return Lookup(npc->enemies, enemy);
}

// @decomp va=0x140ea4420 symbol=EnemySerialChanged_140EA4420 status=cleaned name=EnemySerialChanged subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool EnemySerialChanged_140EA4420(NPC* npc, Entity* target)
{
    Entity* enemy = npc->methods->GetEnemy(npc);
    if (enemy && enemy == target && enemy->methods->IsPlayer(enemy))
        return GetSerial_140BE20A0(target) != npc->enemies->serial;
    return false;
}

// @decomp va=0x140ea4a20 symbol=EnemyMemoryExpired_140EA4A20 status=cleaned name=EnemyMemoryExpired subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int EnemyMemoryExpired_140EA4A20(NPC* npc, float interval)
{
    Memory* memory = GetEnemyMemory_140EA3DD0(npc);
    if (!memory)
        return 2;
    if (memory->time == FLT_MAX)
        return 0;
    return gpGlobals_14D4EC368->curtime - memory->time > interval;
}

// @decomp va=0x140ea5050 symbol=UpdateMovementActivity_140EA5050 status=cleaned name=UpdateMovementActivity subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void UpdateMovementActivity_140EA5050(NPC* npc)
{
    Path* path = npc->navigator->path;
    int translated = path->goal ? path->activity : 0;
    if (translated <= 0)
        translated = Translate_140E96610(npc, npc->crouching ? 74 : 2, false);
    if (translated != npc->translated)
        SetIdealActivity_140E96F40(npc, translated);
}

// @decomp va=0x140ea5420 symbol=GetEnemyCombatCharacter_140EA5420 status=cleaned name=GetEnemyCombatCharacter subsys=ai_and_nav
extern "C" DECOMP_NOINLINE CombatCharacter* GetEnemyCombatCharacter_140EA5420(NPC* npc)
{
    if (!npc->methods->GetEnemy(npc))
        return nullptr;
    Entity* enemy = npc->methods->GetEnemy(npc);
    return enemy->methods->AsCombatCharacter(enemy);
}
} // namespace src_u12

// --- Merged from an1_facing_ideal_large.cpp ---
namespace src_u13 {
// Server AI facing ideal.

namespace
{
struct Vector { float x, y, z; };
struct Motor;
struct NPC
{
    byte pad[0x560];
    Vector angles;
    byte pad2[0x5a34 - 0x56c];
    unsigned conditions[3];
    byte pad3[0x5c48 - 0x5a40];
    Motor* motor;
};
struct Motor
{
    void* methods;
    NPC* owner;
    byte pad[0x9c - 16];
    float idealYaw;
};
extern "C" float Floor_141201848(float);
extern "C" float AngleDiff_14042FF30(float, float);
}

// @decomp va=0x140ea3d30 symbol=FacingIdeal_140EA3D30 status=cleaned name=FacingIdeal subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool FacingIdeal_140EA3D30(NPC* npc, float tolerance)
{
    tolerance = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(tolerance), _mm_set_ss(0.006f)));
    Motor* motor = npc->motor;
    Vector angles = motor->owner->angles;
    float turns = angles.y / 360.0f;
    float yaw = (turns - Floor_141201848(turns)) * 360.0f;
    float diff = AngleDiff_14042FF30(motor->idealYaw, yaw);
    return tolerance >= float(fabs(double(diff)));
}
} // namespace src_u13

// --- Merged from an1_facing_point_large.cpp ---
namespace src_u14 {
// Server AI facing point.

namespace
{
struct Vector { float x, y, z; };
struct Actor
{
    struct Methods
    {
        void* slots[314];
        Vector* (*HeadDirection)(Actor*, Vector*);
    }* methods;
    byte pad[0x665c - 8];
    Vector eyePosition;
};
extern "C" void UpdateLatchedValues_140E830F0(Actor*);
extern "C" float g_MinLength_163FEA524;
}

// @decomp va=0x140e83380 symbol=FacingPoint_140E83380 status=cleaned name=FacingPoint subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool FacingPoint_140E83380(Actor* actor, const Vector& point)
{
    Vector forward;
    actor->methods->HeadDirection(actor, &forward);
    UpdateLatchedValues_140E830F0(actor);
    Vector eye = actor->eyePosition;
    float x = point.x - eye.x;
    float y = point.y - eye.y;
    float z = point.z - eye.z;
    float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(y*y + x*x + z*z)));
    float inv = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_load_ss(&g_MinLength_163FEA524)));
    if (length < 1.0f)
        return false;
    return inv*y*forward.y + inv*x*forward.x + inv*z*forward.z > 0.5f;
}
} // namespace src_u14

// --- Merged from an1_force_miss_large.cpp ---
namespace src_u15 {
// Server AI force AI miss player.

namespace
{
struct Globals
{
    byte pad[16];
    float curtime;
};
struct Weapon
{
    byte pad[0x2214];
    bool allowMiss;
};
struct Entity
{
    struct Methods
    {
        void* slots[93];
        bool (*IsPlayer)(Entity*);
        void* pad[127 - 94];
        Entity* (*GetEnemy)(Entity*);
    }* methods;
};
struct Variant
{
    union
    {
        void* handle;
        bool result;
    };
    int extra;
    short flags, type;

    Variant() : flags(0), type(0) { handle = nullptr; }
    Variant(void* h) : flags(0), type(35) { handle = h; }
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" void* g_ForceMiss_1417293E8;
extern "C" void* g_VM_14D4EA680;
extern "C" float LastTime_140EA47B0(Entity*);
extern "C" void* ScriptHandle_140B5EB70(Entity*);
extern "C" void Invoke_141055BF0(void*, void*, Variant*, int, Variant*, void*);
extern "C" void Warning_1408DDC70(const char*, ...);
}

// @decomp va=0x140ea2df0 symbol=ForceAIMissPlayer_140EA2DF0 status=cleaned name=ForceAIMissPlayer subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool ForceAIMissPlayer_140EA2DF0(Entity* npc, Entity* target, Weapon* weapon)
{
    float now = gpGlobals_14D4EC368->curtime;
    if (now - LastTime_140EA47B0(npc) < 1.0f &&
        target->methods->IsPlayer(target) && (!weapon || weapon->allowMiss))
    {
        void* callback = g_ForceMiss_1417293E8;
        if (callback)
        {
            Variant result;
            Entity* enemy = npc->methods->GetEnemy(npc);
            void* enemyHandle = enemy ? ScriptHandle_140B5EB70(enemy) : nullptr;
            Variant args[] = { ScriptHandle_140B5EB70(npc), enemyHandle };
            Invoke_141055BF0(g_VM_14D4EA680, callback, args, 2, &result, nullptr);
            if (result.type != 6)
                Warning_1408DDC70("CodeCallback_ForceAIMissPlayer expecting bool return value\n");
            else
                return result.result;
        }
    }
    return false;
}
} // namespace src_u15

// --- Merged from an1_head_large.cpp ---
namespace src_u16 {
// Server AI should react, default mode, head yaw, and related helpers.

namespace
{
struct Vector
{
    float x, y, z;
};
struct Random
{
    struct Methods
    {
        void* slots[3];
        int (*RandomInt)(Random*, int, int);
    }* methods;
};
struct Globals
{
    byte pad[16];
    float curtime;
};
struct Settings
{
    byte pad[0x18f4];
    float reactInterval;
    byte pad2[0x19e0 - 0x18f8];
    bool customEyeOffset;
    byte pad3[0x1a4d - 0x19e1];
    bool crouchActivity;
    byte pad4[0x1a7c - 0x1a4e];
    Vector eyeOffset;
    byte pad5[0x1e10 - 0x1a88];
};
struct NPC
{
    struct Methods
    {
        void* slots[310];
        Vector* (*Angles)(NPC*, Vector*);
    }* methods;
    byte pad[0xb44 - 8];
    float scale;
    byte pad2[0x5b40 - 0xb48];
    int settings;
    byte pad3[0x5c6c - 0x5b44];
    Vector eyeOffset;
    byte pad4[0x5c98 - 0x5c78];
    volatile float headYaw;
    float headPitch;
    byte pad5[0x5f18 - 0x5ca0];
    float lastReactTime;
    byte pad6[0x63fd - 0x5f1c];
    bool crouching;
    byte pad7[0x6608 - 0x63fe];
    Random random;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Settings* g_Settings_165E4B850;
extern "C" void AngleVectors_14042C150(const Vector*, Vector*);

__forceinline float CalcHeadYaw(NPC* npc, Vector& angles)
{
    Vector* body = npc->methods->Angles(npc, &angles);
    float yaw = (npc->headYaw + body->y) / 360.0f;
    return (yaw - floorf(yaw)) * 360.0f;
}
}

// @decomp va=0x140e89220 symbol=ShouldReact_140E89220 status=cleaned name=ShouldReact subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool ShouldReact_140E89220(NPC* npc, int chance)
{
    return chance && gpGlobals_14D4EC368->curtime > g_Settings_165E4B850[npc->settings].reactInterval + npc->lastReactTime
        && npc->random.methods->RandomInt(&npc->random, 0, 100) < chance;
}

// @decomp va=0x140e89520 symbol=DefaultMode_140E89520 status=cleaned name=DefaultMode subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int DefaultMode_140E89520(NPC*, void*, int mode)
{
    return mode != -1 ? mode : 2;
}

// @decomp va=0x140e89e10 symbol=HeadYaw_140E89E10 status=cleaned name=HeadYaw subsys=ai_and_nav
extern "C" DECOMP_NOINLINE float HeadYaw_140E89E10(NPC* npc)
{
    Vector angles;
    return CalcHeadYaw(npc, angles);
}

// @decomp va=0x140e89ed0 symbol=HeadDirection_140E89ED0 status=cleaned name=HeadDirection subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* HeadDirection_140E89ED0(NPC* npc, Vector* out)
{
    Vector angles;
    float yaw = CalcHeadYaw(npc, angles);
    angles.x = npc->headPitch;
    angles.y = yaw;
    angles.z = 0.0f;
    AngleVectors_14042C150(&angles, out);
    return out;
}
} // namespace src_u16

// --- Merged from an1_ideal_state_large.cpp ---
namespace src_u17 {
// Server AI select ideal state.

namespace
{
enum NPCState
{
    INVALID = -1, IDLE = 1, ALERT, COMBAT, GRAPPLED, FALLING, SCRIPT, DEAD
};
struct Globals
{
    byte pad[16];
    float curtime;
};
struct Settings
{
    byte pad[0x18b8];
    float alertTime;
    byte pad2[0x1e10 - 0x18bc];
};
struct NPC;
struct Motor
{
    void* methods;
    NPC* owner;
    byte pad[0x9c - 16];
    float idealYaw;
};
struct NPC
{
    struct Methods
    {
        void* pad[127];
        NPC* (*GetEnemy)(NPC*);
        void* pad2[433 - 128];
        float (*CalcIdealYaw)(NPC*, const void*);
    }* methods;
    byte pad[0x499 - 8];
    byte lifeState;
    byte pad2[0xdc0 - 0x49a];
    bool scripted;
    byte pad3[0x17fc - 0xdc1];
    int scriptState;
    byte pad4[0x5994 - 0x1800];
    int taskStatus;
    byte pad5[0x5a34 - 0x5998];
    unsigned conditions[2];
    byte pad6[0x5a6c - 0x5a3c];
    NPCState state;
    byte pad7[0x5a84 - 0x5a70];
    NPCState idealState;
    byte pad8[0x5b40 - 0x5a88];
    int settings;
    byte pad9[0x5c48 - 0x5b44];
    Motor* motor;
    byte pad10[0x5d0c - 0x5c50];
    float alertEventTime;
    byte pad11[0x65fc - 0x5d10];
    bool falling;
    bool grappled;
};
extern "C" Settings* g_Settings_165E4B850;
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" bool RespondToDamage_140E93330(NPC*);
extern "C" void* GetBestSound_140E898A0(NPC*);
extern "C" const void* SoundReactOrigin_140E06830(void*);
extern "C" void ExitSequence_140B468C0(NPC*);

__forceinline NPCState SelectIdleIdealState(NPC* npc)
{
    if (!(npc->conditions[0] & 0x40000040))
    {
        if (RespondToDamage_140E93330(npc) || (npc->conditions[1] & 0x3a00000))
            return ALERT;
        return INVALID;
    }
    return COMBAT;
}

__forceinline NPCState SelectAlertIdealState(NPC* npc)
{
    if ((npc->conditions[0] & 0x40000040) || npc->methods->GetEnemy(npc))
        return COMBAT;
    if (RespondToDamage_140E93330(npc))
        return ALERT;
    if (static_cast<byte>(npc->conditions[1] >> 23) & 1)
    {
        void* sound = GetBestSound_140E898A0(npc);
        if (sound)
        {
            Motor* motor = npc->motor;
            const void* origin = SoundReactOrigin_140E06830(sound);
            motor->idealYaw = motor->owner->methods->CalcIdealYaw(motor->owner, origin);
        }
        return ALERT;
    }
    if (npc->alertEventTime > 0.0f &&
        gpGlobals_14D4EC368->curtime - npc->alertEventTime > g_Settings_165E4B850[npc->settings].alertTime)
        return IDLE;
    return INVALID;
}
}

// @decomp va=0x140e93560 symbol=SelectIdealState_140E93560 status=cleaned name=SelectIdealState subsys=ai_and_nav
extern "C" DECOMP_NOINLINE NPCState SelectIdealState_140E93560(NPC* npc)
{
    if (npc->grappled)
        return GRAPPLED;
    if (npc->falling)
        return FALLING;

    switch (npc->state)
    {
    case IDLE:
    {
        NPCState next = SelectIdleIdealState(npc);
        if (next != INVALID)
        {
            npc->alertEventTime = gpGlobals_14D4EC368->curtime;
            return next;
        }
        break;
    }
    case ALERT:
    {
        NPCState next = SelectAlertIdealState(npc);
        if (next != INVALID)
        {
            if (next != IDLE)
                npc->alertEventTime = gpGlobals_14D4EC368->curtime;
            return next;
        }
        break;
    }
    case COMBAT:
        if (!npc->methods->GetEnemy(npc))
            return ALERT;
        break;
    case FALLING:
        return ALERT;
    case SCRIPT:
        if (npc->taskStatus == 4 || (npc->conditions[0] & 0x18000))
        {
            if (npc->lifeState == 1)
            {
                if (npc->idealState != DEAD)
                    npc->idealState = DEAD;
            }
            else if (npc->scripted && !npc->scriptState)
                ExitSequence_140B468C0(npc);
        }
        if (npc->idealState == IDLE)
        {
            npc->state = IDLE;
            NPCState next = SelectIdealState_140E93560(npc);
            npc->state = SCRIPT;
            if (next != INVALID)
                return next;
        }
        break;
    case DEAD:
        return DEAD;
    }
    return npc->idealState;
}
} // namespace src_u17

// --- Merged from an1_init_physics_large.cpp ---
namespace src_u18 {
// Server AI init NPC physics.


namespace
{
struct Vector { float x, y, z; };
struct Physics
{
    struct Methods
    {
        void* slots[9];
        void (*EnableCollisions)(Physics*, bool);
        void* pad[25 - 10];
        void (*SetMass)(Physics*, float);
        void* pad2[33 - 26];
        void (*SetContents)(Physics*, int);
    }* methods;
};
struct NPC
{
    struct Methods
    {
        void* slots[174];
        void (*DestroyPhysics)(NPC*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte pad2[0x230 - 0x5a];
    unsigned flags;
    byte pad3[0x308 - 0x234];
    byte moveType;
    byte pad4[0x3b8 - 0x309];
    Physics* physics;
    byte pad5[0x450 - 0x3c0];
    Vector origin, angles;
    byte pad6[0x162c - 0x468];
    float mass;
    byte pad7[0x63e8 - 0x1630];
    Physics* initialized;
    byte pad8[2];
    bool checkContacts;
};
struct Studio
{
    byte pad[0x150];
    float mass;
};
struct Header
{
    void* pad;
    Studio* model;
};
extern "C" void CalculateAbsPosition_140D00790(NPC*);
extern "C" Physics* CreatePhysics_140F64230(NPC*, Vector*, Vector*);
extern "C" void SetPhysics_140B5D5E0(NPC*, Physics*);
extern "C" Header* GetModel_140B38A40(NPC*);

__forceinline void Update(NPC* npc)
{
    if (static_cast<byte>(npc->flags >> 11) & 1)
        CalculateAbsPosition_140D00790(npc);
}
}

// @decomp va=0x140e977d0 symbol=InitNPCPhysics_140E977D0 status=cleaned name=InitNPCPhysics subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void InitNPCPhysics_140E977D0(NPC* npc)
{
    if (npc->moveType == 7)
        return;
    if (npc->physics)
    {
        npc->physics->methods->EnableCollisions(npc->physics, false);
        npc->methods->DestroyPhysics(npc);
    }
    if (npc->index != -1 && !(npc->flags & 1))
    {
        npc->methods->DestroyPhysics(npc);
        Update(npc);
        Vector* origin = &npc->origin;
        Update(npc);
        Physics* obj = CreatePhysics_140F64230(npc, origin, &npc->angles);
        if (obj)
            SetPhysics_140B5D5E0(npc, obj);
    }
    Physics* obj = npc->physics;
    npc->initialized = obj;
    float mass = 0;
    Header* hdr = GetModel_140B38A40(npc);
    if (hdr)
        mass = hdr->model->mass;
    _ReadWriteBarrier();
    npc->mass = mass > 1.0f ? mass : 100.0f;
    if (obj)
    {
        obj->methods->SetContents(obj, 0x2000000);
        obj->methods->SetMass(obj, npc->mass);
        npc->checkContacts = true;
    }
}
} // namespace src_u18

// --- Merged from an1_is_unreachable_large.cpp ---
namespace src_u19 {
// Server AI is unreachable.

namespace
{
struct Vector { float x, y, z; };
struct Entity
{
    void* methods;
    unsigned handle;
    byte pad[0x230 - 12];
    unsigned flags;
    byte pad2[0x450 - 0x234];
    Vector origin;

    __forceinline const Vector& GetAbsOrigin();
};
struct Entry
{
    Entity* entity;
    unsigned serial;
    byte pad[36];
};
struct Globals
{
    byte pad[16];
    float curtime;
};
extern "C" void CalculateAbsPosition_140D00790(Entity*);
extern "C" Entry g_Entities_14241F1A8[];
extern "C" Globals* gpGlobals_14D4EC368;

__forceinline const Vector& Entity::GetAbsOrigin()
{
    if (static_cast<byte>(flags >> 11) & 1)
        CalculateAbsPosition_140D00790(this);
    return origin;
}

struct Unreachable
{
    unsigned handle;
    float expires;
    Vector pos;

    __forceinline Entity* Get() const
    {
        if (handle == ~0u)
            return nullptr;
        const Entry& entry = g_Entities_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
        return entry.serial == (handle >> 16) ? entry.entity : nullptr;
    }
};
struct List
{
    Unreachable* data;
    long long capacity, growSize;
    int count;

    __forceinline void Remove(int i)
    {
        if (count > 0)
        {
            if (i != count - 1)
                data[i] = data[count - 1];
            --count;
        }
    }
};
struct NPC
{
    struct Methods
    {
        void* slots[127];
        Entity* (*GetEnemy)(NPC*);
    }* methods;
    byte pad[0x5bec - 8];
    int enemiesSerial;
    byte pad2[0x5c08 - 0x5bf0];
    List unreachable;
};
}

// @decomp va=0x140e9a340 symbol=IsUnreachable_140E9A340 status=cleaned name=IsUnreachable subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool IsUnreachable_140E9A340(NPC* npc, Entity* enemy)
{
    for (int i = npc->unreachable.count - 1; i >= 0; --i)
    {
        if (!npc->unreachable.data[i].Get())
            npc->unreachable.Remove(i);
        else if (enemy == npc->unreachable.data[i].Get())
        {
            const Unreachable& record = npc->unreachable.data[i];
            if (!(gpGlobals_14D4EC368->curtime > record.expires))
            {
                const Vector& pos = enemy->GetAbsOrigin();
                float x = pos.x - record.pos.x;
                float y = pos.y - record.pos.y;
                float z = pos.z - record.pos.z;
                if (!(y*y + x*x + z*z > 14400.0f))
                    return true;
            }
            npc->unreachable.Remove(i);
            return false;
        }
    }
    return false;
}
} // namespace src_u19

// --- Merged from an1_light_pain_large.cpp ---
namespace src_u20 {
// Server AI clear primary behavior, flinch, and can flinch.

namespace
{
struct Globals
{
    byte pad[16];
    float curtime;
};
struct Settings
{
    byte pad[0x18d8];
    float lightPainInterval;
    byte pad2[0x1e10 - 0x18dc];
};
struct DamageInfo
{
    byte pad[0x38];
    float damage;
};
struct Behavior
{
    struct Methods
    {
        void* slots[12];
        bool (*IsRunning)(Behavior*);
    }* methods;
};
struct NPC
{
    struct Methods
    {
        void* slots[470];
        bool (*ShouldFlinch)(NPC*, const DamageInfo*);
    }* methods;
    byte pad[0x5a08 - 8];
    Behavior* primary;
    byte pad2[0x5a34 - 0x5a10];
    unsigned conditions[3];
    byte pad3[0x5b40 - 0x5a40];
    int settings;
    byte pad4[0x5cf4 - 0x5b44];
    float lastLightPainTime;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Settings* g_Settings_165E4B850;
extern "C" void Flinch_140EDC250(NPC*, bool);

}

// @decomp va=0x140e86070 symbol=ClearPrimaryBehavior_140E86070 status=cleaned name=ClearPrimaryBehavior subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool ClearPrimaryBehavior_140E86070(NPC* npc, Behavior* behavior, bool keep)
{
    if (behavior != npc->primary || behavior->methods->IsRunning(behavior) || keep)
        return false;
    if (npc->primary)
        npc->primary = nullptr;
    return true;
}

// @decomp va=0x140e87200 symbol=Flinch_140E87200 status=cleaned name=Flinch subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int Flinch_140E87200(NPC* npc, const DamageInfo* damage)
{
    if (gpGlobals_14D4EC368->curtime - npc->lastLightPainTime >= g_Settings_165E4B850[npc->settings].lightPainInterval)
        Flinch_140EDC250(npc, npc->methods->ShouldFlinch(npc, damage));
    return 1;
}

// @decomp va=0x140e87450 symbol=CanFlinch_140E87450 status=cleaned name=CanFlinch subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CanFlinch_140E87450(NPC* npc, const DamageInfo* damage)
{
    if (gpGlobals_14D4EC368->curtime - npc->lastLightPainTime < g_Settings_165E4B850[npc->settings].lightPainInterval)
        return false;
    return damage->damage > 0.0f;
}
} // namespace src_u20

// --- Merged from an1_max_enemy_distance_large.cpp ---
namespace src_u21 {
// Server AI get max enemy distance.

namespace
{
struct NPC
{
    byte pad[0x5b40];
    int settings;
    byte pad2[0x5eb4 - 0x5b44];
    float maxEnemyDist, maxEnemyDistHeavy;
};
struct Entity
{
    struct Methods
    {
        void* slots[142];
        int (*Armor)(Entity*);
    }* methods;
};
struct Settings
{
    byte pad[0x1924];
    float normal, heavy, recent, recentHeavy;
    byte pad2[0x1e10 - 0x1934];
};
struct Memory
{
    byte pad[0x40];
    float lastTime;
};
struct Globals
{
    byte pad[16];
    float curtime;
};
struct ConVar
{
    byte pad[0x68];
    float value;
};
extern "C" Settings* g_Settings_165E4B850;
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" ConVar* g_RecentEnemyTime_1427BEF38;
}

// @decomp va=0x140e9a690 symbol=GetMaxEnemyDistance_140E9A690 status=cleaned name=GetMaxEnemyDistance subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool GetMaxEnemyDistance_140E9A690(NPC* npc, Entity* enemy, Memory* memory, float* range)
{
    const Settings& settings = g_Settings_165E4B850[npc->settings];
    bool normal = enemy->methods->Armor(enemy) == 0;
    if (memory && gpGlobals_14D4EC368->curtime - memory->lastTime < g_RecentEnemyTime_1427BEF38->value)
    {
        if (normal)
            *range = npc->maxEnemyDist >= 0 ? npc->maxEnemyDist : settings.recent;
        else
            *range = npc->maxEnemyDistHeavy >= 0 ? npc->maxEnemyDistHeavy : settings.recentHeavy;
        return true;
    }

    if (normal)
        *range = npc->maxEnemyDist >= 0 ? npc->maxEnemyDist : g_Settings_165E4B850[npc->settings].normal;
    else
        *range = npc->maxEnemyDistHeavy >= 0 ? npc->maxEnemyDistHeavy : g_Settings_165E4B850[npc->settings].heavy;
    return false;
}
} // namespace src_u21

// --- Merged from an1_misc_large.cpp ---
namespace src_u22 {
// Server AI init components and aim at origin.

namespace
{
struct Entity
{
    byte pad[0x230];
    unsigned flags;
    byte pad2[0x450 - 0x234];
    float origin[3];
};
extern "C" bool BaseCreateComponents_140CE4CD0(Entity*);
extern "C" bool CreateComponents_140EB88F0(Entity*);
extern "C" void CalcAbsPosition_140D00790(Entity*);
extern "C" void AimAt_140EBBFD0(Entity*, Entity*, const float*);
}

// @decomp va=0x140eb64d0 symbol=InitComponents_140EB64D0 status=cleaned name=InitComponents subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool InitComponents_140EB64D0(Entity* npc)
{
    if (!BaseCreateComponents_140CE4CD0(npc))
        return false;
    return CreateComponents_140EB88F0(npc);
}

// @decomp va=0x140ebbc30 symbol=AimAtOrigin_140EBBC30 status=cleaned name=AimAtOrigin subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AimAtOrigin_140EBBC30(Entity* npc, Entity* target)
{
    if (static_cast<byte>(target->flags >> 11) & 1)
        CalcAbsPosition_140D00790(target);
    AimAt_140EBBFD0(npc, target, target->origin);
}
} // namespace src_u22

// --- Merged from an1_network_limits_large.cpp ---
namespace src_u23 {
// Server AI set lower limit and clear fireteam.

namespace
{
struct ChangeList
{
    byte pad[0x40];
    short flags[1];
};
struct Globals
{
    byte pad[0x10];
    float curtime;
    byte pad2[0x78 - 0x14];
    ChangeList* changes;
};
extern "C" Globals* gpGlobals_14D4EC368;

struct NPC
{
    byte pad[0x58];
    short index;
    byte pad2[0x620 - 0x5a];
    unsigned leader;
    byte pad3[0x11f8 - 0x624];
    float low, high;
    byte pad4[0x64b0 - 0x1200];
    int fireteamSlot;

    __forceinline void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->changes->flags[index], 0x200);
    }
    template <class T> __forceinline void Set(T& field, T value)
    {
        if (field != value)
        {
            Changed();
            field = value;
        }
    }
};

struct Entry
{
    NPC* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entities_14241F1A8[];

__forceinline NPC* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    unsigned index = static_cast<unsigned short>(handle);
    unsigned serial = handle >> 16;
    if (g_Entities_14241F1A8[index].serial != serial)
        return nullptr;
    return g_Entities_14241F1A8[index].entity;
}
}

// @decomp va=0x140e85e50 symbol=SetLowerLimit_140E85E50 status=cleaned name=SetLowerLimit subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetLowerLimit_140E85E50(NPC* npc, float value)
{
    npc->Set(npc->low, value);
    float upper = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(npc->high), _mm_set_ss(value)));
    if (npc->high != upper)
        npc->Set(npc->high, upper);
}

// @decomp va=0x140ebcd60 symbol=ClearFireteam_140EBCD60 status=cleaned name=ClearFireteam subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ClearFireteam_140EBCD60(NPC* npc)
{
    npc->Set(npc->fireteamSlot, 4);
    if (Resolve(npc->leader))
    {
        npc->Changed();
        npc->leader = ~0u;
    }
}
} // namespace src_u23
