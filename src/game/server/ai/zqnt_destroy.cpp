// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
struct List
{
    void* data;
    long long capacity, growth;
    int count;

    __forceinline void Purge()
    {
        if (growth >= 0)
        {
            if (data)
            {
                if (!g_MemAlloc_14D40B538)
                    g_MemAlloc_14D40B538 = CreateAllocator_140462930();
                g_MemAlloc_14D40B538->methods->Free(g_MemAlloc_14D40B538, data);
                data = nullptr;
            }
            capacity = 0;
        }
    }

    __forceinline void Destroy()
    {
        count = 0;
        Purge();
        Purge();
    }

    __forceinline void PurgeOwned()
    {
        if (growth >= 0)
        {
            void* storage = data;
            if (storage)
            {
                if (!g_MemAlloc_14D40B538)
                {
                    g_MemAlloc_14D40B538 = CreateAllocator_140462930();
                    storage = data;
                }
                g_MemAlloc_14D40B538->methods->Free(g_MemAlloc_14D40B538, storage);
                data = nullptr;
            }
            capacity = 0;
        }
    }

    __forceinline void DestroyOwned()
    {
        count = 0;
        PurgeOwned();
        PurgeOwned();
    }
};
struct Component
{
    struct Methods
    {
        void* pad;
        void (*Destroy)(Component*, int);
    }* methods;
};
__forceinline void Release(Component* p)
{
    if (p)
        p->methods->Destroy(p, 1);
}
struct Output { byte data[40]; };
struct ScriptObject { unsigned type; unsigned pad; void* value; };
struct NPC
{
    void* methods;
    byte pad[0x5900 - 8];
    void* lastWeapon;
    byte pad2[0x5960 - 0x5908];
    void* methods2;
    void* methods3;
    byte pad3[7];
    bool spottable;
    byte pad4[0x5a10 - 0x5978];
    List behaviors;
    byte pad5[0x5b18 - 0x5a30];
    void* schedule;
    byte pad6[0x5b48 - 0x5b20];
    Component* senses;
    byte pad7[0x5ba8 - 0x5b50];
    List squadEnemyQueue;
    byte pad8[0x5c08 - 0x5bc8];
    List unreachable;
    Component* navigator;
    Component* localNavigator;
    Component* pathfinder;
    Component* moveProbe;
    Component* motor;
    byte pad9[0x5cc0 - 0x5c50];
    ScriptObject script;
    Component* enemies;
    byte pad10[0x5db0 - 0x5cd8];
    struct Squad* squad;
    byte pad11[0x5e08 - 0x5db8];
    Component* tactics;
    byte pad12[0x5e20 - 0x5e10];
    void** regulatorMethods;
    byte pad13[0x5fe0 - 0x5e28];
    Output OnDamaged;
    Output OnFoundEnemy;
    Output OnSeeEnemy;
    Output OnCantSeeEnemy;
    Output OnNoticePotentialEnemy;
    Output OnGainEnemyLOS;
    Output OnLostEnemyLOS;
    Output OnLostEnemy;
    Output OnFoundPlayer;
    Output OnLostPlayerLOS;
    Output OnLostPlayer;
    Output OnHearPlayer;
    Output OnHearCombat;
    Output OnSleep;
    Output OnWake;
    Output OnStateChange;
    Output OnFailedToPath;
    Output OnEnterGoalRadius;
    Output OnFinishedAssault;
    Output OnSawCorpse;
    Output OnGiveWeapon;
    Output OnTakeWeapon;
    Output OnSpecialAttack;
    Output OnScheduleChange;
    Output OnSyncedMeleeBegin;
    List queuedOutput;
    byte pad14[0x6610 - 0x63e8];
    void* lockMethods;
    byte pad15[8];
    byte lock[40];
};
struct VM { byte pad[0x60]; byte* shared; };
struct ScriptSystem { void* methods; VM* vm; };
struct Node { NPC* npc; long long prev, next; };
struct Manager
{
    byte lock[0x48];
    NPC** items;
    byte pad[16];
    int count;

    __forceinline int Find(NPC* npc) const
    {
        for (int i = 0; i < count; ++i)
            if (items[i] == npc)
                return i;
        return -1;
    }
};
extern "C" void* g_NPC_1415983F8[];
extern "C" void* g_Interface_141592788[];
extern "C" void* g_Sink_141596DB8[];
extern "C" void* g_Lock_1413AA328[];
extern "C" void* g_Regulator_141510548[];
extern "C" void* g_Character_14150EED8[];
struct SpottableList { Node* data; unsigned long long capacity; long long grow, first, last, free, count, used, highest; };
extern "C" SpottableList g_Spottables_1423A2A50;

extern "C" Manager g_Manager_165789460;
extern "C" ScriptSystem* g_Script_14D4EA680;
extern "C" void ReleaseScript_140B34440(void*, ScriptObject*);
extern "C" void DestroyOutput_140D0D0C0(Output*);
extern "C" void ClearInventory_140CD4580(NPC*);
extern "C" void DestroyCharacter_140CC5120(NPC*);
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" __declspec(dllimport) void DeleteCriticalSection(void*);

