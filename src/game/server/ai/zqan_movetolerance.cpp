// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Entity
{
    struct Methods
    {
        void* prefix[0x2a8 / 8];
        bool (*Blocked)(Entity*);
        void* gap[(0x2e8 - 0x2b0) / 8];
        bool (*CanMove)(Entity*);
    }* methods;
    unsigned handle;
};
struct Entry { Entity* ptr; unsigned serial; byte gap[36]; };
extern "C" Entry g_Entities_14241F1A8[];
struct Handle
{
    unsigned value;
    Entity* get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entities_14241F1A8[u16(value)];
        return entry.serial == (value >> 16) ? entry.ptr : nullptr;
    }
    bool hasEntity() const
    {
        if (value == ~0u)
            return false;
        Entry& e = g_Entities_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        return e.serial == (value >> 16) && e.ptr;
    }
};
struct Move
{
    byte prefix[0x28];
    float distance;
    byte beforeFlags[0x40 - 0x2c];
    unsigned flags;
    byte beforeResult[0x58 - 0x44];
    int result;
    byte beforeEntity[0x78 - 0x5c];
    Entity* obstacle;
};
struct Probe
{
    struct Methods
    {
        void* unused;
        bool (*Check)(Probe*, Move*, float, int*);
    }* methods;
};
struct Actor
{
    byte prefix[0x3c4];
    Handle ground;
    byte beforeHull[0x15f4 - 0x3c8];
    int hull;
    byte beforeProbe[0x5960 - 0x15f8];
    Probe probe;
};
struct Path
{
    byte prefix[0x58];
    float tolerance;
    byte beforeCorner[0x6c - 0x5c];
    float corner;
};
struct Navigator
{
    void* methods;
    Actor* owner;
    byte beforePath[0x40 - 0x10];
    Path* path;
    byte beforeBlocker[0x110 - 0x48];
    Handle blocker;
};
struct Hull { byte prefix[0x10]; float minX, minY, minZ, maxX; byte gap[32]; };
extern "C" Hull g_Hulls_1427C2860[];
extern "C" byte g_Base_142895798[], g_Prop_1428958D0[];
extern "C" Entity* Cast_14119FA5C(Entity*, int, byte*, byte*, int);
extern "C" void Next_140F15820(Navigator*);

static FORCEINLINE Navigator* GetNavigator(byte* component)
{
    return reinterpret_cast<Navigator*>(component - 16);
}
}

// @decomp va=0x140f13a90 symbol=CheckMovementTolerance_140F13A90 status=cleaned name=CheckMovementTolerance subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CheckMovementTolerance_140F13A90(byte* component, Move* move, float distance, int* result)
{
    bool atGoal = (move->flags & 1) != 0;
    bool advance = false;
    {
        float tolerance;
        if (atGoal)
            tolerance = GetNavigator(component)->path->tolerance;
        else if (!(move->flags & 4))
        {
            advance = true;
            tolerance = GetNavigator(component)->path->corner;
            if (move->distance < 48.f && move->distance - distance < tolerance)
                tolerance = move->distance + 1.f;
        }
        else
            goto blocked;
        if (distance > move->distance)
        {
            *result = 0;
            return true;
        }
        if (move->distance < tolerance && !(atGoal && move->result == -98 && move->obstacle->methods->Blocked(move->obstacle)))
        {
            move->distance = distance;
            *result = 0;
            if (advance)
                Next_140F15820(GetNavigator(component));
            else if (distance < 0.025)
                *result = move->result;
            return true;
        }
    }
blocked:
    Probe* probe = &GetNavigator(component)->owner->probe;
    if (probe->methods->Check(probe, move, distance, result))
        return true;
    if (GetNavigator(component)->blocker.hasEntity() || !move->obstacle)
        return false;
    int i = GetNavigator(component)->owner->hull;
    if (distance < g_Hulls_1427C2860[i].maxX - g_Hulls_1427C2860[i].minX && move->obstacle == GetNavigator(component)->owner->ground.get() &&
        (move->obstacle->methods->CanMove(move->obstacle) || Cast_14119FA5C(move->obstacle, 0, g_Base_142895798, g_Prop_1428958D0, 0)))
    {
        GetNavigator(component)->blocker.value = move->obstacle ? move->obstacle->handle : ~0u;
        *result = 1;
        return true;
    }
    return false;
}
