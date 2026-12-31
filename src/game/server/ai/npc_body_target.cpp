#include "tier0/pointer_bits.h"
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "mathlib/vector.h"

namespace
{
struct NPC
{
    struct Methods
    {
        void* slots[168];
        Vector* (*WorldSpaceCenter)(NPC*, Vector*);
    }* methods;
    byte pad[0x230 - 8];
    unsigned flags;
    byte pad2[0x450 - 0x234];
    Vector origin;
};
struct Random
{
    struct Methods
    {
        void* slots[2];
        float (*RandomFloat)(Random*, float, float);
    }* methods;
};
extern "C" Random g_Random_14241D000;
extern "C" void CalcAbsolutePosition_140D00790(NPC*);
extern "C" Vector* NpcEyePosition_140E9B940(NPC*, Vector*);
}

// @decomp va=0x140ea3970 symbol=BodyTarget_140EA3970 status=cleaned name=BodyTarget subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* BodyTarget_140EA3970(NPC* npc, Vector* out, bool noisy)
{
    if (static_cast<byte>(npc->flags >> 11) & 1)
        CalcAbsolutePosition_140D00790(npc);
    Vector center, base;
    Vector offset = npc->methods->WorldSpaceCenter(npc, &center)->Sub(npc->origin);
    Vector low = npc->methods->WorldSpaceCenter(npc, &base)->Sub(offset.Scale(0.25f));
    NpcEyePosition_140E9B940(PointerOps::ThroughCarry(npc), &center);
    Vector delta = center.Sub(low);
    if (noisy)
    {
        float a = g_Random_14241D000.methods->RandomFloat(&g_Random_14241D000, 0.0f, 0.5f);
        float b = g_Random_14241D000.methods->RandomFloat(&g_Random_14241D000, 0.0f, 0.5f);
        out->x = low.x + delta.x * a + delta.x * b;
        out->y = low.y + delta.y * a + delta.y * b;
        out->z = low.z + delta.z * a + delta.z * b;
    }
    else
    {
        out->x = low.x + delta.x * 0.5f;
        out->y = low.y + delta.y * 0.5f;
        out->z = low.z + delta.z * 0.5f;
    }
    return out;
}
