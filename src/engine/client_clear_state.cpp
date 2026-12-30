#include <intrin.h>
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace
{
struct Interface
{
    void** methods;
};

template <size_t Slot, typename Return, typename... Args>
__forceinline Return Call(Interface* instance, Args... args)
{
    return reinterpret_cast<Return (*)(Interface*, Args...)>(instance->methods[Slot / 8])(instance, args...);
}

struct WorldInfo
{
    byte reserved[0x140];
    void* parent;
};

extern "C" Interface* g_ClientInterface_14D40B378;
extern "C" int g_ClientFlag_16073ACE8;
extern "C" Interface* g_ClientResources_14B37C800[6];
extern "C" Interface g_ClientControl_141744E70;
extern "C" byte g_ClientControlFlag_14B37C9A0;
extern "C" Interface* g_UpdateScope_14B37C3C0;
extern "C" WorldInfo* g_WorldInfo_141740D50;
extern "C" Interface g_LevelNameSource_14173B210;
extern "C" float g_ClientTransform_160697BB0[4][4];
extern "C" void* volatile g_ClientObject_14B37C978;
extern "C" volatile byte g_ClientObjectFlag_14B37D968;
extern "C" byte g_ClientPending_14182E618[];
extern "C" byte g_ClientScratch_16073A2C0[0xa00];
extern "C" int g_ClientSequence_14B37BD20;
extern "C" void* g_WorldState_14182EA78;
extern "C" WorldInfo* g_PendingWorld_14182EAC0;
extern "C" int g_WorldChangeCount_14182EAB8;
extern "C" void* g_WorldParent_141740D58;
extern "C" byte g_ResetFlag_14B37CA38;
extern "C" Interface g_ResetListener_14180A090;
extern "C" void ResetClientPanels_1402C4560();
extern "C" void StartGameState_140233D50();
extern "C" const char* FindLast_14119EA10(const char*, int);
extern "C" char* FindFirst_14119E744(char*, int);
extern "C" char* CopyClientName_1411BD6D0(char*, const char*, size_t);
extern "C" void ClearStore_1402C2F20(void*);
extern "C" void* ClearClientScratch_14119FFD0(void*, int, size_t);
extern "C" void Host_DisconnectCleanup(int);
extern "C" void CM_FreeMap(int);
extern "C" void NotifyAllLevelAssetsLoaded(int);
}

// @decomp va=0x1402be4c0 symbol=CL_ClearState status=cleaned name=CL_ClearState subsys=network
extern "C" DECOMP_NOINLINE void CL_ClearState()
{
    Call<0x450, void>(g_ClientInterface_14D40B378);
    g_ClientFlag_16073ACE8 = 0;
    ResetClientPanels_1402C4560();
    auto* resource = g_ClientResources_14B37C800;
    size_t remaining = 6;
    do
    {
        if (*resource)
        {
            Call<0x68, void>(*resource);
            *resource = nullptr;
        }
        ++resource;
    } while (--remaining);

    auto* control = g_ClientControl_141744E70.methods;
    g_ClientControlFlag_14B37C9A0 = 0;
    reinterpret_cast<void (*)(Interface*)>(control[5])(&g_ClientControl_141744E70);
    StartGameState_140233D50();

    auto* scope = g_UpdateScope_14B37C3C0;
    if (scope)
    {
        if (auto* world = g_WorldInfo_141740D50)
        {
            const char* name = Call<0x20, const char*>(&g_LevelNameSource_14173B210, world);
            auto* last = FindLast_14119EA10(name, '\\');
            const auto* slash = FindLast_14119EA10(name, '/');
            if (slash > last)
                last = slash;
            if (last)
                ++last;
            else
                last = name;
            char shortName[256];
            CopyClientName_1411BD6D0(shortName, last, sizeof(shortName));
            shortName[sizeof(shortName) - 1] = '\0';
            auto* dot = FindFirst_14119E744(shortName, '.');
            scope = g_UpdateScope_14B37C3C0;
            if (dot)
                *dot = '\0';
        }
        Call<0x58, void>(scope);
    }

    _ReadWriteBarrier();
    _mm_storeu_ps(g_ClientTransform_160697BB0[0], _mm_setr_ps(1, 0, 0, 0));
    _mm_storeu_ps(g_ClientTransform_160697BB0[1], _mm_setr_ps(0, 1, 0, 0));
    _mm_storeu_ps(g_ClientTransform_160697BB0[2], _mm_setr_ps(0, 0, 1, 0));
    _mm_storeu_ps(g_ClientTransform_160697BB0[3], _mm_setr_ps(0, 0, 0, 1));
    g_ClientObject_14B37C978 = nullptr;
    g_ClientObjectFlag_14B37D968 = 0;
    ClearStore_1402C2F20(g_ClientPending_14182E618);
    ClearClientScratch_14119FFD0(g_ClientScratch_16073A2C0, 0, sizeof(g_ClientScratch_16073A2C0));

    g_ClientSequence_14B37BD20 = 0;
    if (g_WorldState_14182EA78 && g_PendingWorld_14182EAC0)
    {
        auto* next = g_PendingWorld_14182EAC0;
        g_WorldChangeCount_14182EAB8 += 8;
        if (!g_WorldInfo_141740D50)
        {
            g_WorldInfo_141740D50 = next;
            g_WorldParent_141740D58 = next->parent;
        }
    }

    auto* client = g_ClientInterface_14D40B378;
    g_ResetFlag_14B37CA38 = 0;
    auto* reset = Call<0x3f0, Interface*>(client);
    // Preserve the interface through the level shutdown calls.
    auto* receiver = reinterpret_cast<Interface*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(reset))));

    reinterpret_cast<void (*)(Interface*, int, int)>(reset->methods[2])(receiver, 0, 0xffff);
    Host_DisconnectCleanup(0);
    CM_FreeMap(0);
    NotifyAllLevelAssetsLoaded(0);
    Call<0x48, void>(&g_ResetListener_14180A090);
    Call<8, void>(receiver);
}
