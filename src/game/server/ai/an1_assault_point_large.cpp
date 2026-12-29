// Server AI init assault behavior and get assault point.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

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
