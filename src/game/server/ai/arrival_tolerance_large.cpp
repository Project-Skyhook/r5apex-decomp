// Server AI path arrival tolerance setter.
// @decomp-flags /fp:precise
namespace AIApproach
{
struct NPC;
struct Behavior { char pad[0xa4]; float goalRadius; int pad2; float tolerance; };
extern __declspec(noalias) bool GetBehavior_140D10580(NPC*, Behavior**);
extern const char* GetDebugName_140B61E30(NPC*);
extern void Error_1408DDB70(const char*, ...);
}
using namespace AIApproach;

// @decomp va=0x140ebe2a0 symbol=AI_SetArrivalTolerance_140EBE2A0 status=cleaned name=AI_SetArrivalTolerance subsys=ai_and_nav
extern "C" __declspec(noinline) void AI_SetArrivalTolerance_140EBE2A0(NPC* self, float tolerance)
{
    Behavior* behavior;
    if (!GetBehavior_140D10580(self, &behavior))
    {
        Error_1408DDB70("AI '%s' does not support assault behavior\n", GetDebugName_140B61E30(self));
        return;
    }
    if (tolerance != 0.0f)
        tolerance = 4.0f > tolerance ? 4.0f : tolerance;
    if (tolerance > behavior->goalRadius)
    {
        Error_1408DDB70("AI '%s' can't be given an arrival tolerance(%f) that is greater than their goal radius(%f)",
                        GetDebugName_140B61E30(self), tolerance, behavior->goalRadius);
        return;
    }
    behavior->tolerance = tolerance;
}
