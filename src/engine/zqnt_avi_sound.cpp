// Engine AVI: appends movie audio streams and maps AVI error codes.
#include "tier0/platform.h"
#include <string.h>
struct AviClip
{
    bool active;
    byte pad[55];
    void *audio;
    byte pad2[20];
    int samples;
    byte pad3[80];
};

struct AviSystem
{
    byte pad[16];
    AviClip *clips;
};

extern "C" __declspec(dllimport) long AVIStreamWrite(void *, long, long, void *, long, unsigned long, long *, long *);

// @decomp va=0x1402abf80 symbol=CAvi_AppendMovieSound_1402ABF80 status=cleaned name=CAvi::AppendMovieSound subsys=engine_core
extern "C" DECOMP_NOINLINE void CAvi_AppendMovieSound_1402ABF80(AviSystem *self, u16 index, void *data, size_t size)
{
    if (index == 0xffff)
        return;

    AviClip &clip = self->clips[index];
    if (!clip.active)
        return;

    int samples = size / 2;
    long result = AVIStreamWrite(clip.audio, clip.samples, samples, data, size, 0, nullptr, nullptr);
    if (result)
    {
        clip.active = false;
        const char *message = "unknown avi result code";
        switch (result)
        {
        case long(0x80040154): message = "REGDB_E_CLASSNOTREG: file type not recognised"; break;
        case long(0x80044065): message = "AVIERR_UNSUPPORTED: compression is not supported for this type of data"; break;
        case long(0x80044066): message = "AVIERR_BADFORMAT: corrupt file or unrecognized format"; break;
        case long(0x80044067): message = "AVIERR_MEMORY: insufficient memory"; break;
        case long(0x8004406d): message = "AVIERR_FILEREAD: disk error while reading file"; break;
        case long(0x8004406f): message = "AVIERR_FILEOPEN: disk error while opening file"; break;
        case long(0x80044072): message = "AVIERR_READONLY: file is read-only"; break;
        case long(0x80044071): message = "AVIERR_NOCOMPRESSOR: a suitable compressor could not be found"; break;
        case long(0x80044068): message = "AVIERR_INTERNAL: internal error"; break;
        case long(0x80044069): message = "AVIERR_BADFLAGS"; break;
        case long(0x8004406a): message = "AVIERR_BADPARAM"; break;
        case long(0x8004406b): message = "AVIERR_BADSIZE"; break;
        case long(0x8004406c): message = "AVIERR_BADHANDLE"; break;
        case long(0x8004406e): message = "AVIERR_FILEWRITE: disk error while writing file"; break;
        case long(0x80044070): message = "AVIERR_COMPRESSOR"; break;
        case long(0x80044073): message = "AVIERR_READONLY"; break;
        case long(0x80044074): message = "AVIERR_BUFFERTOOSMALL"; break;
        case long(0x80044075): message = "AVIERR_CANTCOMPRESS"; break;
        case long(0x800440c6): message = "AVIERR_USERABORT"; break;
        case long(0x800440c7): message = "AVIERR_ERROR"; break;
        case long(0x0): message = "AVIERR_OK"; break;
        }
        char error[512];
        unsigned length = unsigned(strlen(message));
        if (length + 1 > sizeof(error))
            length = sizeof(error) - 1;
        strncpy(error, message, length);
        error[length] = 0;
    }
    else
        clip.samples += samples;
}