static DECOMP_NOINLINE void Unlink_140D29920(SpottableList*, long long index)
{
    if (static_cast<unsigned long long>(index) >= g_Spottables_1423A2A50.capacity || index > g_Spottables_1423A2A50.highest)
        return;
    Node& node = g_Spottables_1423A2A50.data[index];
    if (node.prev == index)
        return;
    if (node.prev != -1)
        g_Spottables_1423A2A50.data[node.prev].next = node.next;
    else
        g_Spottables_1423A2A50.first = node.next;
    if (node.next != -1)
        g_Spottables_1423A2A50.data[node.next].prev = node.prev;
    else
        g_Spottables_1423A2A50.last = node.prev;
    node.prev = node.next = index;
    --g_Spottables_1423A2A50.count;
}
}

// @decomp va=0x140eb8230 symbol=DestroyBaseNPC_140EB8230 status=cleaned name=DestroyBaseNPC subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void DestroyBaseNPC_140EB8230(NPC* npc)
{
    npc->methods = g_NPC_1415983F8;
    npc->methods2 = g_Interface_141592788;
    npc->methods3 = g_Sink_141596DB8;
    if (npc->spottable)
    {
        long long index = g_Spottables_1423A2A50.first;
        while (index != -1 && g_Spottables_1423A2A50.data[index].npc != npc)
            index = g_Spottables_1423A2A50.data[index].next;
        if (index != -1)
        {
            Unlink_140D29920(&g_Spottables_1423A2A50, index);
            u64 wordOffset;
            _addcarry_u64(0, index * (sizeof(Node) / sizeof(u64)), 0, &wordOffset);
            u64 head;
            _addcarry_u64(0, g_Spottables_1423A2A50.free, 0, &head);
            u64 addr;
            _addcarry_u64(0, reinterpret_cast<u64>(g_Spottables_1423A2A50.data), 0, &addr);
            reinterpret_cast<Node*>(addr + wordOffset * sizeof(u64))->next = head;
            g_Spottables_1423A2A50.free = index;
        }
    }
    Manager& manager = g_Manager_165789460;
    EnterCriticalSection(manager.lock);
    int i = manager.Find(npc);
    if (i != -1 && manager.count > 0)
    {
        if (i != manager.count - 1)
            manager.items[i] = manager.items[manager.count - 1];
        --manager.count;
    }
    LeaveCriticalSection(manager.lock);
    if (npc->script.type & 0x8000000)
        ReleaseScript_140B34440(g_Script_14D4EA680->vm->shared + 0x4050, &npc->script);
    npc->script.value = nullptr;
    npc->script.type = 0x1000001;
    _ReadWriteBarrier();
    Release(npc->enemies);
    Release(npc->pathfinder);
    Release(npc->navigator);
    Release(npc->motor);
    Release(npc->localNavigator);
    Release(npc->moveProbe);
    Release(npc->senses);
    Release(npc->tactics);
    npc->lockMethods = g_Lock_1413AA328;
    DeleteCriticalSection(npc->lock);
    npc->queuedOutput.Destroy();
    DestroyOutput_140D0D0C0(&npc->OnSyncedMeleeBegin);
    DestroyOutput_140D0D0C0(&npc->OnScheduleChange);
    DestroyOutput_140D0D0C0(&npc->OnSpecialAttack);
    DestroyOutput_140D0D0C0(&npc->OnTakeWeapon);
    DestroyOutput_140D0D0C0(&npc->OnGiveWeapon);
    DestroyOutput_140D0D0C0(&npc->OnSawCorpse);
    DestroyOutput_140D0D0C0(&npc->OnFinishedAssault);
    DestroyOutput_140D0D0C0(&npc->OnEnterGoalRadius);
    DestroyOutput_140D0D0C0(&npc->OnFailedToPath);
    DestroyOutput_140D0D0C0(&npc->OnStateChange);
    DestroyOutput_140D0D0C0(&npc->OnWake);
    DestroyOutput_140D0D0C0(&npc->OnSleep);
    DestroyOutput_140D0D0C0(&npc->OnHearCombat);
    DestroyOutput_140D0D0C0(&npc->OnHearPlayer);
    DestroyOutput_140D0D0C0(&npc->OnLostPlayer);
    DestroyOutput_140D0D0C0(&npc->OnLostPlayerLOS);
    DestroyOutput_140D0D0C0(&npc->OnFoundPlayer);
    DestroyOutput_140D0D0C0(&npc->OnLostEnemy);
    DestroyOutput_140D0D0C0(&npc->OnLostEnemyLOS);
    DestroyOutput_140D0D0C0(&npc->OnGainEnemyLOS);
    DestroyOutput_140D0D0C0(&npc->OnNoticePotentialEnemy);
    DestroyOutput_140D0D0C0(&npc->OnCantSeeEnemy);
    DestroyOutput_140D0D0C0(&npc->OnSeeEnemy);
    DestroyOutput_140D0D0C0(&npc->OnFoundEnemy);
    DestroyOutput_140D0D0C0(&npc->OnDamaged);
    npc->regulatorMethods = g_Regulator_141510548;
    _ReadWriteBarrier();
    npc->squad = nullptr;
    npc->unreachable.DestroyOwned();
    npc->squadEnemyQueue.Destroy();
    npc->schedule = nullptr;
    npc->behaviors.Destroy();
    npc->methods = g_Character_14150EED8;
    ClearInventory_140CD4580(npc);
    npc->lastWeapon = nullptr;
    DestroyCharacter_140CC5120(npc);
}
