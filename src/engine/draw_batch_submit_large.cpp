// Source Engine: Submits a batched draw range list through the engine draw context.
#include "tier0/platform.h"
#include <intrin.h>

struct DrawRange
{
    byte pad[12];
    unsigned first, last;
    unsigned start, end;
    unsigned flags;
};

struct DrawData
{
    byte data[32];
};

struct DrawInstance
{
    byte data[208];
};

struct DrawBatch
{
    DrawRange ranges[1024];
    DrawData data[2048];
    unsigned count;
    bool active;
    DrawInstance *instances;
    unsigned *indices;
    unsigned capacity;
};

struct DrawContext
{
    struct VTable
    {
        void *reserved;
        void (*Release)(DrawContext *);
        void *pad[111];
        void (*SetMode)(DrawContext *, bool);
        void *pad2[67];
        void (*Submit)(DrawContext *, unsigned, DrawInstance *, unsigned, DrawData *, unsigned);
    } *vtable;
};

struct DrawSystem
{
    struct VTable
    {
        void *pad[126];
        DrawContext *(*GetContext)(DrawSystem *);
    } *vtable;
};

extern DrawSystem *g_DrawSystem_14D40B320;

struct DrawGuard
{
    DrawContext *context;
    ~DrawGuard()
    {
        if (context)
            context->vtable->Release(context);
    }
};

// @decomp va=0x140293d90 symbol=SubmitDrawBatch_140293D90 status=cleaned name=SubmitDrawBatch subsys=engine_core
extern "C" DECOMP_NOINLINE void SubmitDrawBatch_140293D90(DrawBatch *batch)
{
    DrawContext *context = g_DrawSystem_14D40B320->vtable->GetContext(g_DrawSystem_14D40B320);
    DrawGuard guard = { context };
    DrawInstance *instances = batch->instances;
    unsigned count = batch->count;
    for (unsigned i = 0; i < count; ++i)
    {
        DrawRange &range = batch->ranges[i];
        guard.context->vtable->Submit(guard.context, range.end - range.start, instances + range.start,
            range.last - range.first, batch->data + range.first, range.flags);
    }
}
