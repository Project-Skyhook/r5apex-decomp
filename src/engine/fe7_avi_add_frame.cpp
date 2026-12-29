#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"
#include <string.h>

struct AVIStreamInfo
{
    u8 active;
    u8 pad_01[3];
    int width;
    int height;
    u8 pad_0c[0x3c];
    void* pAviStream;       // +0x48
    int frameCount;         // +0x50
    u8 pad_54[4];
    void* hdc;              // +0x58
    void* hBitmap;          // +0x60
    u8 pad_68[0x30];
    const void* bmi;        // +0x98
};

struct DIBSectionData
{
    u8 pad_00[0x18];
    void* bmBits;           // +0x18
    u8 pad_20[0x14];
    u32 biSizeImage;        // +0x34
    u8 pad_38[0x38];
};

// Referenced callees:
extern "C" void sub_1411BD6D0(char* dst, const char* src, size_t count);

// Referenced Win32/VFW imports (IAT slots):
typedef void* (__cdecl* SelectObjectFn)(void* hdc, void* hgdiobj);
typedef int (__cdecl* SetDIBitsFn)(void* hdc, void* hbm, u32 start, u32 cLines, const void* lpBits, const void* lpbmi, u32 ColorUse);
typedef int (__cdecl* GetObjectAFn)(void* h, int c, void* pv);
typedef int (__cdecl* AVIStreamWriteFn)(void* pavi, int lStart, int lSamples, void* lpBuffer, int cbBuffer, u32 dwFlags, int* plSampWritten, int* plBytesWritten);

extern "C" SelectObjectFn g_Global_141296230;
extern "C" SetDIBitsFn g_Global_141296210;
extern "C" GetObjectAFn g_Global_141296218;
extern "C" AVIStreamWriteFn g_Global_1412960C8;

// @decomp va=0x1402aa460 symbol=Func_1402AA460 status=cleaned name=sub_1402aa460 subsys=engine_core
extern "C" DECOMP_NOINLINE void Func_1402AA460(AVIStreamInfo* self, const u8* srcPixels)
{
    if (!self->active)
        return;

    void* oldObj = g_Global_141296230(self->hdc, self->hBitmap);

    int copied = 0;
    for (int y = 0; y < self->height; ++y)
    {
        copied += g_Global_141296210(self->hdc, self->hBitmap, self->height - y - 1, 1, srcPixels, self->bmi, 0);
        srcPixels += (s64)self->width * 3;
    }

    DIBSectionData ds;
    int got = g_Global_141296218(self->hBitmap, 0x68, &ds);
    if (copied != self->height || got != 0x68)
    {
        g_Global_141296230(self->hdc, oldObj);
        self->active = 0;
        return;
    }

    int hr = g_Global_1412960C8(self->pAviStream, self->frameCount, 1, ds.bmBits, ds.biSizeImage, 0x10, nullptr, nullptr);
    g_Global_141296230(self->hdc, oldObj);
    if (hr != 0)
    {
        self->active = 0;

        const char* errMsg = "unknown avi result code";
        if (hr <= (int)0x80044065)
        {
            if (hr != (int)0x80044065)
            {
                if (hr == (int)0x80040154)
                    errMsg = "REGDB_E_CLASSNOTREG: file type not recognised";
            }
            else
            {
                errMsg = "AVIERR_UNSUPPORTED: compression is not supported for this type of data";
            }
        }
        else if (hr <= 0)
            switch (hr)
            {
            case (int)0x80044066: errMsg = "AVIERR_BADFORMAT: corrupt file or unrecognized format"; break;
            case (int)0x80044067: errMsg = "AVIERR_MEMORY: insufficient memory"; break;
            case (int)0x8004406D: errMsg = "AVIERR_FILEREAD: disk error while reading file"; break;
            case (int)0x8004406F: errMsg = "AVIERR_FILEOPEN: disk error while opening file"; break;
            case (int)0x80044072: errMsg = "AVIERR_READONLY: file is read-only"; break;
            case (int)0x80044071: errMsg = "AVIERR_NOCOMPRESSOR: a suitable compressor could not be found"; break;
            case (int)0x80044068: errMsg = "AVIERR_INTERNAL: internal error"; break;
            case (int)0x80044069: errMsg = "AVIERR_BADFLAGS"; break;
            case (int)0x8004406A: errMsg = "AVIERR_BADPARAM"; break;
            case (int)0x8004406B: errMsg = "AVIERR_BADSIZE"; break;
            case (int)0x8004406C: errMsg = "AVIERR_BADHANDLE"; break;
            case (int)0x8004406E: errMsg = "AVIERR_FILEWRITE: disk error while writing file"; break;
            case (int)0x80044070: errMsg = "AVIERR_COMPRESSOR"; break;
            case (int)0x80044073: errMsg = "AVIERR_READONLY"; break;
            case (int)0x80044074: errMsg = "AVIERR_BUFFERTOOSMALL"; break;
            case (int)0x80044075: errMsg = "AVIERR_CANTCOMPRESS"; break;
            case (int)0x800440C6: errMsg = "AVIERR_USERABORT"; break;
            case (int)0x800440C7: errMsg = "AVIERR_ERROR"; break;
            default: break;
            }

        char buf[512];
        size_t len = strlen(errMsg);
        u32 n = (u32)len;
        if (n + 1 > 512)
            n = 511;
        sub_1411BD6D0(buf, errMsg, n);
    }
    else
    {
        ++self->frameCount;
    }
}
