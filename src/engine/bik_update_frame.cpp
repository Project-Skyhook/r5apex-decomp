// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
#include <cstddef>

namespace MoviePlayback
{
struct Lock { u64 opaque[5]; };
extern "C" __declspec(dllimport) void EnterCriticalSection(Lock*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(Lock*);

struct Guard
{
    Lock* lock;
    explicit Guard(Lock& section) : lock(&section) { EnterCriticalSection(lock); }
    ~Guard() { LeaveCriticalSection(lock); }
};

struct Stream
{
    u32 width, height, frames, frame, lastFrame;
};
struct Realtime
{
    u32 frame, rate, rateDivisor;
    u32 statistics[11];
};
struct Plane
{
    struct Methods
    {
        void* reserved[17];
        void (*Update)(Plane*, void*, int, int);
    }* methods;
};
struct Movie
{
    byte pad[16];
    Plane* planes[4];
    Stream* stream;
    byte pad38[168];
    u32 readIndex, writeIndex;
    double started, paused;
    bool timed, active, reserved, stopped, upload;
    byte padFD[107];
    Lock playback, state;
    volatile long pending;
};
static_assert(sizeof(Realtime) == 56, "Bink timing statistics");
static_assert(offsetof(Movie, playback) == 360 && offsetof(Movie, state) == 400, "Movie locks");
static_assert(offsetof(Movie, pending) == 440, "Movie update counter");

extern "C" __declspec(dllimport) void BinkGetRealtime(Stream*, Realtime*, u32);
extern "C" __declspec(dllimport) int BinkDoFrame(Stream*);
extern "C" __declspec(dllimport) void BinkNextFrame(Stream*);
extern "C" __declspec(dllimport) int BinkWait(Stream*);
extern "C" __declspec(dllimport) int BinkShouldSkip(Stream*);
extern "C" double Plat_FloatTime_140466C00();
extern "C" bool Finished_1402ADE70(Movie*);
extern "C" void SyncFrame_1402ADED0(Movie*);

static FORCEINLINE void ResetClock(Movie* movie)
{
    movie->started = Plat_FloatTime_140466C00();
    movie->paused = 0;
}

static FORCEINLINE void CaptureFrame(Movie* movie)
{
    Guard playback(movie->playback);
    Guard state(movie->state);
    movie->writeIndex = movie->stream->frame;
}

static FORCEINLINE bool IsFinished(Movie* movie)
{
    Guard state(movie->state);
    return movie->stopped || (movie->writeIndex == movie->readIndex && !movie->active);
}

// @decomp va=0x1402adf40 symbol=UpdateMovieFrame_1402ADF40 status=cleaned name=CBikMaterial::UpdateFrame subsys=engine_core
extern "C" DECOMP_NOINLINE void UpdateMovieFrame_1402ADF40(Movie* movie)
{
    Guard guard(movie->playback);
    _InterlockedDecrement(&movie->pending);
    if (movie->timed)
    {
        Realtime info = {};
        BinkGetRealtime(movie->stream, &info, 1);
        if (movie->stream->lastFrame > movie->stream->frame)
        {
            BinkDoFrame(movie->stream);
            ResetClock(movie);
        }
        else
        {
            double rate = double(info.rate) / info.rateDivisor;
            u32 target = u32(s64((Plat_FloatTime_140466C00() - movie->started) * rate));
            if (info.frame > target)
                return;
            // A skipped frame can wrap the movie and restart its clock.
            Stream* stream = movie->stream;
            if (info.frame < target)
            {
                BinkDoFrame(stream);
                SyncFrame_1402ADED0(movie);
                if (Finished_1402ADE70(movie))
                    return;
                BinkNextFrame(movie->stream);
                if (movie->stream->lastFrame > movie->stream->frame)
                    ResetClock(movie);
                stream = movie->stream;
            }
            BinkDoFrame(stream);
        }
    }
    else
    {
        if (BinkWait(movie->stream))
            return;
        BinkDoFrame(movie->stream);
        while (BinkShouldSkip(movie->stream))
        {
            CaptureFrame(movie);
            if (IsFinished(movie))
                break;
            BinkNextFrame(movie->stream);
            BinkDoFrame(movie->stream);
        }
    }
    if (movie->upload)
    {
        movie->planes[0]->methods->Update(movie->planes[0], nullptr, 0, 0);
        movie->planes[1]->methods->Update(movie->planes[1], nullptr, 0, 0);
        movie->planes[2]->methods->Update(movie->planes[2], nullptr, 0, 0);
        movie->planes[3]->methods->Update(movie->planes[3], nullptr, 0, 0);
    }
    SyncFrame_1402ADED0(movie);
    if (!Finished_1402ADE70(movie))
    {
        BinkNextFrame(movie->stream);
        SyncFrame_1402ADED0(movie);
    }
}
}
