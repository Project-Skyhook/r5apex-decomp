#include "tier0/pointer_bits.h"
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vector
{
    float x, y, z;
    void Copy(const Vector& v)
    {
        float a = v.x;
        _ReadBarrier();
        float b = v.y;
        x = a;
        _ReadWriteBarrier();
        float c = v.z;
        y = b;
        z = c;
    }
    void operator=(const Vector& __restrict v) { float a = v.x, b = v.y; x = a; float c = v.z; y = b; z = c; }
};
struct Trace
{
    byte pad[16];
    Vector end;
    byte pad2[0x30 - 28];
    float fraction;
    byte pad3[5];
    bool startSolid;
    byte pad4[0x180 - 0x3a];
};
struct Globals { byte pad[16]; float curtime; byte pad2[0x78 - 20]; short* changes; };
struct Entity { byte pad[0x1490]; Vector up; };
struct Entry { Entity* entity; unsigned serial; byte pad[36]; };
extern "C" Entry g_Entities_14241F1A8[];
extern "C" Globals* gpGlobals_14D4EC368;
struct Inventory { byte pad[0x44]; unsigned active; };
struct NPC
{
    struct Methods
    {
        void* pad[127];
        Entity* (*GetEnemy)(NPC*);
        void* pad2[331 - 128];
        Inventory* (*GetInventory)(NPC*);
    }* methods;
    byte pad[0x38 - 8];
    void (*think)(NPC*);
    byte pad2[0x58 - 0x40];
    short index;
    byte pad3[0x444 - 0x5a];
    Vector angles;
    byte pad4[0xdc0 - 0x450];
    bool scripted;
    byte pad5[0x15f4 - 0xdc1];
    int hull;
    byte pad6[0x5978 - 0x15f8];
    int* previous;
    int* schedule;
    byte pad7[8];
    u64 taskTime, taskState;
    byte pad8[0x10];
    int task;
    u16 status;
    byte active, completed, failed, interrupted, paused;
    byte pad9[0x5a38 - 0x59bb];
    unsigned conditions;
    byte pad10[0x5a50 - 0x5a3c];
    unsigned ground;
    byte pad11[0x5a84 - 0x5a54];
    int ideal;
    byte pad12[0x5a97 - 0x5a88];
    bool alwaysAlert;
    byte pad13[0x5bfc - 0x5a98];
    unsigned capabilities;
    byte pad14[0x5c38 - 0x5c00];
    byte* pathfinder;
    byte pad15[0x5c68 - 0x5c40];
    float checkGround;
    byte pad16[0x5ca0 - 0x5c6c];
    int adjustCount;
    byte pad17[0x5cb1 - 0x5ca4];
    bool parented;
    byte pad18[0x5cbc - 0x5cb2];
    int startRef;
    byte pad19[0x5d0c - 0x5cc0];
    float alertTime;
    byte pad20[0x5d7c - 0x5d10];
    int goal;
    byte pad21[0x63fe - 0x5d80];
    bool blocked;
    byte pad22[0x64a8 - 0x63ff];
    unsigned networkFlags;
    byte pad23[0x65c4 - 0x64ac];
    unsigned traceMask;
};

