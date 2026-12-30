#include "tier0/platform.h"
#include <intrin.h>

namespace ServerQueue
{
struct Task { char pad[0x10]; void* data; };
struct List
{
    // Processing a task may replace the backing array.
    Task** volatile items;
    char pad[0x10];
    int count;
};
struct Manager
{
    struct Methods
    {
        void* pad[53];
        void (*Finish)(Manager*);
        List* (*GetTasks)(Manager*);
        bool (*HasPending)(Manager*, int);
        void (*SetPending)(Manager*, int, bool);
    };
    Methods* methods;
};
struct Service
{
    struct Methods
    {
        void* pad[23];
        void (*SetEnabled)(Service*, bool);
        void* gap[5];
        bool (*IsEnabled)(Service*);
    };
    Methods* methods;
    void Enable(bool state) { methods->SetEnabled(this, state); }
    bool Enabled() { return methods->IsEnabled(this); }
};
extern Manager* g_Manager_14D40B328;
extern Service* g_First_1634F13D8;
extern Service* g_Second_14D4EC378;
extern Service* g_Third_14D4EC398;
extern bool g_Processing_14D4E6F1B;
extern void Process_140E51C10(void*);
}
using namespace ServerQueue;

// @decomp va=0x140d58ce0 size=444 symbol=ProcessServerQueue status=cleaned name=CServerGameDLL::vfunc_50 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ProcessServerQueue(void*)
{
    if (g_Manager_14D40B328->methods->HasPending(g_Manager_14D40B328, 1) &&
        g_Manager_14D40B328->methods->GetTasks(g_Manager_14D40B328)->count > 0)
    {
        Service* a = g_First_1634F13D8;
        Service* b = g_Second_14D4EC378;
        Service* c = g_Third_14D4EC398;
        bool first = a->Enabled();
        bool second = b->Enabled();
        bool third = c->Enabled();
        a->Enable(false);
        b->Enable(false);
        c->Enable(false);
        List* tasks = g_Manager_14D40B328->methods->GetTasks(g_Manager_14D40B328);
        int i = 0;
        bool processing = g_Processing_14D4E6F1B;
        _ReadWriteBarrier();
        static_cast<volatile bool&>(g_Processing_14D4E6F1B) = true;
        for (; i < tasks->count; ++i)
        {
            Process_140E51C10(tasks->items[i]->data);
        }
        g_Processing_14D4E6F1B = processing;
        a->Enable(first);
        b->Enable(second);
        c->Enable(third);
        g_Manager_14D40B328->methods->SetPending(g_Manager_14D40B328, 1, false);
    }
    g_Manager_14D40B328->methods->Finish(g_Manager_14D40B328);
}
