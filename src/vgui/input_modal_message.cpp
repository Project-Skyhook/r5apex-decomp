#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Panel
{
    struct Methods
    {
        void* pad00[48];
        bool (*Contains)(Panel*, void*);
    }* methods;
};
struct Context
{
    byte pad00[0x500];
    Panel* panel;
    byte pad508[0x28];
    void* capture;
    byte tail[160];
    int activeIndex; // Used only in the embedded context.
};
struct Input
{
    byte header[0x368];
    Context fallback;
    Context* contexts;

    FORCEINLINE Context* Current()
    {
        int index = fallback.activeIndex;
        return index == -1 ? &fallback : &contexts[index];
    }
};
static_assert(sizeof(Context) == 0x5e0, "Input context stride");
struct Queue
{
    struct Methods
    {
        void* pad00[23];
        void (*Post)(Queue*, Panel*, void*, int, float);
        void (*Flush)(Queue*);
    }* methods;
};
struct Pool
{
    struct Methods
    {
        void* pad00[2];
        void (*Free)(Pool*, void*);
    }* methods;
};
extern "C" Queue g_Queue_1641E5740;
extern "C" Pool g_Pool_141F105C0;
extern "C" void Input_UpdateFocus_14051C2C0(Input*);
extern "C" bool InModalTree_14051D8A0(Input*, Panel*);
extern "C" void Destroy_140473210(void*);
}

// @decomp va=0x14051fc50 symbol=Input_DispatchModalMessage status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool Input_DispatchModalMessage(Input* input, void* message)
{
    Input_UpdateFocus_14051C2C0(input);
    Context* context = input->Current();
    Panel* panel = context->panel;
    if (panel)
    {
        auto* capture = input->Current()->capture;
        if ((!capture || panel->methods->Contains(panel, capture)) && InModalTree_14051D8A0(input, panel))
        {
            auto* queue = &g_Queue_1641E5740;
            queue->methods->Post(queue, context->panel, message, 0, 0.0f);
            queue->methods->Flush(queue);
            return true;
        }
    }
    if (message)
    {
        Destroy_140473210(message);
        g_Pool_141F105C0.methods->Free(&g_Pool_141F105C0, message);
    }
    return false;
}
