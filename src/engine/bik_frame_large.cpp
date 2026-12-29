// Source Engine: Sets the active playback frame for a Bink video slot.
#include "tier0/platform.h"
#include <string.h>

struct Movie;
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
    void (*set)(Movie *, unsigned);
    Movie *movie;
    union
    {
        u64 data;
        unsigned frame;
    };
};

extern VideoSurface *g_Surface_14D40B378;
extern int (*g_IsQueued_14C1DF2F8)();
extern CommandBuffer *(*g_Reserve_14C1DF318)(void (*)(), int, int);
extern void (*g_Commit_14C1DF328)(int);
extern "C" void RunCommand_140223ED0();
extern "C" void SetFrame_1402AED50(Movie *, unsigned);

// @decomp va=0x1402b2010 symbol=CBik_SetFrame_1402B2010 status=cleaned name=CBik::vfunc_54 subsys=engine_core
extern "C" DECOMP_NOINLINE void CBik_SetFrame_1402B2010(VideoSystem *self, u16 index, float value)
{
    if (index == 0xffff)
        return;

    Movie *movie = self->entries[index].movie;
    unsigned frame = unsigned(value) + 1;
    Context *context = g_Surface_14D40B378->vtable->GetContext(g_Surface_14D40B378);
    if (g_IsQueued_14C1DF2F8())
    {
        auto *buffer = g_Reserve_14C1DF318(RunCommand_140223ED0, sizeof(FrameCommand), 7);
        auto *command = reinterpret_cast<FrameCommand *>(buffer->base + buffer->position);
        memset(&command->data, 0, sizeof(command->data));
        command->set = SetFrame_1402AED50;
        command->movie = movie;
        command->frame = frame;
        g_Commit_14C1DF328(sizeof(FrameCommand));
    }
    else
        SetFrame_1402AED50(movie, frame);

    if (context)
        context->vtable->Release(context);
}
