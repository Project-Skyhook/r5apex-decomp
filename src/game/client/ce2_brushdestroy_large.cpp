#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: DestroyBrush.
// ---------------------------------------------------------------------------

namespace BrushCleanup
{
struct Allocator
{
    struct Functions
    {
        void *pad[5];
        void (*Free)(Allocator*, void*);
    } *vt;
};
static Allocator *g_Allocator_14D40B538;
extern "C" Allocator *Create_140462930();

struct Storage
{
    void *data;
    s64 capacity, growth;
    FORCEINLINE void Purge()
    {
        if (growth < 0)
            return;
        if (data)
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = Create_140462930();
            g_Allocator_14D40B538->vt->Free(g_Allocator_14D40B538, data);
            data = nullptr;
        }
        capacity = 0;
    }
};

struct List
{
    Storage memory;
    int count;

    FORCEINLINE void Destroy()
    {
        count = 0;
        memory.Purge();
        memory.Purge();
    }
};

struct Entity
{
    void *slots[6];
    byte pad[0xa00 - 48];
    int index;
    List lists[3];
};
struct Dependent
{
    byte pad[0xac0];
    int first, second;
    Entity *brush;
};
struct Registry
{
    Dependent **items;
    byte pad[16];
    int count;
};

struct Manager
{
    struct Functions
    {
        void *pad;
        void (*Register)(Manager*, int, Entity*);
        void *pad2[46];
        void (*SetHandle)(Manager*, int, Entity*);
    } *vt;
};

extern "C"
{
    extern Manager *g_BrushManager_14D412788;
    extern Manager *g_ModelManager_14D415040;
    extern Registry g_First_16447CA40, g_Second_16447CA10;
    extern byte g_Base_1413D0650[], g_Render_1413DBD80[], g_Network_1413EA1D0[];
    extern byte g_Think_1413EA2B0[], g_Interface_1413DD5A0[];
    void Unregister_1405E2870(int, Entity*);
    void Unregister_1406CA360(int, Entity*);
    void Unregister_1406441A0(int, Entity*);
    void DestroyBase_140616890(Entity*);
}

// @decomp va=0x14063b880 symbol=DestroyBrush_14063B880 status=cleaned name=DestroyBrush subsys=client_entities
extern "C" void DestroyBrush_14063B880(Entity *self)
{
    self->slots[0] = g_Base_1413D0650;
    self->slots[2] = g_Render_1413DBD80;
    self->slots[3] = g_Network_1413EA1D0;
    self->slots[4] = g_Think_1413EA2B0;
    self->slots[5] = g_Interface_1413DD5A0;
    if (self->index != -1)
    {
        g_BrushManager_14D412788->vt->Register(g_BrushManager_14D412788, self->index, nullptr);
        g_ModelManager_14D415040->vt->SetHandle(g_ModelManager_14D415040, self->index, nullptr);
        int index = self->index;
        s64 count = g_First_16447CA40.count;
        if (count > 0)
        {
            s64 i = 0;
            do
            {
                Dependent *item = g_First_16447CA40.items[i];
                if (item->first == index)
                    item->brush = nullptr;
            } while (++i < count);
        }
        index = self->index;
        count = g_Second_16447CA10.count;
        if (count > 0)
        {
            s64 i = 0;
            do
            {
                Dependent *item = g_Second_16447CA10.items[i];
                if (item->second && item->second == index)
                    item->brush = nullptr;
            } while (++i < count);
        }
        Unregister_1405E2870(self->index, self);
        Unregister_1406CA360(self->index, self);
        Unregister_1406441A0(self->index, self);
    }
    self->lists[2].Destroy();
    self->lists[1].Destroy();
    self->lists[0].Destroy();
    DestroyBase_140616890(self);
}
}
