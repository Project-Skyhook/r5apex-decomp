// Source Engine: CEngineClient::CopyView copies the active render view rectangle via material context.

#include "tier0/platform.h"

namespace
{
struct Rect
{
    int x, y, width, height;
};
struct Context
{
    struct Methods
    {
        void* first;
        void (*release)(Context*);
        void* pad[129];
        void (*copy)(Context*, Rect*, Rect*, void*, int, int);
    }* methods;
};
struct ScopedContext
{
    Context* context;
    ScopedContext(Context* p) : context(p) {}
    ~ScopedContext()
    {
        context->methods->release(context);
    }
    Context* operator->() const { return context; }
    operator Context*() const { return context; }
};
struct MaterialSystem
{
    struct Methods
    {
        void* pad[126];
        Context* (*acquire)(MaterialSystem*);
    }* methods;
};
struct Listener
{
    struct Methods
    {
        void* pad[310];
        void (*update)(Listener*, Rect*, void*);
    }* methods;
};
struct List
{
    u8 pad[0x378];
    Listener** listeners;
    u8 reserved[0x10];
    int count;
};
struct Client
{
    struct Methods
    {
        void* pad[39];
        bool (*ready)(Client*);
    }* methods;
    u8 pad[0x3b0];
    List* list;
};
}

extern "C" MaterialSystem* g_render_14D40B320;
extern "C" void* g_texture_14B37C3C8;
extern "C" Client* g_client_14B37B898;

// @decomp va=0x140205170 symbol=EngineClient_CopyView status=cleaned name=CEngineClient::CopyView subsys=engine_core
extern "C" DECOMP_NOINLINE void EngineClient_CopyView(void*, int, int offset, int width, int height)
{
    if (g_client_14B37B898 && g_client_14B37B898->methods->ready(g_client_14B37B898))
    {
        ScopedContext context = g_render_14D40B320->methods->acquire(g_render_14D40B320);
        Rect source = {offset, offset, width, height};
        Rect destination = {0, 0, 128, 96};
        context->methods->copy(context, &source, &destination, g_texture_14B37C3C8, 16, 512);
        List* list = g_client_14B37B898->list;
        void* texture = g_texture_14B37C3C8;
        for (int i = 0; i < list->count; ++i)
        {
            Listener* listener = list->listeners[i];
            listener->methods->update(listener, &source, texture);
        }
    }
}
