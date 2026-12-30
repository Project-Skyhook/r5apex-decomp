#include "game/server/entity_name_match.h"
#include "mathlib/vector.h"

namespace
{
struct GoalSpec
{
    int type;
    Vector pos;
    int flags, activity, field18;
    float field1c, field20;
    int field24;
    u64 mask28;
};
struct NavCtx
{
    struct Methods
    {
        void* slots[4];
        bool (*SetGoal)(NavCtx*, const GoalSpec*, s32);
    }* vtbl;
};
struct BaseNPC
{
    struct Methods
    {
        void* slots[0xc80 / 8];
        s32 (*GetActivity)(BaseNPC*, s32);
    }* vtbl;
    byte pad[0x308 - 8];
    byte moveType308;
    byte p309[0x5a97 - 0x309];
    bool searchPoint;
    byte p5a98[0xa8];
    int typeIdx5b40;
    byte p5b44[0x5c28 - 0x5b44];
    NavCtx* nav5c28;
    byte p5c30[0x5e02 - 0x5c30];
    bool hasPathGoal;
};
struct NPCTypeInfo
{
    byte pad[0x1a4f];
    bool allowMoveOverride;
    byte tail[0x1e10 - 0x1a50];
};
extern "C" u64 g_goalDefaultMask_141323818;
extern "C" u8 g_activityTable_165C4EF30[];
extern "C" NPCTypeInfo* g_pNpcTypeInfo_165E4B850;
extern "C" void SetArrivalMode_140E8F860(BaseNPC*, int);
extern "C" void ApplyActivity_140EC7720(BaseNPC*, void*);
extern "C" void CalcAbsOrigin_140D00790(u8*);

using EntityName::Matches_140CE36B0;

static FORCEINLINE bool StrEq(const char* a, const char* b)
{
    if (a == b)
        return true;
    if (!a || !b)
        return false;
    return Matches_140CE36B0(b, a);
}

}

// @decomp va=0x140e99e90 symbol=SetPathPointGoal_140E99E90 status=cleaned name=SetPathPointGoal subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetPathPointGoal_140E99E90(BaseNPC* self, u8* pathPoint)
{
    const char* name = *reinterpret_cast<const char**>(pathPoint + 0x78);
    s32 activity;
    s32 mode;
    if (StrEq(name, "path_search_point"))
    {
        self->searchPoint = true;
        activity = 0x111;
        mode = 2;
    }
    else if (StrEq(name, "path_patrol_point"))
    {
        activity = 0x0b;
        mode = 1;
    }
    else
    {
        return;
    }

    SetArrivalMode_140E8F860(self, mode);
    s32 act = self->vtbl->GetActivity(self, 0x49);
    u8* entry = g_activityTable_165C4EF30 + static_cast<s64>(act) * 0xb8;
    if (entry)
        ApplyActivity_140EC7720(self, entry);

    if (g_pNpcTypeInfo_165E4B850[self->typeIdx5b40].allowMoveOverride != 0)
    {
        u8 mt = self->moveType308;
        if (static_cast<u8>(mt - 4) <= 1)
            activity = 0x39;
    }

    if (static_cast<u8>(*reinterpret_cast<u32*>(pathPoint + 0x230) >> 11) & 1)
        CalcAbsOrigin_140D00790(pathPoint);

    GoalSpec spec;
    const Vector* pos = reinterpret_cast<const Vector*>(pathPoint + 0x450);
    spec.pos.x = pos->x;
    spec.pos.y = pos->y;
    spec.pos.z = pos->z;
    spec.flags = -1;
    spec.field18 = -1;
    spec.field20 = -1.0f;
    spec.mask28 = g_goalDefaultMask_141323818;
    spec.type = 3;
    spec.activity = activity;
    spec.field1c = -1.0f;
    spec.field24 = 1;

    if (self->nav5c28->vtbl->SetGoal(self->nav5c28, &spec, 0))
        self->hasPathGoal = true;
}
