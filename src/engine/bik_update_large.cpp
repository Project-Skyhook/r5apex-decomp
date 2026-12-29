// Source Engine: CBik::Update advances frame/time state for a referenced movie entry.

#include "tier0/platform.h"
// @decomp-flags /fp:precise
#include <intrin.h>

struct Movie
{
    byte pad[0x1b8];
    volatile long refs;
    float time;
};

struct Clock
{
    struct VTable
    {
        void *pad[122];
        float (*GetTime)(Clock *);
    } *vtable;
};

extern Clock *g_Clock_14B37C3C0;
struct MovieEntry
{
    Movie *movie;
    u64 links;
};

struct VideoSystem
{
    void *vtable;
    MovieEntry *entries;
};

struct Context
{
    struct VTable
    {
        void *reserved;
        void (*Release)(Context *);
    } *vtable;
};

struct VideoSurface
{
    struct VTable
    {
        void *reserved[126];
        Context *(*GetContext)(VideoSurface *);
    } *vtable;
};

struct CommandBuffer
{
    void *pad;
    byte *base;
    unsigned position;
};

struct FrameCommand
{
    void (*update)(Movie *);
    Movie *movie;
};

extern VideoSurface *g_Surface_14D40B378;
extern int (*g_IsQueued_14C1DF2F8)();
extern CommandBuffer *(*g_Reserve_14C1DF318)(void (*)(), int, int);
extern void (*g_Commit_14C1DF328)(int);
extern "C" void RunCommand_1402A0370();
extern "C" void Update_1402ADF40(Movie *);
extern "C" bool Finished_1402ADE70(Movie *);
extern "C" void Sync_1402ADA10(Movie *);

// @decomp va=0x1402b1950 symbol=CBik_Update_1402B1950 status=cleaned name=CBik::Update subsys=engine_core
extern "C" DECOMP_NOINLINE bool CBik_Update_1402B1950(VideoSystem *self, u16 index)
{
    if (index == 0xffff)
        return false;

    Movie *movie = self->entries[index].movie;
    if (Finished_1402ADE70(movie))
        return false;

    _InterlockedIncrement(&movie->refs);
    float time = g_Clock_14B37C3C0->vtable->GetTime(g_Clock_14B37C3C0);
    if (time != movie->time)
    {
        movie->time = time;
        Sync_1402ADA10(movie);
    }

    Context *context = g_Surface_14D40B378->vtable->GetContext(g_Surface_14D40B378);
    if (g_IsQueued_14C1DF2F8())
    {
        auto *buffer = g_Reserve_14C1DF318(RunCommand_1402A0370, sizeof(FrameCommand), 7);
        auto *command = reinterpret_cast<FrameCommand *>(buffer->base + buffer->position);
        command->update = Update_1402ADF40;
        command->movie = movie;
        g_Commit_14C1DF328(sizeof(FrameCommand));
    }
    else
    {
        Update_1402ADF40(movie);
        if (Finished_1402ADE70(movie))
        {
            if (context)
                context->vtable->Release(context);
            return false;
        }
    }

    if (context)
        context->vtable->Release(context);
    return true;
}
