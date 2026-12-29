// Server AI get enemy aim point.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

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
