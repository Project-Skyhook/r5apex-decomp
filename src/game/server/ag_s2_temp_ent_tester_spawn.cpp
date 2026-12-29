// CTempEntTester::Spawn: locates the first registered temp-ent matching m_szPrefix or removes itself.
#include "tier0/platform.h"

namespace TempEntTesterSpawn
{
struct GlobalVars
{
    byte pad00[0x10];
    float curtime;
};

struct TempEnt
{
    byte pad00[0x08];
    const char* m_pszName; // +0x08
    TempEnt* m_pNext;      // +0x10
};

struct Tester
{
    byte pad00[0x40];
    byte m_Edict[0xad0];   // +0x40
    TempEnt* m_pCurrent;   // +0xb10
    byte padB18[0x04];
    char m_szPrefix[1];    // +0xb1c
};

extern "C" TempEnt* g_pTempEntList_14D4EBF00;
extern "C" GlobalVars* g_pGlobals_14D4EC368;
extern "C" void BasePrecache_140B59DB0(Tester* self, u32 flags);
extern "C" void Strncpy_1411BD6D0(char* dst, const char* src, size_t n);
extern "C" char* Strlwr_1411C1878(char* s);
extern "C" char* Strstr_14119E548(const char* hay, const char* needle);
extern "C" void UTIL_Remove_140E37010(void* ent);
extern "C" void SetNextThink_140B5CEC0(Tester* self, float time, const char* ctx);
} // namespace TempEntTesterSpawn

// @decomp va=0x140d469e0 symbol=CTempEntTester_Spawn_140D469E0 status=cleaned name=CTempEntTester::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTempEntTester_Spawn_140D469E0(TempEntTesterSpawn::Tester* self)
{
    using namespace TempEntTesterSpawn;
    BasePrecache_140B59DB0(self, 0x20);

    TempEnt* te = g_pTempEntList_14D4EBF00;
    self->m_pCurrent = te;
    while (te)
    {
        char buf[0x80];
        const char* name = te->m_pszName ? te->m_pszName : "Unnamed";
        Strncpy_1411BD6D0(buf, name, sizeof(buf));
        buf[sizeof(buf) - 1] = 0;
        Strlwr_1411C1878(buf);
        if (Strstr_14119E548(buf, self->m_szPrefix))
            break;
        te = self->m_pCurrent->m_pNext;
        self->m_pCurrent = te;
    }

    if (!self->m_pCurrent)
    {
        UTIL_Remove_140E37010(self->m_Edict);
        return;
    }

    SetNextThink_140B5CEC0(self, g_pGlobals_14D4EC368->curtime, nullptr);
}
