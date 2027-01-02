#include <intrin.h>
// @decomp-ltcg
#include "game/client/c_movie.h"

using namespace ClientMovie;

extern "C" bool OpenMovie_140751E80(int x, int y, int height, int width,
    const char* file, const char* caption, const char* sound, int mode, int option,
    float delay, bool looping, bool centered, int, bool skip, bool background);

extern "C" void BuildVideoMediaPath_140752100(const char*, char*);

static DECOMP_NOINLINE bool OpenMoviePath_1407522C0(const char* path, const char* caption, int x, int y, int width, int height,
    const char* sound, int mode, int option, float delay, bool looping, bool centered,
    int screenWidth, bool skip, bool background)
{
    char file[260];
    BuildVideoMediaPath_140752100(path, file);
    if (!width)
    {
        int ignored;
        Call<0x1a8, void>(Surface_14D40B3B0, &screenWidth, &ignored);
        width = screenWidth;
    }
    int tall = height;
    if (!tall)
    {
        int screenHeight;
        Call<0x1a8, void>(Surface_14D40B3B0, &height, &screenHeight);
        tall = screenHeight;
    }
    return OpenMovie_140751E80(x, y, width, tall, file, caption, sound, mode, option,
                                delay, looping, centered, 0, skip, background);
}

static DECOMP_NOINLINE s64 V_atoi64_14047C560(const char* text)
{
    s64 sign;
    if (*text == '-')
    {
        sign = -1;
        ++text;
    }
    else
        sign = 1;
    u64 value = 0;
    if (text[0] == '0' && (text[1] == 'x' || text[1] == 'X'))
    {
        text += 2;
        for (;;)
        {
            s64 c = *text++;
            if (c >= '0' && c <= '9')
                value = (value << 4) + c - '0';
            else if (c >= 'a' && c <= 'f')
                value = (value << 4) + c - 'a' + 10;
            else if (c >= 'A' && c <= 'F')
                value = (value << 4) + c - 'A' + 10;
            else
                return sign * value;
        }
    }
    if (text[0] == 39)
        return sign * text[1];
    for (;;)
    {
        s64 c = *text++;
        if (c < '0' || c > '9')
            return sign * value;
        value = value * 10 + c - '0';
    }
}

struct VideoCommand
{
    int reserved;
    int count;
    byte pad[0x408];
    const char* argv[64];

    FORCEINLINE const char* Arg(int i) const
    {
        return i >= count ? "" : argv[i];
    }
};

// @decomp va=0x140753570 symbol=PlayBackgroundVideoCommand_140753570 status=cleaned name=PlayBackgroundVideoCommand subsys=client_entities
extern "C" DECOMP_NOINLINE void PlayBackgroundVideoCommand_140753570(const VideoCommand* args)
{
    if (args->count < 2)
        return;
    s64 width = V_atoi64_14047C560(args->Arg(2));
    s64 height = V_atoi64_14047C560(args->Arg(3));
    OpenMoviePath_1407522C0(args->Arg(1), nullptr, 0, 0, int(width), int(height), "", 1, 0, 0.0f, false, false, 0, false, true);
}

// @decomp va=0x140753780 symbol=PlayVideoCommand_140753780 status=cleaned name=PlayVideoCommand subsys=client_entities
extern "C" DECOMP_NOINLINE void PlayVideoCommand_140753780(const VideoCommand* args)
{
    if (args->count < 2)
        return;
    s64 width = V_atoi64_14047C560(args->Arg(2));
    s64 height = V_atoi64_14047C560(args->Arg(3));
    OpenMoviePath_1407522C0(args->Arg(1), nullptr, 0, 0, int(width), int(height), "", 0, 0, 0.0f, false, false, 0, false, false);
}

extern "C" void Warning_1408DDB70(const char*, ...);

// @decomp va=0x1407528d0 symbol=PlayVideo_1407528D0 status=cleaned name=PlayVideo subsys=client_entities
extern "C" DECOMP_NOINLINE void PlayVideo_1407528D0(const char* path, int x, int y, int width, int height, const char* audio, int context, bool skip, bool loop, bool background)
{
    if (s64(strlen(audio)) > 64)
    {
        Warning_1408DDB70("PlayVideo externalAudioFilename exceeds max length of %d characters\n", 64);
        return;
    }
    if (context < 1 || context > 2)
    {
        Warning_1408DDB70("PlayVideo invalid VideoPanelContext: should be between 1 and %d\n", 2);
        return;
    }
    OpenMoviePath_1407522C0(path, nullptr, x, y, width, height, audio, 0, context, 0.0f, loop, false, 0, skip, background);
}

