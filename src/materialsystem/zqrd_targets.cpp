#include <intrin.h>
#include <string.h>
#include <stddef.h>
#include "tier0/platform.h"

namespace
{
struct Texture
{
    struct Methods
    {
        void* slots[43];
        s16 (*GetDepth)(Texture*, int);
        void* pad[2];
        void (*GetHandles)(Texture*, u32, s16*, s16*);
    }* methods;
};

struct Frame
{
    Texture* targets[8];
    Texture* outputs[8];
    Texture* depth;
    s16 overrideHandle;
    int x, y, w, h, flags;
};
struct Viewport { float x, y, width, height, minDepth, maxDepth; };
struct RenderContext
{
    byte pad[88];
    Frame* frames;
    byte reserved[16];
    int count;
    byte rest[56];
    Viewport viewport;
};
struct Entry
{
    byte pad[32];
    void* view;
    byte reserved[42];
    u16 count;
    byte tail[4];
};
struct Binding
{
    s16* handles;
    u32 targetCount;
    s16 depth;
    void** views;
    u32 viewCount, first;
    int flags, x, y, w, h;
};
extern "C" Entry** g_TexturePages_167200588;
extern "C" s16 g_TextureBase_141322F68;
extern "C" void SetTargets_140413C20(Binding*, Viewport*);
}

// @decomp va=0x1403d3320 symbol=ApplyTargets_1403D3320 status=cleaned name=ApplyTargets subsys=rendering
extern "C" DECOMP_NOINLINE void ApplyTargets_1403D3320(RenderContext* context)
{
    Frame* __restrict frame=&context->frames[context->count-1];
    s16 handles[8]={-1,-2,-2,-2,-2,-2,-2,-2};
    s16 outputs[8]={-2,-2,-2,-2,-2,-2,-2,-2};
    s16 depth=-1;
    u32 numTargets=0;
    for (u32 i=0; i<8; ++i)
    {
        if (Texture* texture=frame->targets[i])
        {
            s16 z;
            texture->methods->GetHandles(texture,i,&handles[i],&z);
            if (!i)
                depth=z;
            if (handles[i]!=-2)
                numTargets=i+1;
        }
    }
    u32 numViews=0, first=0, next=0;
    for (u32 i=0; i<8; ++i)
    {
        if (Texture* texture=frame->outputs[i])
        {
            texture->methods->GetHandles(texture,i,&outputs[next++],nullptr);
            ++numViews;
            first=first?first:i;
        }
    }
    if (frame->depth)
        depth=frame->depth->methods->GetDepth(frame->depth,0);
    if (frame->overrideHandle)
        depth=frame->overrideHandle;
    if (handles[0]==-1 && numTargets<1)
        numTargets=1;
    void* views[8];
    for (u32 i=0; i<numViews; ++i)
    {
        u64 index=u32(outputs[i]-g_TextureBase_141322F68);
        // Keep the page index independent of the slot multiplication.
        u64 top=index;
        _addcarry_u64(0,0,top,&top);
        u64 id=index&127;
        u64 high=top>>7;
        u64 off=id*sizeof(Entry);
        auto* page=g_TexturePages_167200588[high];
        void** view=reinterpret_cast<void**>(reinterpret_cast<byte*>(page)+(off+offsetof(Entry,view)));
        if (*reinterpret_cast<u16*>(reinterpret_cast<byte*>(page)+off+offsetof(Entry,count)))
            view=static_cast<void**>(*view);
        views[i]=*view;
    }
    Binding binding;
    memset(&binding,0,sizeof(binding));
    binding.handles=handles;
    binding.flags=frame->flags;
    binding.x=frame->x;
    binding.y=frame->y;
    binding.w=frame->w;
    binding.h=frame->h;
    binding.views=views;
    binding.targetCount=numTargets;
    binding.depth=depth;
    binding.first=first;
    binding.viewCount=numViews;
    SetTargets_140413C20(&binding,&context->viewport);
}
