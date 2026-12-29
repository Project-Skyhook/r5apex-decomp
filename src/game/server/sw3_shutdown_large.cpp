// Server CServerGameDLL helper: shutdown server state.
#include <string.h>
namespace ServerShutdown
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
    void Purge()
    {
        size = 0;
        if (growth >= 0)
        {
            if (memory)
            {
                if (!g_Allocator_14D40B538)
                    g_Allocator_14D40B538 = GetAllocator_140462930();
                g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, memory);
                memory = nullptr;
            }
            capacity = 0;
        }
    }
};
struct Registry
{
    struct Methods { void* pad[10]; void (*Remove)(Registry*, void*); };
    Methods* methods;
    void Remove(void* item) { methods->Remove(this, item); }
};
struct System
{
    struct Methods { void* pad[11]; void (*Shutdown)(System*); };
    Methods* methods;
};
struct Listener
{
    struct Methods { void* pad[11]; void (*Remove)(Listener*, int); };
    Methods* methods;
};
extern unsigned char g_State_165E58260[0x252320];
extern Registry g_Registry_1423948C0;
extern char g_Item_1427B7930, g_Item_1427B05B0, g_Item_1427B69E8;
extern char g_Item_142391228, g_Item_142392EE0, g_Item_14238E340;
extern void* g_First_1657895E0;
extern void* g_Second_1657895A0;
extern List g_FirstList_1657892E8;
extern List g_SecondList_165789410;
extern int g_Generation_141724334;
extern List g_Objects_142371A98;
extern void* g_Context_14D4EC358;
extern System* g_System_14D40B3C0;
extern Listener* g_Listener_14D40B348;
extern bool g_Attached_14D40BB0A;
extern int g_Id_14171C19C;
extern void Release_1401B4DE0(void*);
extern void Cleanup_1403CC5E0(void*);
}
using namespace ServerShutdown;

// @decomp va=0x140d55a20 symbol=ShutdownServerState status=cleaned name=CServerGameDLL::vfunc_10 subsys=server_and_world
extern "C" void ShutdownServerState(void*)
{
    memset(g_State_165E58260, 0, sizeof(g_State_165E58260));
    g_Registry_1423948C0.Remove(&g_Item_1427B7930);
    g_Registry_1423948C0.Remove(&g_Item_1427B05B0);
    g_Registry_1423948C0.Remove(&g_Item_1427B69E8);
    g_Registry_1423948C0.Remove(&g_Item_142391228);
    g_Registry_1423948C0.Remove(&g_Item_142392EE0);
    g_Registry_1423948C0.Remove(&g_Item_14238E340);
    Release_1401B4DE0(g_First_1657895E0);
    g_FirstList_1657892E8.Purge();
    ++g_Generation_141724334;
    Release_1401B4DE0(g_Second_1657895A0);
    g_SecondList_165789410.Purge();
    for (int i = g_Objects_142371A98.size - 1; i >= 0; --i)
        Cleanup_1403CC5E0(static_cast<void**>(g_Objects_142371A98.memory)[i]);
    if (g_Context_14D4EC358)
        g_System_14D40B3C0->methods->Shutdown(g_System_14D40B3C0);
    if (g_Listener_14D40B348 && g_Attached_14D40BB0A)
    {
        g_Listener_14D40B348->methods->Remove(g_Listener_14D40B348, g_Id_14171C19C);
        g_Id_14171C19C = -1;
        g_Attached_14D40BB0A = false;
    }
}
