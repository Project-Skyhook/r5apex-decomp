// Source Engine: Seeks a Bink movie instance to the requested frame index.
#include "tier0/platform.h"
#include <windows.h>

struct MovieLockGuard
{
    CRITICAL_SECTION *lock;
    MovieLockGuard(CRITICAL_SECTION *p) : lock(p) { EnterCriticalSection(lock); }
    ~MovieLockGuard() { LeaveCriticalSection(lock); }
};

struct MovieTexture
{
    struct VTable
    {
        void *pad[17];
        void (*Download)(MovieTexture *, void *, int, int);
    } *vtable;
};

struct Bink
{
    byte pad[16];
    unsigned frame;
};

struct Movie
{
    byte pad[16];
    MovieTexture *textures[4];
    Bink *bink;
    byte pad2[0x130];
    CRITICAL_SECTION lock;
};

extern "C" __declspec(dllimport) void BinkGoto(Bink *, unsigned, unsigned);
extern "C" void Refresh_1402ADED0(Movie *);

// @decomp va=0x1402aed50 symbol=Movie_SetFrame_1402AED50 status=cleaned name=Movie_SetFrame subsys=engine_core
extern "C" DECOMP_NOINLINE void Movie_SetFrame_1402AED50(Movie *movie, unsigned frame)
{
    MovieLockGuard guard(&movie->lock);
    if (movie->bink->frame != frame)
    {
        BinkGoto(movie->bink, frame, 0);
        movie->textures[0]->vtable->Download(movie->textures[0], nullptr, 0, 0);
        movie->textures[1]->vtable->Download(movie->textures[1], nullptr, 0, 0);
        movie->textures[2]->vtable->Download(movie->textures[2], nullptr, 0, 0);
        movie->textures[3]->vtable->Download(movie->textures[3], nullptr, 0, 0);
    }
    Refresh_1402ADED0(movie);
}
