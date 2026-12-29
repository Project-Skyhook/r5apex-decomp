// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;
    Vector& operator=(const Vector& rhs)
    {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
};

struct Navigator
{
    byte pad[24];
    int type;
};
struct Pathfinder
{
    byte pad[0x30];
    void* mesh;
    byte pad2[0x90 - 0x38];
    byte filter[8];
};
struct NPC
{
    byte pad[0x15f4];
    int hull;
    byte pad2[0x5c28 - 0x15f8];
    Navigator* navigator;
    byte pad3[8];
    Pathfinder* path;
    byte pad4[0x6260 - 0x5c40];
    byte onFailure[0x65c4 - 0x6260];
    unsigned mask;
};
struct Platform
{
    byte pad[0x13fb];
    bool disabled;
    byte pad2;
    bool navigable;
};
struct Entity
{
    struct Methods
    {
        void* slots[75];
        Platform* (*AsPlatform)(Entity*);
    }* methods;
    byte pad[0x230 - 8];
    unsigned flags;
};
struct Trace
{
    byte pad[0x10];
    Vector end;
    byte pad3[0x30 - 0x1c];
    float fraction;
    byte pad4[5];
    bool startsolid;
    byte pad5[0x60 - 0x3a];
    Entity* hit;
    byte pad2[0x180 - 0x68];
};
struct Assault;
extern "C" bool GetAssault_140D10580(NPC*, Assault**);
extern "C" const char* DebugName_140B61E30(NPC*);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void TraceGround_140EF9880(int, unsigned, Vector*, float, Vector*, Trace*);
extern "C" Entity* RootParent_140B5E5F0(Entity*);
extern "C" __declspec(restrict) Vector* WorldToLocal_140C1C150(Vector*, Platform*, Vector*);
extern "C" unsigned FindNearestPoly_140F483F0(void**, Vector*, const Vector*, byte*, unsigned*, Vector*);
extern "C" void FireOutput_140D0D600(byte*, NPC*, NPC*, float);
extern "C" void SetAssaultPoint_140EDFF20(Assault*, Vector*, Platform*);

__forceinline Platform* GroundPlatform(Entity* hit)
{
    if (hit && (hit->flags & 0x8000))
    {
        Entity* root = RootParent_140B5E5F0(hit);
        Platform* platform = root->methods->AsPlatform(root);
        if (platform && !platform->disabled && platform->navigable)
            return platform;
    }
    return nullptr;
}
}

// @decomp va=0x140ebd560 symbol=InitAssaultBehavior_140EBD560 status=cleaned name=InitAssaultBehavior subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void InitAssaultBehavior_140EBD560(NPC* npc, const Vector& point, const Vector& extents)
{
    Assault* assault;
    if (!GetAssault_140D10580(npc, &assault))
    {
        Error_1408DDB70("AI %s does not support assault behavior\n", DebugName_140B61E30(npc));
        return;
    }

    Vector pos = point;

    Trace tr;
    TraceGround_140EF9880(npc->hull, npc->mask & ~0x2000000, &pos, -1.5f, nullptr, &tr);
    Platform* platform = GroundPlatform(tr.hit);
    if (npc->path->mesh && ((1u << npc->navigator->type) & 0xe1))
    {
        struct Locations
        {
            Vector nearest;
            float pad;
            Vector temp;
        } locations;
        Vector& nearest = locations.nearest;
        Vector& temp = locations.temp;
        if (platform)
            pos = *WorldToLocal_140C1C150(&temp, platform, &pos);

        unsigned poly = 0;
        unsigned status = FindNearestPoly_140F483F0(&npc->path->mesh, &pos, &extents, npc->path->filter, &poly, &nearest);
        if (!(status & 0x80ffffff) && poly)
        {
            Trace ground;
            temp.x = temp.y = 0;
            temp.z = 1;
            TraceGround_140EF9880(npc->hull, npc->mask & ~0x2000000, &nearest, -1.5f, &temp, &ground);
            Vector result;
            if (!ground.startsolid && ground.fraction != 1.0f)
                result = ground.end;
            else
            {
                result.z = nearest.z;
                result.y = nearest.y;
                result.x = nearest.x;
            }
            pos = result;
        }
        else
            FireOutput_140D0D600(npc->onFailure, npc, npc, 0.0f);
    }
    SetAssaultPoint_140EDFF20(assault, &pos, platform);
}