__forceinline void SetIdealState(NPC* npc, int state)
{
    if (npc->scripted && npc->ideal == 6)
        return;
    _ReadWriteBarrier();
    if (state != npc->ideal && npc->ideal != 7)
    {
        if (npc->alwaysAlert && state == 1)
            state = 2;
        npc->ideal = state;
    }
}
__forceinline void ClearSchedule(NPC* npc, int reason)
{
    int* current = npc->schedule;
    npc->taskState = 0;
    npc->active = 0;
    npc->completed = 0;
    npc->failed = 0;
    npc->interrupted = 1;
    _ReadWriteBarrier();
    if (reason == 65)
        npc->taskTime = 0;
    npc->previous = current;
    npc->schedule = nullptr;
    if (reason == 64)
        npc->taskTime = 0;
    npc->task = 0;
    npc->status = 0;
    npc->paused = 0;
    _ReadWriteBarrier();
    npc->blocked = false;
}
__forceinline Entity* Resolve(unsigned h)
{
    if (h == ~0u)
        return nullptr;
    int idx = static_cast<unsigned short>(h);
    unsigned serial = h >> 16;
    return g_Entities_14241F1A8[idx].serial == serial ? g_Entities_14241F1A8[idx].entity : nullptr;
}
extern "C" void ResetScript_140EBA380(NPC*);
extern "C" void UpdateGround_140E902D0(NPC*);
extern "C" int CheckHull_140CDE7F0(NPC*, int);
extern "C" Vector* GetPosition_140E900E0(NPC*, Vector*);
extern "C" unsigned ClosestPointOnPoly_140F47300(void*, unsigned, const Vector*, Vector*, bool*, float*);
extern "C" Vector* WorldPosition_140C1C060(Vector*, Entity*, Vector*);
extern "C" void TraceGround_140EF9880(int, unsigned, Vector*, float, Vector*, Trace*);
extern "C" void SetAbsOrigin_140D01340(NPC*, Vector*);
extern "C" void Relink_140B5E900(NPC*, Vector*);
extern "C" void WeaponActivity_140FFCD40(Entity*, int, float);
extern "C" void ScriptThink_140CC8F20(NPC*);
extern "C" void SetNextThink_140B5CEC0(NPC*, float, void*);
extern "C" void FinishScript_140CC8FC0(NPC*);
}

// @decomp va=0x140eb93d0 symbol=CleanupScriptedAnimation_140EB93D0 status=cleaned name=sub_140eb93d0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CleanupScriptedAnimation_140EB93D0(NPC* npc)
{
    npc->adjustCount = 0;
    _ReadWriteBarrier();
    unsigned flags = npc->networkFlags & ~256u;
    if (npc->networkFlags != flags)
    {
        if (npc->index != -1)
            _InterlockedOr16(gpGlobals_14D4EC368->changes + 32 + npc->index, 0x200);
        npc->networkFlags = flags;
    }
    if (npc->ideal == 6)
    {
        if (npc->methods->GetEnemy(npc))
            SetIdealState(npc, 3);
        else if (npc->alertTime > 0 && gpGlobals_14D4EC368->curtime - npc->alertTime < 30 && !(npc->capabilities & 0x600000))
            SetIdealState(npc, 2);
        else
            SetIdealState(npc, 1);
        ResetScript_140EBA380(npc);
    }
    if (npc->schedule)
    {
        if (*npc->schedule == 64)
            ClearSchedule(npc, 64);
        if (npc->schedule && *npc->schedule == 65)
            ClearSchedule(npc, 65);
    }
    npc->capabilities &= ~128u;
    npc->goal = -1;
    if (npc->parented)
    {
        npc->checkGround = -1;
        PointerOps::ThroughCarry(npc)->conditions &= ~0x4000000u;
        UpdateGround_140E902D0(npc);
        npc->parented = false;
    }
    if (npc->startRef && !CheckHull_140CDE7F0(npc, npc->hull))
    {
        Vector point, origin, temp[2], up;
        auto* pos = GetPosition_140E900E0(npc, temp);
        ClosestPointOnPoly_140F47300(npc->pathfinder + 48, npc->startRef, pos, &point, nullptr, nullptr);
        Entity* ground = Resolve(npc->ground);
        if (ground)
        {
            point.Copy(*WorldPosition_140C1C060(&temp[1], ground, &point));
        }
        unsigned mask = npc->traceMask & ~0x2000000u;
        up.x = up.y = 0;
        up.z = 1;
        if (ground)
            up.Copy(ground->up);
        Trace trace;
        TraceGround_140EF9880(npc->hull, mask, &point, -1.5f, &up, &trace);
        if (trace.startSolid)
            origin = point;
        else if (trace.fraction != 1)
            origin = trace.end;
        else
            origin = point;
        SetAbsOrigin_140D01340(npc, &origin);
        Relink_140B5E900(npc, &npc->angles);
    }
    npc->startRef = 0;
    Inventory* inventory = PointerOps::ThroughSimd(npc->methods)->GetInventory(npc);
    Entity* weapon = Resolve(inventory->active);
    if (weapon)
        WeaponActivity_140FFCD40(weapon, 468, 0);
    if (npc->think == ScriptThink_140CC8F20)
    {
        npc->think = nullptr;
        SetNextThink_140B5CEC0(npc, -1, nullptr);
    }
    FinishScript_140CC8FC0(npc);
}
