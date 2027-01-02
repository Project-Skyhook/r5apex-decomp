// @decomp-ltcg
#include "game/client/c_movie.h"

using namespace ClientMovie;

static DECOMP_NOINLINE bool OpenMovie_140751E80(int x, int y, int height, int width,
    const char* file, const char* caption, const char* sound, int mode, int option,
    float delay, bool looping, bool centered, int, bool skip, bool background)
{
    return ClientMovie::Open(x, y, height, width, file, caption, sound, mode, option,
                             delay, looping, centered, 0, skip, background);
}

extern "C" void BuildVideoMediaPath_140752100(const char*, char*);

// @decomp va=0x1407522c0 symbol=OpenMoviePath_1407522C0 status=cleaned name=OpenMoviePath subsys=client_entities
extern "C" DECOMP_NOINLINE bool OpenMoviePath_1407522C0(const char* path, const char* caption, int x, int y, int width, int height,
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


namespace
{
struct CCommand
{
    u32 reserved;
    s32 argc;
    u8 pad08[0x08];
    char argBuffer[0x400];
    const char* argv[64];

    FORCEINLINE const char* Arg(s32 index) const
    {
        if (index < 0 || index >= argc)
            return "";
        return argv[index];
    }

    FORCEINLINE const char* ArgS() const
    {
        return argc ? argBuffer : "";
    }
};

extern "C" const char* StrStr_14119E548(const char*, const char*);
}

template<bool Background>
static FORCEINLINE void PlayVideoCommand(const CCommand* args)
{
    if (args->argc < 2)
        return;
    const char* extra = StrStr_14119E548(args->ArgS(), args->Arg(2));
    char path[260];
    BuildVideoMediaPath_140752100(args->Arg(1), path);
    int screenWidth, ignoredHeight, ignoredWidth, height;
    Call<0x1a8, void>(Surface_14D40B3B0, &screenWidth, &ignoredHeight);
    const int width = screenWidth;
    Call<0x1a8, void>(Surface_14D40B3B0, &ignoredWidth, &height);
    OpenMovie_140751E80(0, 0, width, height, path, extra, "", Background ? 1 : 0, 0, 0.0f, false, false, 0, false, Background);
}

// @decomp va=0x1407539b0 symbol=Cmd_PlayVideoMode1_1407539B0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void Cmd_PlayVideoMode1_1407539B0(const CCommand* args)
{
    PlayVideoCommand<true>(args);
}

// @decomp va=0x140753ad0 symbol=Cmd_PlayVideoMode0_140753AD0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void Cmd_PlayVideoMode0_140753AD0(const CCommand* args)
{
    PlayVideoCommand<false>(args);
}