// Callers that position a movie can supply a delay and request centering.
extern "C" __declspec(dllexport) DECOMP_NOINLINE bool PlayPositionedMovie(const char* path, const char* caption, int x, int y, int width, int height,
    const char* audio, int mode, int context, float delay, bool loop, bool centered, bool skip, bool background)
{
    return OpenMoviePath_1407522C0(path, caption, x, y, width, height, audio, mode, context,
                                  delay, loop, centered, 0, skip, background);
}

extern "C" Object* Scaler_14D40B3A8;
static DECOMP_NOINLINE bool OpenPinnedMovie_1407523F0(const char* path, const char* caption, unsigned pin, int x, int y, int width, int height,
    const char* audio, int mode, int context, float delay, bool loop, int screenWidth, int screenHeight, bool skip, bool background)
{
    width = Call<0x58, int>(Scaler_14D40B3A8, width);
    height = Call<0x58, int>(Scaler_14D40B3A8, height);
    if (pin == 1 || pin == 3 || pin == 4 || pin == 5 || pin == 6 || pin == 8)
    {
        Call<0x1a8, void>(Surface_14D40B3B0, &screenWidth, &screenHeight);
        x = Call<0x58, int>(Scaler_14D40B3A8, x);
        if (pin == 1 || pin == 3 || pin == 5)
            x = screenWidth - width - x;
        else
            x += screenWidth / 2 - width / 2;
    }
    else
        x = Call<0x58, int>(Scaler_14D40B3A8, x);
    if (pin == 2 || pin == 3 || pin == 5 || pin == 6 || pin == 7 || pin == 8)
    {
        Call<0x1a8, void>(Surface_14D40B3B0, &screenWidth, &screenHeight);
        y = Call<0x58, int>(Scaler_14D40B3A8, y);
        if (pin == 2 || pin == 3 || pin == 6)
            y = screenHeight - height - y;
        else
            y += screenHeight / 2 - height / 2;
    }
    else
        y = Call<0x58, int>(Scaler_14D40B3A8, y);
    return OpenMoviePath_1407522C0(path, caption, x, y, width, height, audio, mode, context, delay, loop, false, 0, skip, background);
}

// @decomp va=0x1407529b0 symbol=PlayVideo_ValidateB_1407529B0 status=cleaned name=PlayPinnedVideo subsys=client_entities
extern "C" DECOMP_NOINLINE void PlayVideo_ValidateB_1407529B0(const char* path, unsigned pin, int x, int y, int width, int height,
    const char* audio, int context, bool skip, bool loop, bool background)
{
    if (s64(strlen(audio)) > 64)
    {
        Warning_1408DDB70("PlayVideo externalAudioFilename exceeds max length of %d characters\n", 64);
        return;
    }
    if (pin <= 8)
    {
        if (context < 1 || context > 2)
        {
            Warning_1408DDB70("PlayVideo invalid VideoPanelContext: should be between 1 and %d\n", 2);
            return;
        }
        OpenPinnedMovie_1407523F0(path, nullptr, pin, x, y, width, height, audio, 0, context, _mm_cvtss_f32(_mm_setzero_ps()), loop, 0, 0, skip, background);
    }
    else
    {
        Warning_1408DDB70("PlayVideo invalid Pin Position: should be between 0 and %d\n", 8);
        return;
    }
}

// @decomp va=0x140753640 symbol=PlayPinnedVideoCommand_140753640 status=cleaned name=PlayPinnedVideoCommand subsys=client_entities
extern "C" DECOMP_NOINLINE void PlayPinnedVideoCommand_140753640(const VideoCommand* args)
{
    if (args->count < 2)
        return;
    unsigned pin = unsigned(V_atoi64_14047C560(args->Arg(2)));
    if (pin >= 9)
        pin = 0;
    s64 x = V_atoi64_14047C560(args->Arg(3));
    s64 y = V_atoi64_14047C560(args->Arg(4));
    s64 width = V_atoi64_14047C560(args->Arg(5));
    s64 height = V_atoi64_14047C560(args->Arg(6));
    OpenPinnedMovie_1407523F0(args->Arg(1), nullptr, pin, int(x), int(y), int(width), int(height), "", 1, 0, 0.0f, false, 0, 0, false, true);
}
