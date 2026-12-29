// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Node { u16 left, right, parent, tag; int key; };
struct Table
{
    void* reserved;
    Node* nodes;
    byte pad[16];
    u16 root;
    byte pad2[14];
    bool insensitive;
    u16 hash;
    const char* search;
};

union Lock { struct { volatile long lock, thread; }; s64 state; };
struct Dictionary
{
    byte reserved[0x20];
    Table table;
    byte reserved2[0x20];
    Lock mutex;
};
struct Manager { byte pad[0x100]; Dictionary* dictionary; };
struct Names
{
    struct Methods
    {
        void* reserved[4];
        int (*Count)(Names*);
        void* reserved2[5];
        const char* (*Get)(Names*, int);
    }* methods;
};
extern "C" {
extern Manager* g_ParticleManager_14D4E6D68;
extern Names* g_Names_14D414768;
void* GetPrecachedDef_140B1AFC0(void*, int);
void ScriptError_1408DDB70(const char*, ...);
__declspec(dllimport) unsigned long GetCurrentThreadId();
void WaitForLock_1404630A0(volatile long*);
void* GetDefinition_140B1C8A0(Dictionary*, u16);
u16 HashFold_140472550(const char*);
u16 Hash_140472500(const char*);
bool Less_14047FF00(Table*, const int*, const int*);
Node* RBTree_Links_140481fc0(Table*, u16);
}

// Callee stub for the particle creation path.
static DECOMP_NOINLINE void* CreateParticle_140735060(void*, void* def, void* params, int, int index)
{
    return index < 0 ? def : params;
}
}

extern "C" __declspec(dllexport) void* KeepCreateParticle(void* def, void* params, int index)
{
    return CreateParticle_140735060(nullptr, def, params, 0, index);
}

// @decomp va=0x140735300 symbol=CreatePrecachedParticle_140735300 status=cleaned name=CreatePrecachedParticle subsys=client_entities
extern "C" DECOMP_NOINLINE void* CreatePrecachedParticle_140735300(void* self, int id, void* params, int flags, int index)
{
    void* def = GetPrecachedDef_140B1AFC0(self, id);
    if (!def)
    {
        const char* name = id < g_Names_14D414768->methods->Count(g_Names_14D414768)
            ? g_Names_14D414768->methods->Get(g_Names_14D414768, id) : "";
        const char* error = "error";
        ScriptError_1408DDB70("Attempted to create unknown particle system type \"%s\"!\n", !*name ? error : name);

        // Look up the fallback effect under the dictionary lock.
        Dictionary* dict = g_ParticleManager_14D4E6D68->dictionary;
        auto* mutex = &dict->mutex;
        if (!(mutex->lock & 0x10000) && !_InterlockedCompareExchange(&mutex->lock, 0x10000, 0))
            mutex->thread = GetCurrentThreadId();
        else
            WaitForLock_1404630A0(&mutex->lock);

        Table& table = dict->table;
        table.search = error;
        static_cast<volatile Table&>(table).hash = table.insensitive ? HashFold_140472550(error) : Hash_140472500(error);
        u16 entry = static_cast<volatile Table&>(table).root;
        index = -1;
        while (entry != 0xffff)
        {
            Node& node = table.nodes[entry];
            if (Less_14047FF00(&table, &index, &node.key))
                entry = RBTree_Links_140481fc0(&table, entry)->left;
            else if (Less_14047FF00(&table, &node.key, &index))
                entry = RBTree_Links_140481fc0(&table, entry)->right;
            else
                break;
        }
        table.search = nullptr;
        table.hash = 0;
        mutex->state = 0;
        def = entry == 0xffff ? nullptr : GetDefinition_140B1C8A0(dict, entry);
    }
    return CreateParticle_140735060(self, def, params, flags, -1);
}
