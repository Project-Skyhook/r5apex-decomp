// @decomp-flags /volatile:iso
#include <string.h>
namespace LevelShutdown
{
struct Allocator
{
    struct Methods { void* pad[5]; void (*Free)(Allocator*, void*); };
    Methods* methods;
};
extern Allocator* g_Allocator_14D40B538;
extern Allocator* GetAllocator_140462930();
struct List
{
    void* memory;
    __int64 capacity, growth;
    int size;
};
struct Buffer
{
    struct Owner { void* data; void (*Free)(Owner*, void*); };
    void* data;
    volatile __int64 size, unused;
    Owner* owner;
    void Reset()
    {
        if (data)
            owner->Free(owner, data);
        data = nullptr;
        size = 0;
    }
};
struct Entry { char pad[24]; unsigned short* flags; };
struct Manager { char pad[8]; int count; };
struct Globals { char pad[0x80]; Manager* manager; };
extern List g_Objects_142371A98;
extern void* g_Context_14D4ECC58;
extern void* g_Data_14D4E6F38;
extern char g_State_1427BCBE8[128], g_Owner_1427BCBB8;
extern bool g_Active_14D4ECC60, g_Loaded_168590DFA, g_Started_14D4E6FB8;
extern bool g_Processing_14D4E6F1B, g_Ready_14D40B3F9;
extern int g_Count_16950CFB8;
extern Buffer g_First_165D2CB40, g_Second_165D2CB60;
extern Entry g_Entries_142393940[2];
extern Globals* gpGlobals_14D4EC368;
extern void PreShutdown_14084BCE0(void*);
extern void Shutdown_140EFC2B0();
extern void Clear_140D36F60();
extern void Release_140D0DAC0();
extern void PostShutdown_1403CC638(void*);
extern void Cleanup_140D8EF70();
extern void Reset_140E5BC70(void*);
extern void Flush_14033F420(int);
extern void ResetManager_14033A620(Manager*);
}
using namespace LevelShutdown;

// @decomp va=0x140d585a0 symbol=ShutdownServerLevel status=cleaned name=CServerGameDLL::vfunc_8 subsys=server_and_world
extern "C" void ShutdownServerLevel(void*)
{
    for (int i = g_Objects_142371A98.size - 1; i >= 0; --i)
        PreShutdown_14084BCE0(static_cast<void**>(g_Objects_142371A98.memory)[i]);
    Shutdown_140EFC2B0();
    g_Context_14D4ECC58 = nullptr;
    Clear_140D36F60();
    Release_140D0DAC0();
    for (int i = g_Objects_142371A98.size - 1; i >= 0; --i)
        PostShutdown_1403CC638(static_cast<void**>(g_Objects_142371A98.memory)[i]);
    void* data = g_Data_14D4E6F38;
    if (data)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = GetAllocator_140462930();
        g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, data);
        g_Data_14D4E6F38 = nullptr;
    }
    Cleanup_140D8EF70();
    memset(g_State_1427BCBE8, 0, sizeof(g_State_1427BCBE8));
    Reset_140E5BC70(&g_Owner_1427BCBB8);
    if (g_Active_14D4ECC60)
    {
        g_First_165D2CB40.Reset();
        g_Second_165D2CB60.Reset();
    }
    g_Active_14D4ECC60 = false;
    g_Loaded_168590DFA = false;
    g_Count_16950CFB8 = 0;
    g_Started_14D4E6FB8 = false;
    for (Entry& entry : g_Entries_142393940)
        *entry.flags = 0;
    g_Processing_14D4E6F1B = false;
    Flush_14033F420(1);
    g_Ready_14D40B3F9 = false;
    Manager* manager = gpGlobals_14D4EC368->manager;
    if (manager && manager->count > 0)
        ResetManager_14033A620(manager);
}
