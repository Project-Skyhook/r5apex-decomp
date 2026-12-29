// Server AI follow behavior goal position computation.
// @decomp-remove-flags /GT
// @decomp-flags /GA
namespace AIFollowGoal
{
struct Vector { float x, y, z; };
struct Goal
{
    char pad[0x230];
    unsigned flags;
    char pad2[0x450 - 0x234];
    Vector pos;
    char pad3[0xb24 - 0x45c];
    short type;
};
struct NPC { char pad[0x5e88]; Goal* goal; };
struct Behavior { void* table; NPC* owner; };
extern Vector invalid_141F06DE0;
extern void CalcOrigin_140D00790(Goal*);
}
using namespace AIFollowGoal;

// @decomp va=0x140ee3d20 symbol=AI_FollowGoalPosition_140EE3D20 status=cleaned name=AI_FollowGoalPosition subsys=ai_and_nav
extern "C" __declspec(noinline) const Vector& AI_FollowGoalPosition_140EE3D20(Behavior* self)
{
    static Vector invalid = invalid_141F06DE0;
    Goal* goal = self->owner->goal;
    if (goal && goal->type == 900)
    {
        if (static_cast<unsigned char>(goal->flags >> 11) & 1)
            CalcOrigin_140D00790(goal);
        return goal->pos;
    }
    return invalid;
}
