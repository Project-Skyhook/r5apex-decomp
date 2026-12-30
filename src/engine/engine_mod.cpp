// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"
#include <intrin.h>
#include <new>
#include <windows.h>
#include <cstring>

// --- Merged from eg2_avi_record.cpp ---
namespace src_m0 {
// Source Engine: AVI recording stream creation (CreateAVIStream)


struct Rect_t
{
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

struct BitmapInfoHeader_t
{
    u32 biSize;
    s32 biWidth;
    s32 biHeight;
    u16 biPlanes;
    u16 biBitCount;
    u32 biCompression;
    u32 biSizeImage;
    s32 biXPelsPerMeter;
    s32 biYPelsPerMeter;
    u32 biClrUsed;
    u32 biClrImportant;
};

struct DibSection_t
{
    u8                 bm[0x20];
    BitmapInfoHeader_t dsBmih;
    u32                dsBitfields[3];
    void*              dshSection;
    u32                dsOffset;
};

struct AviStreamInfoA_t
{
    u32    fccType;
    u32    fccHandler;
    u32    dwFlags;
    u32    dwCaps;
    u16    wPriority;
    u16    wLanguage;
    u32    dwScale;
    u32    dwRate;
    u32    dwStart;
    u32    dwLength;
    u32    dwInitialFrames;
    u32    dwSuggestedBufferSize;
    u32    dwQuality;
    u32    dwSampleSize;
    Rect_t rcFrame;
    u32    dwEditCount;
    u32    dwFormatChangeCount;
    char   szName[64];
};

struct AviCompressOptions_t
{
    u32   fccType;
    u32   fccHandler;
    u32   dwKeyFrameEvery;
    u32   dwQuality;
    u32   dwBytesPerSecond;
    u32   dwFlags;
    void* lpFormat;
    u32   cbFormat;
    void* lpParms;
    u32   cbParms;
    u32   dwInterleaveEvery;
};

struct AviParams_t
{
    u8  pad0[0x200];
    u32 m_nFrameRate;       // +0x200
    u32 m_nFrameScale;      // +0x204
    u32 m_nWidth;           // +0x208
    u32 m_nHeight;          // +0x20c
    u8  pad210[0xc];
    u8  m_bPromptForCodec;  // +0x21c
};

struct AviRecorderState_t
{
    u8                  m_bValid;      // +0x00
    u8                  pad01[0x0f];
    void*               m_pAviFile;    // +0x10
    u8                  pad18[0x28];
    void*               m_pStream;     // +0x40
    void*               m_pCompressed; // +0x48
    u8                  pad50[0x08];
    void*               m_hDC;         // +0x58
    void*               m_hBitmap;     // +0x60
    u8                  pad68[0x30];
    BitmapInfoHeader_t* m_pBitmapInfo; // +0x98
};

extern "C" void* sub_14119FFD0(void* dst, int val, size_t size);
extern "C" void* sub_1411BD6D0(void* dst, const void* src, size_t size);

extern "C" __declspec(dllimport) int   __stdcall SetRect(Rect_t* rc, int left, int top, int right, int bottom);
extern "C" __declspec(dllimport) s32   __stdcall AVIFileCreateStreamA(void* pfile, void** ppavi, AviStreamInfoA_t* psi);
extern "C" __declspec(dllimport) s64   __stdcall AVISaveOptions(void* hwnd, u32 uiFlags, int nStreams, void** ppavi, AviCompressOptions_t** plpOptions);
extern "C" __declspec(dllimport) s32   __stdcall AVIMakeCompressedStream(void** ppsCompressed, void* psSource, AviCompressOptions_t* lpOptions, void* pclsidHandler);
extern "C" __declspec(dllimport) void* __stdcall GetDesktopWindow();
extern "C" __declspec(dllimport) void* __stdcall GetDC(void* hwnd);
extern "C" __declspec(dllimport) void* __stdcall CreateCompatibleDC(void* hdc);
extern "C" __declspec(dllimport) int   __stdcall ReleaseDC(void* hwnd, void* hdc);
extern "C" __declspec(dllimport) void* __stdcall CreateDIBSection(void* hdc, const BitmapInfoHeader_t* pbmi, u32 usage, void** ppvBits, void* hSection, u32 offset);
extern "C" __declspec(dllimport) int   __stdcall GetObjectA(void* h, int c, void* pv);
extern "C" __declspec(dllimport) s32   __stdcall AVIStreamSetFormat(void* pavi, s32 lPos, void* lpFormat, s32 cbFormat);

extern "C" u32 g_Global_14B3836B4;

static FORCEINLINE const char* GetAviErrorString(s32 hr)
{
    const char* msg = "unknown avi result code";
    switch (hr)
    {
    case 0:                msg = "AVIERR_OK"; break;
    case (s32)0x80040154u: msg = "REGDB_E_CLASSNOTREG: file type not recognised"; break;
    case (s32)0x80044065u: msg = "AVIERR_UNSUPPORTED: compression is not supported for this type of data"; break;
    case (s32)0x80044066u: msg = "AVIERR_BADFORMAT: corrupt file or unrecognized format"; break;
    case (s32)0x80044067u: msg = "AVIERR_MEMORY: insufficient memory"; break;
    case (s32)0x8004406du: msg = "AVIERR_FILEREAD: disk error while reading file"; break;
    case (s32)0x8004406fu: msg = "AVIERR_FILEOPEN: disk error while opening file"; break;
    case (s32)0x80044072u: msg = "AVIERR_READONLY: file is read-only"; break;
    case (s32)0x80044071u: msg = "AVIERR_NOCOMPRESSOR: a suitable compressor could not be found"; break;
    case (s32)0x80044068u: msg = "AVIERR_INTERNAL: internal error"; break;
    case (s32)0x80044069u: msg = "AVIERR_BADFLAGS"; break;
    case (s32)0x8004406au: msg = "AVIERR_BADPARAM"; break;
    case (s32)0x8004406bu: msg = "AVIERR_BADSIZE"; break;
    case (s32)0x8004406cu: msg = "AVIERR_BADHANDLE"; break;
    case (s32)0x8004406eu: msg = "AVIERR_FILEWRITE: disk error while writing file"; break;
    case (s32)0x80044070u: msg = "AVIERR_COMPRESSOR"; break;
    case (s32)0x80044073u: msg = "AVIERR_READONLY"; break;
    case (s32)0x80044074u: msg = "AVIERR_BUFFERTOOSMALL"; break;
    case (s32)0x80044075u: msg = "AVIERR_CANTCOMPRESS"; break;
    case (s32)0x800440c6u: msg = "AVIERR_USERABORT"; break;
    case (s32)0x800440c7u: msg = "AVIERR_ERROR"; break;
    default: break;
    }
    return msg;
}

static FORCEINLINE void CopyAviError(char* out, const char* msg)
{
    size_t len = strlen(msg);
    u32 n = ((u32)(len + 1) > 0x200u) ? 0x1ffu : (u32)len;
    sub_1411BD6D0(out, msg, n);
    out[n] = '\0';
}

// @decomp va=0x1402a9780 symbol=Func_1402A9780 status=cleaned name=sub_1402a9780 subsys=engine_core
extern "C" DECOMP_NOINLINE void Func_1402A9780(AviRecorderState_t* self, AviParams_t* params, void* hwnd)
{
    AviStreamInfoA_t strhdr;
    AviCompressOptions_t opts;
    AviCompressOptions_t* aopts[1];
    DibSection_t dibs;
    void* bits;

    sub_14119FFD0(&strhdr, 0, sizeof(strhdr));
    strhdr.fccType = 0x73646976u; // 'vids'
    strhdr.fccHandler = 0;
    strhdr.dwScale = params->m_nFrameScale;
    strhdr.dwRate = params->m_nFrameRate;
    strhdr.dwSuggestedBufferSize = params->m_nWidth * params->m_nHeight * 3;
    SetRect(&strhdr.rcFrame, 0, 0, (int)params->m_nWidth, (int)params->m_nHeight);

    s32 hr = AVIFileCreateStreamA(self->m_pAviFile, &self->m_pStream, &strhdr);
    if (hr != 0)
    {
        self->m_bValid = 0;
        { char errorMsg[512]; CopyAviError(errorMsg, GetAviErrorString(hr)); }
        return;
    }

    memset(&opts, 0, sizeof(opts));
    aopts[0] = &opts;
    if (params->m_bPromptForCodec)
    {
        if (!AVISaveOptions(hwnd, 0, 1, &self->m_pStream, aopts))
        {
            self->m_bValid = 0;
            return;
        }
        g_Global_14B3836B4 = opts.fccHandler;
    }
    else
    {
        opts.fccHandler = g_Global_14B3836B4 ? g_Global_14B3836B4 : 0x20626964u; // 'dib '
    }

    hr = AVIMakeCompressedStream(&self->m_pCompressed, self->m_pStream, &opts, nullptr);
    if (hr != 0)
    {
        self->m_bValid = 0;
        { char errorMsg[512]; CopyAviError(errorMsg, GetAviErrorString(hr)); }
        return;
    }

    void* screenDC = GetDC(GetDesktopWindow());
    self->m_hDC = CreateCompatibleDC(screenDC);
    ReleaseDC(GetDesktopWindow(), screenDC);

    self->m_pBitmapInfo->biWidth = (s32)params->m_nWidth;
    self->m_pBitmapInfo->biHeight = (s32)params->m_nHeight;
    self->m_pBitmapInfo->biSizeImage =
        (((self->m_pBitmapInfo->biWidth * self->m_pBitmapInfo->biBitCount / 8) + 3) & ~3) *
        self->m_pBitmapInfo->biHeight;

    self->m_hBitmap = CreateDIBSection(self->m_hDC, self->m_pBitmapInfo, 0, &bits, nullptr, 0);
    GetObjectA(self->m_hBitmap, sizeof(dibs), &dibs);

    hr = AVIStreamSetFormat(
        self->m_pCompressed,
        0,
        &dibs.dsBmih,
        (s32)(dibs.dsBmih.biSize + dibs.dsBmih.biClrUsed * 4));
    if (hr != 0)
    {
        self->m_bValid = 0;
        { char errorMsg[512]; CopyAviError(errorMsg, GetAviErrorString(hr)); }
    }
}

struct AviPlayback
{
    byte pad00[0x20];
    void* file;
    void* stream;
    void* frames;
    int width;
    int height;
    byte pad40[8];
    int start;
    void* context;
    void* bitmap;
    BitmapInfoHeader_t header;
    byte pad88[8];
    BitmapInfoHeader_t* info;
};

extern "C" __declspec(dllimport) s32 __stdcall AVIFileGetStream(void*, void**, u32, int);
extern "C" __declspec(dllimport) s32 __stdcall AVIStreamStart(void*);
extern "C" __declspec(dllimport) void* __stdcall AVIStreamGetFrameOpen(void*, BitmapInfoHeader_t*);

// @decomp va=0x1402aad90 symbol=AviPlayback_OpenVideo status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void AviPlayback_OpenVideo(AviPlayback* self)
{
    DibSection_t dib;
    void* bits;
    s32 hr = AVIFileGetStream(self->file, &self->stream, 0x73646976, 0);
    if (hr != 0)
    {
        char error[512];
        CopyAviError(error, GetAviErrorString(hr));
        return;
    }
    self->start = AVIStreamStart(self->stream);
    void* screen = GetDC(GetDesktopWindow());
    self->context = CreateCompatibleDC(screen);
    ReleaseDC(GetDesktopWindow(), screen);
    self->info = &self->header;
    self->info->biSize = sizeof(BitmapInfoHeader_t);
    self->info->biWidth = self->width;
    self->info->biHeight = self->height;
    self->info->biPlanes = 1;
    self->info->biBitCount = 32;
    self->info->biCompression = 0;
    self->info->biSizeImage = ((self->info->biWidth * self->info->biBitCount / 8 + 3) & ~3) * self->info->biHeight;
    self->info->biXPelsPerMeter = 10000;
    self->info->biYPelsPerMeter = 10000;
    self->info->biClrUsed = 0;
    self->info->biClrImportant = 0;
    self->bitmap = CreateDIBSection(self->context, self->info, 0, &bits, nullptr, 0);
    GetObjectA(self->bitmap, sizeof(dib), &dib);
    self->frames = AVIStreamGetFrameOpen(self->stream, &dib.dsBmih);
}
} // namespace src_m0

// --- Merged from fe7_avi_add_frame.cpp ---
namespace src_m1 {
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
} // namespace src_m1

// --- Merged from fe7_cbik_settracks.cpp ---
namespace src_m2 {
struct ConBase { u8 pad[0x40]; };
struct IConVar {};
struct ConVar : ConBase, IConVar
{
    u8 pad2[0x28];
    float m_fValue;     // +0x68
    int m_nValue;       // +0x6c
};

struct CvarSystem
{
    using Find = ConVar* (*)(CvarSystem*, const char*);
    Find* methods;
};

struct CBIKMaterial
{
    u8 pad_00[0x30];
    void* hBink;        // +0x30
};

extern "C" CvarSystem* g_Global_14D40B348;
extern "C" ConVar g_Global_141F0A360;
extern "C" bool g_Global_1427D7D3F;

typedef void (__cdecl* BinkSetSpeakerVolumesFn)(void* bink, u32 track, int* speakers, int* volumes, u32 count);
extern "C" BinkSetSpeakerVolumesFn g_Global_141296FE8;

struct ConVarRef
{
    IConVar* m_pConVar;
    ConVar* m_pConVarState;

    explicit ConVarRef(const char* name)
    {
        ConVar* found = g_Global_14D40B348
            ? g_Global_14D40B348->methods[16](g_Global_14D40B348, name)
            : &g_Global_141F0A360;
        m_pConVar = found;
        if (!m_pConVar)
            m_pConVar = static_cast<IConVar*>(&g_Global_141F0A360);
        m_pConVarState = static_cast<ConVar*>(m_pConVar);
        if (m_pConVar == static_cast<IConVar*>(&g_Global_141F0A360) && (g_Global_14D40B348 || g_Global_1427D7D3F))
            g_Global_1427D7D3F = false;
    }

    int GetInt() const { return m_pConVarState->m_nValue; }
    float GetFloat() const { return m_pConVarState->m_fValue; }
};

struct SpeakerVolumes
{
    int speakers[4];
    int volumes[4];
};

// @decomp va=0x1402ad7a0 symbol=Func_1402AD7A0 status=cleaned name=CBIKMaterial::SetTracks subsys=engine_core
extern "C" DECOMP_NOINLINE void Func_1402AD7A0(CBIKMaterial* self)
{
    ConVarRef numSpeakersRef("sound_num_speakers");
    int numSpeakers = numSpeakersRef.GetInt();

    ConVarRef soundVolumeRef("sound_volume");
    int vol = (int)(soundVolumeRef.GetFloat() * 32768.0f);
    int halfVol = vol / 2;

    SpeakerVolumes sv;

    // Track 0: front left/right
    sv.speakers[0] = 0;
    sv.speakers[1] = 1;
    sv.volumes[0] = vol;
    sv.volumes[1] = vol;
    g_Global_141296FE8(self->hBink, 0, sv.speakers, sv.volumes, 2);

    // Track 1: center
    u32 count;
    if ((u32)numSpeakers > 2)
    {
        sv.speakers[0] = 2;
        sv.volumes[0] = vol;
        count = 1;
    }
    else
    {
        sv.speakers[0] = 0;
        sv.speakers[1] = 1;
        sv.volumes[0] = halfVol;
        sv.volumes[1] = halfVol;
        count = 2;
    }
    g_Global_141296FE8(self->hBink, 1, sv.speakers, sv.volumes, count);

    // Track 2: LFE
    sv.speakers[0] = 3;
    sv.volumes[0] = vol;
    g_Global_141296FE8(self->hBink, 2, sv.speakers, sv.volumes, 1);

    // Track 3: rear surround
    if ((u32)numSpeakers > 2)
    {
        sv.speakers[0] = 4;
        sv.speakers[1] = 5;
    }
    else
    {
        sv.speakers[0] = 0;
        sv.speakers[1] = 1;
    }
    sv.volumes[0] = vol;
    sv.volumes[1] = vol;
    g_Global_141296FE8(self->hBink, 3, sv.speakers, sv.volumes, 2);

    // Track 4: side surround
    if ((u32)numSpeakers > 6)
    {
        sv.speakers[0] = 6;
        sv.speakers[1] = 7;
        sv.volumes[0] = vol;
        sv.volumes[1] = vol;
        count = 2;
    }
    else
    {
        sv.speakers[0] = 0;
        sv.speakers[1] = 1;
        if ((u32)numSpeakers > 2)
        {
            sv.speakers[2] = 4;
            count = 4;
            sv.speakers[3] = 5;
            sv.volumes[0] = halfVol;
            sv.volumes[1] = halfVol;
            sv.volumes[2] = halfVol;
            sv.volumes[3] = halfVol;
        }
        else
        {
            count = 2;
            sv.volumes[0] = vol;
            sv.volumes[1] = vol;
        }
    }
    g_Global_141296FE8(self->hBink, 4, sv.speakers, sv.volumes, count);
}
} // namespace src_m2

// --- Merged from sc4_sq_dispatch_int.cpp ---
namespace src_m3 {
// Squirrel script callback dispatcher pushing a single integer argument.

namespace SqDispatchInt
{
struct ScriptReference
{
    void** vtable;
    unsigned references;
    void Release()
    {
        if (!(references += -1))
            reinterpret_cast<void (*)(ScriptReference*)>(vtable[1])(this);
    }
};

struct ScriptValue
{
    unsigned type;
    unsigned reserved;
    ScriptReference* reference;
    void Assign(const ScriptValue& value)
    {
        if (value.type & 0x8000000)
            ++value.reference->references;
        if (type & 0x8000000)
        {
            ScriptReference* previous = reference;
            *this = value;
            previous->Release();
        }
        else
        {
            *this = value;
        }
    }
    void Clear()
    {
        const auto previousType = type;
        type = 0x1000001;
        reserved = 0;
        const unsigned referenceFlag = previousType & 0x8000000;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(referenceFlag)) != 0)
        {
            ScriptReference* previous = reference;
            reference = nullptr;
            previous->Release();
        }
        else
        {
            reference = nullptr;
        }
    }
};

struct ScriptSharedState
{
    char pad00[0x4250];
    struct ScriptStack* root;
};

struct ScriptStack
{
    char pad00[0x60];
    ScriptSharedState* shared;
    char pad68[0x10];
    unsigned int top;
    char pad7c[0xc];
    ScriptValue* values;
};

struct ScriptVM
{
    void** vtable;
    ScriptStack* stack;
};

extern "C" ScriptVM* g_ScriptVM_14D4151F0;
extern "C" ScriptValue* g_Callback_141720108;
extern "C" ScriptValue g_NullContext_142348B20;
extern "C" void sq_pushinteger_141061C70(ScriptStack*, int);
extern "C" void CallScript_141055F90(ScriptVM*, int, int);
}
using namespace SqDispatchInt;

// @decomp va=0x1402aff50 symbol=DispatchScriptCallbackInt_1402AFF50 status=cleaned name=sub_1402aff50 subsys=engine_core
extern "C" DECOMP_NOINLINE void DispatchScriptCallbackInt_1402AFF50(int arg)
{
    if (!g_Callback_141720108)
        return;

    ScriptStack* stack = g_ScriptVM_14D4151F0->stack->shared->root;
    ScriptValue value = *g_Callback_141720108;
    const auto referenceFlag = value.type & 0x8000000;
    if (referenceFlag)
        ++value.reference->references;

    const unsigned callbackIndex = stack->top++;
    stack->values[callbackIndex].Assign(value);
    if (referenceFlag)
        value.reference->Release();

    const auto index = stack->top;
    stack->top = index + 1;
    ScriptValue* slot = &stack->values[index];
    slot->Assign(g_NullContext_142348B20);
    sq_pushinteger_141061C70(stack, arg);
    CallScript_141055F90(g_ScriptVM_14D4151F0, 2, 0);
    const unsigned finalIndex = stack->top - 1;
    stack->top = finalIndex;
    stack->values[finalIndex].Clear();
}
} // namespace src_m3

// --- Merged from sc5_utlvec_insert_32.cpp ---
namespace src_m4 {
// Engine core: CUtlVector<Item32>::InsertMultipleBefore instantiation.

namespace Sc5VecInsert32
{
struct Item32
{
    u64 a, b, c;
    u32 d, pad;
};
static_assert(sizeof(Item32) == 32, "Item32 size");

struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" VectorAllocator* g_pMemAlloc;
extern "C" VectorAllocator* CreateGlobalMemAlloc();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct EngineStorage
{
    u8* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct EngineVector
{
    EngineStorage<ElemSize> m_Memory;
    s32 m_Size;

    FORCEINLINE void Shift(int index, int n)
    {
        AddMultipleToTail(n);
        s64 remaining = m_Size - index - n;
        if (remaining > 0 && n > 0)
            memmove(m_Memory.m_pMemory + (index + n) * ElemSize, m_Memory.m_pMemory + index * ElemSize, remaining * ElemSize);
    }

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }
};
} // namespace Sc5VecInsert32

using namespace Sc5VecInsert32;

// @decomp va=0x1401d1be0 symbol=Vector_InsertZero32_1401D1BE0 status=cleaned name=sub_1401d1be0 subsys=engine_core
extern "C" DECOMP_NOINLINE int Vector_InsertZero32_1401D1BE0(EngineVector<32>* __restrict self, int index, int n)
{
    if (!n)
        return index;
    self->Shift(index, n);
    for (int i = 0; i < n; ++i)
    {
        _ReadBarrier();
        Item32& item = reinterpret_cast<Item32*>(self->m_Memory.m_pMemory)[index + i];
        item.a = 0;
        item.b = 0;
        item.c = 0;
        item.d = 0;
    }
    return index;
}
} // namespace src_m4

// --- Merged from zq2e_assets.cpp ---
namespace src_m5 {
namespace
{
struct Allocator
{
    void* (*Allocate)(Allocator*, size_t, size_t);
};
struct Pool
{
    void (*create)();
    void (*destroy)();
    unsigned capacity;
    unsigned stride;
    unsigned shift;
    unsigned count;
    size_t alignment;
    void* data;
    Allocator* allocator;
};
struct alignas(16) AssetType
{
    unsigned tag;
    unsigned version;
    const char* name;
    void* callbacks[2];
    void (*load)();
    Pool* pool;
    unsigned size;
    unsigned header;
    unsigned alignment;
    unsigned flags;
};
extern "C" Allocator g_Allocator_14171C180;
extern "C" void Create_14043BF30();
extern "C" void Destroy_14043C0F0();
extern "C" void InitRecording_1402A0390(float, void*);
extern "C" byte g_RecordingStorage_166EF1FF0[];

static FORCEINLINE void InitPool(Pool& p, unsigned capacity, unsigned stride)
{
    auto allocator = reinterpret_cast<Allocator*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(&g_Allocator_14171C180))));
    unsigned long bit;
    p.create = Create_14043BF30;
    p.destroy = Destroy_14043C0F0;
    p.capacity = capacity;
    p.stride = stride;
    p.shift = _BitScanReverse(&bit, 8) ? bit : ~0u;
    p.count = 0;
    p.alignment = 8;
    p.data = g_Allocator_14171C180.Allocate(allocator, 64, 8);
    p.allocator = allocator;
}

static FORCEINLINE void Register(AssetType& t, unsigned tag, unsigned version, const char* name,
    void (*load)(), Pool& pool, unsigned size, bool& pending)
{
    t.tag = tag;
    t.version = version;
    t.name = name;
    t.callbacks[0] = 0;
    t.callbacks[1] = 0;
    t.load = load;
    t.pool = &pool;
    t.size = size;
    t.header = size;
    t.alignment = 8;
    t.flags = 2;
    pending = false;
}

extern "C" Pool g_Pool_16705BB28;
extern "C" AssetType g_Type_167240A30;
extern "C" bool g_Pending_167ED84AC;
extern "C" void Load_14029F0B0();
extern "C" Pool g_Pool_16705B9F8;
extern "C" AssetType g_Type_1672401F0;
extern "C" bool g_Pending_167ED848B;
extern "C" void Load_14029F0E0();
extern "C" Pool g_Pool_166EF1FC0;
extern "C" AssetType g_Type_167240530;
extern "C" bool g_Pending_167ED8498;
extern "C" void Load_14029F110();
extern "C" Pool g_Pool_16705B938;
extern "C" AssetType g_Type_1672409B0;
extern "C" bool g_Pending_167ED84AA;
extern "C" void Load_14029F140();
}

// @decomp va=0x140297d30 symbol=Assets_Startup status=cleaned name=Assets_Startup subsys=engine_core
extern "C" DECOMP_NOINLINE void Assets_Startup()
{
    InitPool(g_Pool_16705BB28, 40, 72);
    Register(g_Type_167240A30, 0x73677473, 1, "settings", Load_14029F0B0, g_Pool_16705BB28, 72, g_Pending_167ED84AC);

    InitPool(g_Pool_16705B9F8, 40, 72);
    Register(g_Type_1672401F0, 0x746c7473, 0, "settings_layout", Load_14029F0E0, g_Pool_16705B9F8, 72, g_Pending_167ED848B);

    InitRecording_1402A0390(0.0f, g_RecordingStorage_166EF1FF0);
    Register(g_Type_167240530, 0x72696e61, 1, "anim recording", Load_14029F110, g_Pool_166EF1FC0, 816, g_Pending_167ED8498);

    InitPool(g_Pool_16705B938, 100, 16);
    Register(g_Type_1672409B0, 0x74636665, 2, "particle effect", Load_14029F140, g_Pool_16705B938, 16, g_Pending_167ED84AA);
}
} // namespace src_m5

// --- Merged from zq2e_clear_cache_slots.cpp ---
namespace src_m6 {
namespace
{

struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VectorAllocator* g_Allocator_14D40B538;
extern "C" VectorAllocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE VectorAllocator* GetAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_Allocator_14D40B538;
}

static FORCEINLINE s64 CalculateCapacity(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
{
    if (nGrowSize)
    {
        nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
    }
    else
    {
        if (!nAllocationCount)
            nAllocationCount = (31 + nBytesItem) / nBytesItem;
        while (nAllocationCount < nNewSize)
            nAllocationCount *= 2;
    }
    return nAllocationCount;
}

template <typename T>
struct VectorMemory
{
    T* m_pMemory;           // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    FORCEINLINE void Grow(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalculateCapacity(m_nAllocationCount, m_nGrowSize, nAllocationRequested, sizeof(T));
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (T*)GetAllocator()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = (T*)GetAllocator()->Alloc(nBytes);
        }
    }


    FORCEINLINE void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            T*& data = m_pMemory;
            if (data)
            {
                auto allocator=g_Allocator_14D40B538; T* ptr=m_pMemory;
                if (!allocator) { allocator=CreateGlobalMemAlloc_140462930(); ptr=m_pMemory; g_Allocator_14D40B538=allocator; }
                allocator->Free(ptr);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

using Compare = bool (*)(const void*, const void*);
extern "C" bool CompareCacheEntries_1401B3420(const void*, const void*);

struct Tree
{
    Compare volatile less;
    VectorMemory<byte> storage;
    u16 root;
    u16 count;
    s16 freeList;
    u16 last;
    void* items;

    FORCEINLINE Tree() : less(nullptr), storage{}, root(0xffff), count(0), freeList(0xffff), last(0xffff), items(nullptr)
    {
        if (!less)
            less = CompareCacheEntries_1401B3420;
    }
};

struct CacheSlot
{
    Tree active;
    Tree inactive;
};

struct CacheSlots
{
    VectorMemory<CacheSlot> memory;
    int count;
};

extern "C" CacheSlots g_CacheSlots_15FA44C00;
extern "C" void ClearTreeItems_1401EED10(Tree*);
extern "C" void ClearTreeNodes_1401EF120(Tree*);

FORCEINLINE void PurgeTree(Tree& tree)
{
    ClearTreeNodes_1401EF120(&tree);
    tree.freeList = u16(-1);
    tree.storage.Purge();
}
FORCEINLINE void ReleaseTree(Tree& tree)
{
    ClearTreeItems_1401EED10(&tree);
    PurgeTree(tree);
    tree.last = 0xffff;
    PurgeTree(tree);
    tree.last = 0xffff;
    tree.storage.Purge();
}
}

// @decomp va=0x1401ee830 symbol=ClearCacheSlots_1401EE830 status=cleaned name=sub_1401ee830 subsys=engine_core
extern "C" DECOMP_NOINLINE void ClearCacheSlots_1401EE830()
{
    for (s64 i = g_CacheSlots_15FA44C00.count - 1; i >= 0; --i)
    {
        auto& slot = g_CacheSlots_15FA44C00.memory.m_pMemory[i];
        ReleaseTree(slot.inactive);
        ReleaseTree(slot.active);
    }
    g_CacheSlots_15FA44C00.count = 0;
}
} // namespace src_m6

// --- Merged from zq2e_command_text.cpp ---
namespace src_m7 {
namespace
{
struct CommandArgs
{
    int reserved;
    int argc;
    byte storage[0x408];
    const char* argv[1];

    const char* const* Items() const
    {
        return argc ? argv : nullptr;
    }
};
struct Command
{
    struct Methods
    {
        void* reserved[9];
        void (*setText)(Command*, const char*);
    }* methods;
};
struct CvarSystem
{
    struct Methods
    {
        void* reserved[14];
        Command* (*findCommand)(CvarSystem*, const char*);
    }* methods;
};

extern "C" CvarSystem* g_cvars_14D40B348;
extern "C" char* Append_1411C1A80(char*, const char*, size_t);
}

// @decomp va=0x140213fc0 symbol=ApplyCommandText_140213FC0 status=cleaned name=ApplyCommandText subsys=engine_core
extern "C" DECOMP_NOINLINE void ApplyCommandText_140213FC0(const CommandArgs* args)
{
    if (args->argc < 2)
        return;
    const char* name = args->Items()[1];
    CvarSystem* system = g_cvars_14D40B348;
    Command* command = system->methods->findCommand(system, name);
    if (!command)
        return;

    char text[1024];
    text[0] = '\0';
    for (int i = 2; i < args->argc; ++i)
    {
        if (i != 2)
        {
            const size_t length = strlen(text);
            size_t append = 1;
            if (length + append >= sizeof(text))
                append = sizeof(text) - 1 - length;
            if (append)
                Append_1411C1A80(text, " ", append)[sizeof(text) - 1] = '\0';
        }
        const char* item = args->Items()[i];
        const size_t length = strlen(text);
        const size_t itemLength = strlen(item);
        size_t append = _mm_cvtsi128_si64(_mm_cvtsi64_si128(sizeof(text) - 1 - length));
        if (length + itemLength < sizeof(text))
            append = itemLength;
        if (append)
            Append_1411C1A80(text, item, append)[sizeof(text) - 1] = '\0';
    }
    command->methods->setText(command, text[0] ? text : nullptr);
}
} // namespace src_m7

// --- Merged from zq2e_decode_tick.cpp ---
namespace src_m8 {
namespace
{

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct MessageReader
{
    byte pad[8];
    bool overflow;
    byte reserved[7];
    s64 bitCount;
    int byteCount, reserved2;
    u32 word;
    int available;
    const u32* next;
    const u32* end;
    const u32* start;

    FORCEINLINE void Grab(bool immediate)
    {
        if (next == end)
        {
            available = 1;
            word = 0;
            ++next;
            if (immediate) overflow = true;
        }
        else if (next > end)
        {
            if (!overflow) overflow = true;
            word = 0;
        }
        else
            word = *next++;
    }

    FORCEINLINE bool ReadOne()
    {
        unsigned result = word & 1;
        if (--available == 0)
        {
            available = 32;
            Grab(false);
        }
        else
            word >>= 1;
        return result != 0;
    }

    FORCEINLINE u32 Read(int bits)
    {
        if (available >= bits)
        {
            u32 result = word & g_BitMasks_141314490[bits];
            available -= bits;
            if (available)
                word >>= bits;
            else
            {
                available = 32;
                Grab(false);
            }
            return result;
        }
        else
        {
            u32 result = word;
            bits -= available;
            Grab(true);
            if (overflow)
                return 0;
            result |= (word & g_BitMasks_141314490[bits]) << available;
            available = 32 - bits;
            word >>= bits;
            return result;
        }
    }
};

struct DecodeContext
{
    byte reserved[0x48];
    unsigned tick;
};

}

// @decomp va=0x140218680 symbol=DecodeTick_140218680 status=cleaned name=DecodeTick subsys=engine_core
extern "C" DECOMP_NOINLINE void DecodeTick_140218680(DecodeContext* context, void*, MessageReader* reader, unsigned* value)
{
    u32 decoded;
    if (reader->ReadOne())
        decoded = context->tick - reader->Read(3);
    else
        decoded = reader->Read(32);
    *value = decoded;
}
} // namespace src_m8

// --- Merged from zq2e_game_directory.cpp ---
namespace src_m9 {
namespace
{
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" bool HasGameInfo_140449EA0(const char*);
extern "C" bool StripLastDir_14047D180(char*, size_t);
extern "C" char* FindString_14047C870(const char*, const char*);
extern "C" int Format_1401DBD00(char*, const char*, ...);
extern "C" void Delete_14117FCF0(void*, size_t);

FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_MemAlloc_14D40B538;
}

struct PathBuffer
{
    char* data;
    PathBuffer() : data(static_cast<char*>(Memory()->Alloc(512))) {}
    ~PathBuffer()
    {
        Memory()->Free(data);
        Delete_14117FCF0(nullptr, 1);
    }
};

FORCEINLINE bool Search(char* path, bool bubble)
{
    do
    {
        if (HasGameInfo_140449EA0(path))
            return true;
    } while (bubble && StripLastDir_14047D180(path, 512));
    return false;
}
}

// @decomp va=0x140449fb0 symbol=FindGameInfoDirectory status=cleaned name=FindGameInfoDirectory subsys=engine_core
extern "C" DECOMP_NOINLINE int FindGameInfoDirectory(char* __restrict path, int, bool bubble)
{
    PathBuffer buffer;
    char* copy = buffer.data;
    strncpy(copy, path, 512);
    copy[511] = 0;
    const size_t length = u64(copy) > u64(copy) + 512 ? 0 : 512;
    u64 remaining;
    _addcarry_u64(0, 0, length, &remaining);
    char* p = copy;
    if (remaining)
    {
        do
        {
            if (*p == '\\')
                *p = '/';
            ++p;
        } while (_mm_cvtsi128_si64(_mm_cvtsi64_si128(size_t(p - copy))) < length);
    }

    int status = 0;
    if (!Search(path, bubble))
    {
        strncpy(path, copy, 512);
        path[511] = 0;
        char* content = FindString_14047C870(path, "/content/");
        if (content)
        {
            Format_1401DBD00(content, "/game/");
            memmove(content + 6, content + 9, 503 - (content - path));
        }
        if (!content || !Search(path, bubble))
            status = 1;
    }
    return status;
}
} // namespace src_m9

// --- Merged from zq2e_json_activity.cpp ---
namespace src_m10 {
namespace
{
struct Stream
{
    char* begin;
    char* end;
    char* cursor;

    FORCEINLINE void put(char c)
    {
        if (cursor < end)
        {
            *cursor = c;
            ++cursor;
        }
    }
};
struct Level
{
    u64 count;
    bool array;
};
struct Stack
{
    void* allocator;
    void* owner;
    Level* begin;
    Level* top;
    Level* end;
};
struct Writer
{
    Stream* out;
    Stack stack;
    u64 reserved;
    int precision;
    bool root;

    template<bool dynamicValue = false>
    FORCEINLINE void prefix()
    {
        if (stack.top != stack.begin)
        {
            Level* level = stack.top - 1;
            if (level->count)
            {
                if (dynamicValue)
                {
                    auto stream = reinterpret_cast<Stream*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(out))));
                    if (level->array)
                        stream->put(',');
                    else
                        stream->put((level->count & 1) == 0 ? ',' : ':');
                }
                else if (level->array)
                    out->put(',');
                else
                    out->put((level->count & 1) == 0 ? ',' : ':');
            }
            ++level->count;
        }
        else
            root = true;
    }
};

struct Arena
{
    byte* begin;
    byte* end;
    byte memory[2048];
    Arena() : begin(memory), end(memory + sizeof(memory)) {}
};

extern "C" bool JsonWriter_StartObject(Writer*);
extern "C" void WriteRequestNonce_1401F3C30(Writer*, int);
extern "C" bool JsonWriter_Int32(Writer*, int);
extern "C" void WriteJsonString_1401F5D50(Writer*, const char*, int);
extern "C" void SizedDelete_14117FCF0(void*, size_t);

static FORCEINLINE void WriteStringValue(Writer& writer, const char* value)
{
    const char* end = value;
    while (*reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(end)))))
        ++end;
    writer.prefix();
    WriteJsonString_1401F5D50(&writer, value, static_cast<int>(end - value));
}

extern "C" int g_ProcessID_14B3776FC;
extern "C" bool JsonWriter_Int64(Writer*, s64);
extern "C" void JsonString_1401F5CC0(Writer*, const char*, int);
extern "C" void Grow_1401F33A0(Stack*);

struct Activity
{
    const char* state;
    const char* details;
    s64 start, end;
    const char* largeImage;
    const char* largeText;
    const char* smallImage;
    const char* smallText;
    const char* partyId;
    int partySize, partyMax;
    const char* match;
    const char* join;
    const char* spectate;
    bool instance;
};

static FORCEINLINE bool Present(const char* text)
{
    return text && *text;
}

static FORCEINLINE void Key(Writer& writer, const char* key, int size)
{
    writer.prefix();
    WriteJsonString_1401F5D50(&writer, key, size);
}

static FORCEINLINE void StringField(Writer& writer, const char* name, int length, const char* value)
{
    if (Present(value))
    {
        Key(writer, name, length);
        WriteStringValue(writer, value);
    }
}

static FORCEINLINE void SimpleString(Writer& writer, const char* value)
{
    const char* end = value;
    while (*end)
        ++end;
    JsonString_1401F5CC0(&writer, value, int(end - value));
}

static FORCEINLINE void EndObject(Writer& writer)
{
    --writer.stack.top;
    writer.out->put('}');
}
}

// @decomp va=0x1401f3d90 symbol=WriteJsonActivity_1401F3D90 status=cleaned name=WriteJsonActivity subsys=engine_core
extern "C" DECOMP_NOINLINE ptrdiff_t WriteJsonActivity_1401F3D90(char* buffer, size_t, int nonce, int, const Activity* activity)
{
    int pid = g_ProcessID_14B3776FC;
    struct alignas(16) Context
    {
        Writer writer;
        Stream stream;
        Arena arena;
    } frame{{&frame.stream, {&frame.arena, nullptr, nullptr, nullptr, nullptr}, 2048, 324, false},
            {buffer, buffer + 0x4000, buffer}, {}};
    auto& writer = frame.writer;
    JsonWriter_StartObject(&writer);
    WriteRequestNonce_1401F3C30(&writer, nonce);
    Key(writer, "cmd", 3);
    const char* command = "SET_ACTIVITY";
    const char* end = command;
    do
    {
        ++end;
    } while (*end);
    Key(writer, command, int(end - command));
    JsonString_1401F5CC0(&writer, "args", 4);
    JsonWriter_StartObject(&writer);
    Key(writer, "pid", 3);
    JsonWriter_Int32(&writer, pid);
    if (activity)
    {
        JsonString_1401F5CC0(&writer, "activity", 8);
        JsonWriter_StartObject(&writer);
        StringField(writer, "state", 5, activity->state);
        StringField(writer, "details", 7, activity->details);
        if (activity->start || activity->end)
        {
            JsonString_1401F5CC0(&writer, "timestamps", 10);
            JsonWriter_StartObject(&writer);
            if (activity->start)
            {
                Key(writer, "start", 5);
                JsonWriter_Int64(&writer, activity->start);
            }
            if (activity->end)
            {
                Key(writer, "end", 3);
                JsonWriter_Int64(&writer, activity->end);
            }
            EndObject(writer);
        }
        if (Present(activity->largeImage) || Present(activity->largeText) ||
            Present(activity->smallImage) || Present(activity->smallText))
        {
            JsonString_1401F5CC0(&writer, "assets", 6);
            JsonWriter_StartObject(&writer);
            StringField(writer, "large_image", 11, activity->largeImage);
            StringField(writer, "large_text", 10, activity->largeText);
            StringField(writer, "small_image", 11, activity->smallImage);
            StringField(writer, "small_text", 10, activity->smallText);
            EndObject(writer);
        }
        if (Present(activity->partyId) || activity->partySize || activity->partyMax)
        {
            JsonString_1401F5CC0(&writer, "party", 5);
            JsonWriter_StartObject(&writer);
            StringField(writer, "id", 2, activity->partyId);
            if (activity->partySize && activity->partyMax)
            {
                JsonString_1401F5CC0(&writer, "size", 4);
                writer.prefix();
                Stack& stack = writer.stack;
                if (stack.top + 1 > stack.end)
                    Grow_1401F33A0(&stack);
                Level* level = stack.top++;
                level->count = 0;
                level->array = true;
                writer.out->put('[');
                JsonWriter_Int32(&writer, activity->partySize);
                JsonWriter_Int32(&writer, activity->partyMax);
                --stack.top;
                writer.out->put(']');
            }
            EndObject(writer);
        }
        if (Present(activity->match) || Present(activity->join) || Present(activity->spectate))
        {
            JsonString_1401F5CC0(&writer, "secrets", 7);
            JsonWriter_StartObject(&writer);
            const char* match = activity->match;
            if (Present(match))
            {
                Key(writer, "match", 5);
                SimpleString(writer, match);
            }
            const char* join = activity->join;
            if (Present(join))
            {
                JsonString_1401F5CC0(&writer, "join", 4);
                SimpleString(writer, join);
            }
            const char* spectate = activity->spectate;
            if (Present(spectate))
            {
                JsonString_1401F5CC0(&writer, "spectate", 8);
                SimpleString(writer, spectate);
            }
            EndObject(writer);
        }
        const char* key = "instance";
        const char* last = key;
        do
        {
            ++last;
        } while (*last);
        JsonString_1401F5CC0(&writer, key, int(last - key));
        bool instance = activity->instance;
        writer.prefix<true>();
        if (instance)
        {
            writer.out->put('t');
            writer.out->put('r');
            writer.out->put('u');
            writer.out->put('e');
        }
        else
        {
            writer.out->put('f');
            writer.out->put('a');
            writer.out->put('l');
            writer.out->put('s');
            writer.out->put('e');
        }
        EndObject(writer);
    }
    EndObject(writer);
    EndObject(writer);
    const ptrdiff_t length = frame.stream.cursor - frame.stream.begin;
    SizedDelete_14117FCF0(writer.stack.owner, sizeof(Arena));
    return length;
}
} // namespace src_m10

// --- Merged from zq2e_json_messages.cpp ---
namespace src_m11 {
namespace
{
struct Stream
{
    char* begin;
    char* end;
    char* cursor;

    FORCEINLINE void put(char c)
    {
        if (cursor < end)
        {
            *cursor = c;
            ++cursor;
        }
    }
};
struct Level
{
    u64 count;
    bool array;
};
struct Stack
{
    void* allocator;
    void* owner;
    Level* begin;
    Level* top;
    Level* end;
};
struct Writer
{
    Stream* out;
    Stack stack;
    u64 reserved;
    int precision;
    bool root;

    template<bool dynamicValue = false>
    FORCEINLINE void prefix()
    {
        if (stack.top != stack.begin)
        {
            Level* level = stack.top - 1;
            if (level->count)
            {
                if (dynamicValue)
                {
                    auto stream = reinterpret_cast<Stream*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(out))));
                    if (level->array)
                        stream->put(',');
                    else
                        stream->put((level->count & 1) == 0 ? ',' : ':');
                }
                else if (level->array)
                    out->put(',');
                else
                    out->put((level->count & 1) == 0 ? ',' : ':');
            }
            ++level->count;
        }
        else
            root = true;
    }
};

struct Arena
{
    byte* begin;
    byte* end;
    byte memory[2048];
    Arena() : begin(memory), end(memory + sizeof(memory)) {}
};

extern "C" bool JsonWriter_StartObject(Writer*);
extern "C" void WriteRequestNonce_1401F3C30(Writer*, int);
extern "C" bool JsonWriter_Int32(Writer*, int);
extern "C" void WriteJsonString_1401F5D50(Writer*, const char*, int);
extern "C" void SizedDelete_14117FCF0(void*, size_t);

static FORCEINLINE void WriteStringValue(Writer& writer, const char* value)
{
    const char* end = value;
    while (*reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(end)))))
        ++end;
    writer.prefix<true>();
    WriteJsonString_1401F5D50(&writer, value, static_cast<int>(end - value));
}
}

// @decomp va=0x1401f4e40 symbol=WriteJsonClientVersion_1401F4E40 status=cleaned name=WriteJsonClientVersion subsys=engine_core
extern "C" DECOMP_NOINLINE ptrdiff_t WriteJsonClientVersion_1401F4E40(char* buffer, size_t, int, const char* client)
{
    struct alignas(16) Context
    {
        Writer writer;
        Stream stream;
        Arena arena;
        Context(char* data)
            : writer{&stream, {&arena, nullptr, nullptr, nullptr, nullptr}, 2048, 324, false},
              stream{data, data + 0xfff8, data}
        {}
    } frame(buffer);
    auto& writer = frame.writer;
    auto& stream = frame.stream;
    JsonWriter_StartObject(&writer);
    writer.prefix();
    WriteJsonString_1401F5D50(&writer, "v", 1);
    JsonWriter_Int32(&writer, 1);
    writer.prefix();
    WriteJsonString_1401F5D50(&writer, "client_id", 9);
    WriteStringValue(writer, client);

    --writer.stack.top;
    writer.out->put('}');
    const ptrdiff_t length = stream.cursor - stream.begin;
    SizedDelete_14117FCF0(writer.stack.owner, sizeof(Arena));
    return length;
}

namespace
{
template<bool Subscribe>
static FORCEINLINE ptrdiff_t WriteSubscription(char* buffer, int nonce, const char* event)
{
    struct alignas(16) Context
    {
        Writer writer;
        Stream stream;
        Arena arena;
    } frame{{&frame.stream, {&frame.arena, nullptr, nullptr, nullptr, nullptr}, 2048, 324, false},
            {buffer, buffer + 0x4000, buffer}, {}};
    auto& writer = frame.writer;
    auto& stream = frame.stream;
    JsonWriter_StartObject(&writer);
    WriteRequestNonce_1401F3C30(&writer, nonce);

    writer.prefix();
    WriteJsonString_1401F5D50(&writer, "cmd", 3);
    const char* command = Subscribe ? "SUBSCRIBE" : "UNSUBSCRIBE";
    const char* commandEnd = command;
    do
    {
        ++commandEnd;
    } while (*commandEnd);
    writer.prefix();
    WriteJsonString_1401F5D50(&writer, command, int(commandEnd - command));

    writer.prefix();
    WriteJsonString_1401F5D50(&writer, "evt", 3);
    WriteStringValue(writer, event);

    --writer.stack.top;
    writer.out->put('}');
    const ptrdiff_t length = stream.cursor - stream.begin;
    SizedDelete_14117FCF0(writer.stack.owner, sizeof(Arena));
    return length;
}
}

// @decomp va=0x1401f50b0 symbol=WriteEventSubscription_1401F50B0 status=cleaned name=WriteEventSubscription subsys=engine_core
extern "C" DECOMP_NOINLINE ptrdiff_t WriteEventSubscription_1401F50B0(char* buffer, size_t, int nonce, const char* event)
{
    return WriteSubscription<true>(buffer, nonce, event);
}

// @decomp va=0x1401f53a0 symbol=WriteEventUnsubscription_1401F53A0 status=cleaned name=WriteEventUnsubscription subsys=engine_core
extern "C" DECOMP_NOINLINE ptrdiff_t WriteEventUnsubscription_1401F53A0(char* buffer, size_t, int nonce, const char* event)
{
    return WriteSubscription<false>(buffer, nonce, event);
}

// @decomp va=0x1401f5690 symbol=WriteJsonJoinReply_1401F5690 status=cleaned name=WriteJsonJoinReply subsys=engine_core
extern "C" DECOMP_NOINLINE ptrdiff_t WriteJsonJoinReply_1401F5690(char* buffer, size_t, const char* user, bool, int nonce)
{
    struct alignas(16) Context
    {
        Writer writer;
        Stream stream;
        Arena arena;
        Context(char* data)
            : writer{&stream, {&arena, nullptr, nullptr, nullptr, nullptr}, 2048, 324, false},
              stream{data, data + 0x4000, data}
        {}
    } frame(buffer);
    auto& writer = frame.writer;
    auto& stream = frame.stream;
    JsonWriter_StartObject(&writer);

    writer.prefix();
    WriteJsonString_1401F5D50(&writer, "cmd", 3);
    const char* command = "CLOSE_ACTIVITY_JOIN_REQUEST";
    const char* commandEnd = command;
    do
    {
        ++commandEnd;
    } while (*commandEnd);
    writer.prefix();
    WriteJsonString_1401F5D50(&writer, command, int(commandEnd - command));

    writer.prefix();
    WriteJsonString_1401F5D50(&writer, "args", 4);
    JsonWriter_StartObject(&writer);

    writer.prefix();
    WriteJsonString_1401F5D50(&writer, "user_id", 7);
    WriteStringValue(writer, user);

    --writer.stack.top;
    writer.out->put('}');
    WriteRequestNonce_1401F3C30(&writer, nonce);
    --writer.stack.top;
    writer.out->put('}');

    const ptrdiff_t length = stream.cursor - stream.begin;
    SizedDelete_14117FCF0(writer.stack.owner, sizeof(Arena));
    return length;
}
} // namespace src_m11

// --- Merged from zq2e_model_cache_resources.cpp ---
namespace src_m12 {
namespace
{
struct IMemAlloc
{
    virtual void Reserved0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void Reserved2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void Reserved4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" IMemAlloc* g_Allocator_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

template<typename T>
struct UtlMem
{
    T* m_pMemory;           // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    FORCEINLINE void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                IMemAlloc* a = g_Allocator_14D40B538;
                if (!a)
                {
                    a = CreateGlobalMemAlloc_140462930();
                    g_Allocator_14D40B538 = a;
                }
                a->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct Tree
{
    void* root;
    UtlMem<byte> storage;
    byte reserved[0x10];
};

struct CacheVector
{
    UtlMem<byte> storage;
    int count;
    int padding;

    FORCEINLINE void Purge()
    {
        count = 0;
        storage.Purge();
        storage.Purge();
    }
};

struct ModelCacheResources
{
    const void* methods;
    Tree tree;
    byte lock[0x38];
    CacheVector pending;
    CacheVector objects;
    byte reserved[8];
    CacheVector handles;
};

extern "C" __declspec(dllimport) void DeleteCriticalSection(void*);
extern "C" void TreeFreeValues_1401E99F0(Tree*);
extern "C" void PurgeTree_1401E9BB0(Tree*);
extern "C" const byte g_ResourceMethods_141324A78[];
}

// @decomp va=0x1401e39b0 symbol=DestroyModelCacheResources_1401E39B0 status=cleaned name=DestroyModelCacheResources subsys=engine_core
extern "C" DECOMP_NOINLINE void DestroyModelCacheResources_1401E39B0(ModelCacheResources* __restrict resources)
{
    resources->handles.Purge();
    resources = reinterpret_cast<ModelCacheResources*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(resources))));
    resources->objects.Purge();
    resources->pending.Purge();
    DeleteCriticalSection(resources->lock);
    TreeFreeValues_1401E99F0(&resources->tree);
    PurgeTree_1401E9BB0(&resources->tree);
    PurgeTree_1401E9BB0(&resources->tree);
    resources->tree.storage.Purge();
    resources->methods = g_ResourceMethods_141324A78;
}
} // namespace src_m12

// --- Merged from zq2e_pump.cpp ---
namespace src_m13 {
#define WIN32_LEAN_AND_MEAN

namespace
{
struct Setting
{
    byte pad[0x6c];
    int value;
};
struct Input
{
    struct Methods
    {
        void* slots[17];
        void (*Dispatch)(Input*, void (*)(void*));
    }* methods;
};
struct Button
{
    u64 reserved;
    u64 binding;
    u64 unknown;
    unsigned downTime;
    byte flags[6];
    bool held;
};
struct Event
{
    u64 binding;
    int button;
    bool held;
};
static_assert(sizeof(Button) == 40, "Button size");
extern "C" Setting* g_Setting_141743FE8;
extern "C" void (*g_Pump_14C1DF310)();
extern "C" Input* g_Input_14D40B380;
extern "C" void HandleEvent_140298120(void*);
extern "C" unsigned Milliseconds_140466C70();
extern "C" u16 g_Count_14B37C970;
extern "C" int g_Active_14B37CA70[];
extern "C" Button g_Buttons_160676EE0[];
extern "C" void SendEvent_1402427A0(Event*);
}

// @decomp va=0x1403433d0 symbol=EngineAPI_PumpMessages_1403433D0 status=cleaned name=CEngineAPI::PumpMessages subsys=engine_core
extern "C" DECOMP_NOINLINE void EngineAPI_PumpMessages_1403433D0()
{
    MSG msg;
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE))
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    if (g_Setting_141743FE8->value)
        g_Pump_14C1DF310();
    g_Input_14D40B380->methods->Dispatch(g_Input_14D40B380, HandleEvent_140298120);
    unsigned now = Milliseconds_140466C70();
    for (int i = 0; i < g_Count_14B37C970; ++i)
    {
        int index = g_Active_14B37CA70[i];
        auto& button = g_Buttons_160676EE0[index];
        Event event = {};
        float delay = index == 121 ? 1.0f : 0.2f;
        if (!button.held && (now - g_Buttons_160676EE0[index].downTime) * 0.001f >= delay)
        {
            event.binding = g_Buttons_160676EE0[index].binding;
            event.button = index;
            event.held = true;
            SendEvent_1402427A0(&event);
            g_Buttons_160676EE0[index].held = true;
        }
    }
}
} // namespace src_m13

// --- Merged from zq2e_resource_cleanup.cpp ---
namespace src_m14 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void EnterCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(_RTL_CRITICAL_SECTION*);

namespace
{
struct Allocator;
struct AllocatorMethods
{
    void* slots[5];
    void (*Free)(Allocator*, void*);
};
struct Allocator
{
    AllocatorMethods* methods;
};

struct Resource
{
    void* data;
    byte reserved[8];
    byte handle[0x40];
};
static_assert(sizeof(Resource) == 0x50, "Resource size");

struct ResourceNode
{
    Resource* resource;
    u16 previous;
    u16 next;
    unsigned flags;
};
struct ResourceList
{
    ResourceNode* data;
    size_t capacity;
    ptrdiff_t grow;
    u16 head;
    u16 tail;
    u16 free;
    u16 allocated;
    u16 count;
    u16 last;
    ResourceNode* elements;
};

struct HandleManager
{
    struct Methods
    {
        void* reserved;
        void (*Release)(HandleManager*);
        void* pad[78];
        void (*ReleaseHandle)(HandleManager*, byte*);
    }* methods;
};
struct Services;
struct ServicesMethods
{
    void* slots[126];
    HandleManager* (*GetManager)(Services*);
};
struct Services
{
    ServicesMethods* methods;
};

struct Model
{
    byte reserved[0x150];
    u16 resourceIndex;
};
struct ModelInfo;
struct ModelInfoMethods
{
    void* slots[8];
    Model* (*FindModel)(ModelInfo*, const char*);
};
struct ModelInfo
{
    ModelInfoMethods* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" Services* g_ResourceServices_14D40B378;
extern "C" ResourceList g_Resources_1417314F0;
extern "C" _RTL_CRITICAL_SECTION g_ResourceLock_15FA45CD8;
extern "C" int* g_ModelTable_141740D58;
extern "C" ModelInfo g_ModelInfo_14173B210;
extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" void ClearRegistry_1402236B0();
extern "C" void FormatModelName_140222150(char*, const char*, ...);

static FORCEINLINE void Destroy(Resource* resource)
{
    Allocator* allocator = g_Allocator_14D40B538;
    void* data = resource->data;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc();
    allocator->methods->Free(allocator, data);

    Services* services = g_ResourceServices_14D40B378;
    resource->data = nullptr;
    union { HandleManager* manager; u64 managerBits; };
    manager = services->methods->GetManager(services);
    manager->methods->ReleaseHandle(manager, resource->handle);
    manager->methods->Release(manager);
    Delete_14117FCF0(resource, sizeof(Resource));
}
}

// @decomp va=0x1401f9cb0 symbol=ClearRegisteredResources_1401F9CB0 status=cleaned name=ClearRegisteredResources subsys=engine_core
extern "C" DECOMP_NOINLINE void ClearRegisteredResources_1401F9CB0()
{
    EnterCriticalSection(&g_ResourceLock_15FA45CD8);
    const u16 invalid = 0xffff;
    u16 index = g_Resources_1417314F0.head;
    while (index != invalid)
    {
        Resource* resource = g_Resources_1417314F0.data[index].resource;
        index = g_Resources_1417314F0.data[index].next;
        if (resource)
            Destroy(resource);
    }

    ClearRegistry_1402236B0();
    if (g_Resources_1417314F0.grow >= 0)
    {
        ResourceNode* data = g_Resources_1417314F0.data;
        if (data)
        {
            Allocator* allocator = g_Allocator_14D40B538;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                g_Allocator_14D40B538 = allocator;
                data = g_Resources_1417314F0.data;
            }
            allocator->methods->Free(allocator, data);
            g_Resources_1417314F0.data = nullptr;
        }
        g_Resources_1417314F0.capacity = 0;
    }
    g_Resources_1417314F0.elements = g_Resources_1417314F0.data;
    g_Resources_1417314F0.free = invalid;
    g_Resources_1417314F0.count = 0;
    g_Resources_1417314F0.last = invalid;

    for (int model = 1; model < *g_ModelTable_141740D58; ++model)
    {
        char name[8];
        FormatModelName_140222150(name, "*%i", model);
        g_ModelInfo_14173B210.methods->FindModel(&g_ModelInfo_14173B210, name)->resourceIndex = 0;
    }
    LeaveCriticalSection(&g_ResourceLock_15FA45CD8);
}
} // namespace src_m14

// --- Merged from zq2e_set_binding.cpp ---
namespace src_m15 {
namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Memory
{
    virtual void Reserved() = 0;
    virtual char* Allocate(size_t size) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};
struct MemoryMethods { void* pad; char* (*Allocate)(Memory*, size_t); };
struct Binding
{
    char* command[2];
    int pad;
    int down;
    byte rest[12];
    bool released;
};
struct ButtonEvent { int type, tick, button, data, data2; };
extern "C"
{
    extern Binding Bindings_160676EE0[];
    extern Memory* Allocator_14D40B538;
    extern Object* Input_14D40B380;
    extern Object* Listener_14B37C3C0;
    extern bool Dirty_1606865D4;
    Memory* GetAllocator_140462930();
    void Dispatch_140242970(ButtonEvent*, int);
    char* Copy_1411BD6D0(char*, const char*, size_t);
}
static FORCEINLINE Memory* Allocator()
{
    if (!Allocator_14D40B538)
        Allocator_14D40B538 = GetAllocator_140462930();
    return Allocator_14D40B538;
}
}

// @decomp va=0x1402405c0 symbol=SetKeyBinding_1402405C0 status=cleaned name=SetKeyBinding subsys=engine_core
extern "C" DECOMP_NOINLINE void SetKeyBinding_1402405C0(int key, const char* text, int slot)
{
    if (key == -1)
        return;
    char** ptr = &Bindings_160676EE0[key].command[slot];
    if (Bindings_160676EE0[key].down)
    {
        ButtonEvent event;
        event.type = 1;
        event.tick = Call<0x60, int>(Input_14D40B380);
        event.button = key;
        event.data = event.data2 = 0;
        Dispatch_140242970(&event, true);
        Bindings_160676EE0[key].released = true;
    }
    union { char* old; u64 oldBits; };
    old = *ptr;
    if (old)
    {
        if (!strcmp(old, text))
            return;
        Allocator()->Free(old);
        *ptr = nullptr;
    }
    _ReadWriteBarrier();
    size_t size = strlen(text);
    Memory* memory = Allocator();
    int length = int(size);
    s64 capacity = static_cast<s64>(length) + 1;
    char* copy = (*reinterpret_cast<MemoryMethods**>(memory))->Allocate(
        reinterpret_cast<Memory*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(memory)))), capacity);
    Copy_1411BD6D0(copy, text, capacity);
    if (capacity > 0)
        copy[_mm_cvtsi128_si64(_mm_cvtsi64_si128(capacity)) - 1] = 0;
    auto* listener = Listener_14B37C3C0;
    copy[length] = 0;
    *ptr = copy;
    Dirty_1606865D4 = true;
    if (listener)
    {
        using Fn = void (*)(Object*, int, const char*, char*);
        auto notify = reinterpret_cast<Fn*>(listener->methods);
        notify[0x290 / 8](Listener_14B37C3C0, key, Call<0xc8, const char*>(Input_14D40B380, key), copy);
    }
}
} // namespace src_m15

// --- Merged from zq2e_voice_capture_queue.cpp ---
namespace src_m16 {
#define WIN32_LEAN_AND_MEAN

namespace
{
struct VoiceSetting
{
    byte pad[0x6c];
    int enabled;
};
extern "C"
{
    int ReadCapture_1402A4F30(void*, byte*, int);
    extern bool g_VoiceBlocked_16705BA59;
    extern VoiceSetting* g_VoiceSetting_141746298;
    extern int g_ClientState_14180A128;
    extern CRITICAL_SECTION g_VoiceLock_16069FC88;
    extern volatile size_t g_Written_14B3836C0;
    extern volatile size_t g_Read_14B3836C8;
    extern byte g_Samples_14B3836D0[32768];
}

FORCEINLINE size_t Available()
{
    return 32768 - size_t(static_cast<unsigned short>(g_Written_14B3836C0 - g_Read_14B3836C8));
}
}

// @decomp va=0x1402a4b00 symbol=QueueCapturedVoice status=cleaned name=QueueCapturedVoice subsys=engine_core
extern "C" DECOMP_NOINLINE void QueueCapturedVoice(void* capture)
{
    if (!capture)
        return;

    byte input[44102];
    int samples = ReadCapture_1402A4F30(capture, input, sizeof(input));
    if (g_VoiceBlocked_16705BA59 || !g_VoiceSetting_141746298->enabled || g_ClientState_14180A128 != 8)
        return;

    size_t bytes = samples * sizeof(short);
    EnterCriticalSection(&g_VoiceLock_16069FC88);
    size_t available = Available();
    if (bytes > available)
    {
        size_t used = g_Written_14B3836C0 - g_Read_14B3836C8;
        g_Read_14B3836C8 = (g_Read_14B3836C8 + used) & 65535;
        (void)g_Read_14B3836C8;
    }

    // The counters wrap at twice the ring size to distinguish full from empty.
    size_t remaining = Available();
    union { size_t start; s64 offset; };
    start = g_Written_14B3836C0;
    size_t total = bytes <= remaining ? bytes : remaining;
    start &= 32767;
    union { size_t first; s64 length; };
    size_t second;
    union { size_t end; s64 limit; };
    end = total + start;
    byte* wrap = nullptr;
    if (end > 32768)
    {
        first = 32768 - _mm_cvtsi128_si64(_mm_cvtsi64_si128(start));
        second = total - first;
    }
    else
    {
        first = total;
        second = 0;
    }
    if (end > 32768)
        wrap = g_Samples_14B3836D0;
    memcpy(g_Samples_14B3836D0 + start, input, first);
    if (second)
        memcpy(wrap, input + first, second);
    g_Written_14B3836C0 = (g_Written_14B3836C0 + total) & 65535;
    (void)g_Written_14B3836C0;
    LeaveCriticalSection(&g_VoiceLock_16069FC88);
}
} // namespace src_m16

// --- Merged from zq2r_page_usage.cpp ---
namespace src_m17 {
// Count committed bytes in the 16 KB page pools.


namespace
{
struct PageBucket
{
    byte pad[20];
    int count;
    byte reserved[72];
};

struct PagePools
{
    byte pad[0x420];
    PageBucket buckets[34];
};
}

// @decomp va=0x14045f9c0 symbol=CountPoolBytes_14045F9C0 status=cleaned name=CountPoolBytes_14045F9C0 subsys=engine_core
extern "C" DECOMP_NOINLINE void CountPoolBytes_14045F9C0(const PagePools* pools, s64* total, s64* __restrict unused)
{
    *unused = 0;
    s64 size = 0;
    // Visit buckets 12 through 33, then wrap to buckets 0 through 11.
    for (int i = 0; i < 34; ++i)
        size += pools->buckets[(i + 12) - 34 * (i / 22)].count << 14;
    *total = size;
}
} // namespace src_m17

// --- Merged from zqec_addresses25.cpp ---
namespace src_m18 {
// Engine core: grows a record vector and inserts uninitialized elements at an index.

namespace
{
struct Record
{
    int type;
    byte address[16];
    u16 port;
    byte pad;
    byte flags;
    byte other[24];
    void* ptr;
    bool active;
    s64 limit;
    s64 size;
    byte tail[56];
};
static_assert(sizeof(Record) == 0x88, "Record size");

struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static VectorAllocator* g_pMemAlloc_14D40B538;
extern "C" VectorAllocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <size_t ElemSize>
struct TailStorage
{
    Record* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (Record*)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (Record*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct TailVector
{
    TailStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                                      // +0x18

    FORCEINLINE void ReserveTail(s32 elem, s32 num)
    {
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
    }

};

static TailVector<sizeof(Record)> g_Records_160697C88;
}

// @decomp va=0x14026c0e0 symbol=InsertRecords_14026C0E0 status=cleaned name=InsertRecords subsys=engine_core
extern "C" int InsertRecords_14026C0E0(void*, int index, int n)
{
    auto* list = &g_Records_160697C88;
    if (!n)
        return index;
    list->ReserveTail(list->m_Size, n);
    Record* data = list->m_Memory.m_pMemory;
    list->m_Size += n;
    s64 remain = list->m_Size - index - n;
    if (remain > 0 && n > 0)
    {
        memmove(data + (index + n), data + index, remain * sizeof(Record));
    }
    for (int i = 0; i < n; ++i)
    {
        Record& rec = list->m_Memory.m_pMemory[index + i];
        memset(rec.address, 0, sizeof(rec.address));
        rec.port = 0;
        rec.flags = 0;
        rec.type = 2;
        rec.active = false;
        rec.ptr = nullptr;
        rec.limit = -1;
        rec.size = 0;
    }
    return index;
}
} // namespace src_m18

// --- Merged from zqec_angles24.cpp ---
namespace src_m19 {
// Engine core: normalizes and processes entity angle updates.

namespace
{
struct Sample { float yaw, time; };

struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static VectorAllocator* g_pMemAlloc_14D40B538;
extern "C" VectorAllocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <size_t ElemSize>
struct TailStorage
{
    Sample* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (Sample*)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (Sample*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct TailVector
{
    TailStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                                      // +0x18

    FORCEINLINE void ReserveTail(s32 elem, s32 num)
    {
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
    }

};

struct Client
{
    byte pad[0x2f4];
    float time;
    byte other[0x18cbc - 0x2f8];
    int frame;
    byte reserved[0x18d28 - 0x18cc0];
    TailVector<8> samples;
    float yaw;
};
struct Message
{
    byte pad[0x20];
    bool relative;
    float angles[3];
    int sequence, flags;
};
struct View
{
    struct Methods
    {
        void* slots[56];
        void (*Set)(View*, float*, int, int, int, int);
    }* methods;
};
extern "C" View g_View_1417304E8;
}

// @decomp va=0x14028e600 symbol=ProcessAngles_14028E600 status=cleaned name=ProcessAngles subsys=engine_core
extern "C" bool ProcessAngles_14028E600(Client* __restrict client, Message* msg)
{
    for (int i = 0; i < 3; ++i)
        if (msg->angles[i] > 180.f)
            msg->angles[i] -= 360.f;
    if (msg->relative)
    {
        client->yaw += msg->angles[1];
        Sample sample = { client->yaw, client->time };
        _ReadWriteBarrier();
        int index = _mm_cvtsi128_si32(_mm_cvtsi32_si128(client->samples.m_Size));
        client->samples.ReserveTail(index, 1);
        Sample* dest = client->samples.m_Memory.m_pMemory;
        ++client->samples.m_Size;
        dest[index] = sample;
    }
    else
        g_View_1417304E8.methods->Set(&g_View_1417304E8, msg->angles, 0, msg->sequence, client->frame + 1, msg->flags);
    return true;
}
} // namespace src_m19

// --- Merged from zqec_avi63.cpp ---
namespace src_m20 {
namespace
{
struct Movie;
struct Info
{
    unsigned pad[5];
    unsigned width, height, scale, rate;
    byte tail[72];
};
struct Texture
{
    struct Methods
    {
        void* pad[16];
        void (*Attach)(Texture*, Movie*, bool);
        void (*Download)(Texture*, void*, int, int);
    }* methods;
};
struct Movie
{
    void* methods;
    void* material;
    void* pad;
    Texture* texture;
    void* file;
    void* stream;
    void* frame;
    int width, height, fps, length;
};
struct FS
{
    struct Methods
    {
        void* pad[17];
        const char* (*FullPath)(FS*, const char*, const char*, char*, size_t, int, void*);
    }* methods;
};
struct Materials
{
    struct Methods
    {
        void* pad[103];
        void* (*Find)(Materials*, const char*, const char*, int, bool, const char*);
    }* methods;
};
extern "C"
{
extern FS* g_Files_14D40B390;
extern Materials* g_Materials_14D40B378;
int Format_14047CBE0(char*, size_t, const char*, ...);
char* Cat_1411C1A80(char*, const char*, size_t);
extern int (*Open_1412960F8)(void**, const char*, unsigned, void*);
extern int (*Info_1412960D0)(void*, Info*, int);
extern int (*Length_1412960E8)(void*);
void Set_14032C440(void**, void*);
void Create_14032C590(Texture**, const char*, int, int, int, int, int);
void Material_1402AAAD0(Movie*, const char*);
void Stream_1402AAD90(Movie*);
}
static FORCEINLINE void DefaultExtension(char *path)
{
    size_t length = strlen(path);
    const char *p = path + length - 1;
    while (*p != '\\' && *p != '/' && p > path)
    {
        if (*p == '.')
            return;
        --p;
    }
    size_t count = length + 4 < 512 ? 4 : 511 - length;
    _ReadWriteBarrier();
    if (count)
        Cat_1411C1A80(path, ".avi", count)[511] = 0;
}
}

// @decomp va=0x1402aa850 symbol=OpenMovie_1402AA850 status=cleaned name=sub_1402aa850 subsys=engine_core
extern "C" DECOMP_NOINLINE bool OpenMovie_1402AA850(Movie* movie, const char* material, const char* file, const char* path)
{
    char relative[512], full[512];
    Format_14047CBE0(relative, sizeof(relative), "%s", file);
    DefaultExtension(relative);
    g_Files_14D40B390->methods->FullPath(g_Files_14D40B390, relative, path, full, sizeof(full), 0, nullptr);
    if (Open_1412960F8(&movie->file, full, 0, nullptr))
    {
        auto* mats = g_Materials_14D40B378;
        movie->width = 64;
        movie->height = 64;
        movie->fps = 1;
        movie->length = 1;
        Set_14032C440(&movie->material, mats->methods->Find(mats, "error", nullptr, 10, true, nullptr));
        return false;
    }
    Info info;
    Info_1412960D0(movie->file, &info, sizeof(info));
    movie->width = info.width;
    movie->height = info.height;
    movie->fps = int(float(info.rate) / float(info.scale) + 0.5f);
    int width = 1;
    while (width < movie->width)
        width *= 2;
    int height = 1;
    while (height < movie->height)
        height *= 2;
    Create_14032C590(&movie->texture, material, 14, width, height, 0, 0x4090c);
    movie->texture->methods->Attach(movie->texture, movie, true);
    Material_1402AAAD0(movie, material);
    Stream_1402AAD90(movie);
    movie->length = Length_1412960E8(movie->stream) < 0 ? 0 : Length_1412960E8(movie->stream);
    movie->texture->methods->Download(movie->texture, nullptr, 0, 0);
    return true;
}
} // namespace src_m20

// --- Merged from zqec_boot32.cpp ---
namespace src_m21 {
// Emits PIN telemetry boot_start and boot_end events with elapsed boot duration.

namespace BootEvents
{

struct SQRefCounted
{
    virtual void Dtor0() = 0;
    virtual void Release() = 0;
    u32 m_nRefCount; // +0x08
};

struct SQString : SQRefCounted
{
    u8    pad0c[0x14];
    void* m_pSharedState; // +0x28
};

struct SQObject
{
    u32   m_Type;   // +0x00
    s32   m_Pad04;  // +0x04
    union
    {
        s64           m_Raw64;
        s32           m_nInt;
        SQRefCounted* m_pRef;
    };              // +0x08
};

static_assert(sizeof(SQObject) == 0x10, "SQObject must be 0x10 bytes");

struct SQSharedState
{
    u8       pad00[0x4048];
    void*    m_pStringTable; // +0x4048
    u8       pad4050[0x98];
    SQObject m_Consts;       // +0x40e8
};

struct SQVM
{
    u8             pad00[0x60];
    SQSharedState* m_pSharedState; // +0x60
    u8             pad68[0x10];
    u32            m_nTop;         // +0x78
    u8             pad7c[0x0c];
    SQObject*      m_pStack;       // +0x88
};

extern "C" SQString* SQString_Create_140B34C60(void* pStringTable, const char* pszStr, s32 nLen);
extern "C" void SQ_PushString(SQVM* v, const char* pszStr, s32 nLen);
extern "C" void sq_pushinteger(SQVM* v, s32 nVal);
extern "C" int SQ_NewSlot_141064250(SQVM* v, s32 idx);

FORCEINLINE void AssignObj(SQObject& dst, const SQObject& src)
{
    if (src.m_Type & 0x08000000)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_Type & 0x08000000)
    {
        SQRefCounted* pOld = dst.m_pRef;
        dst = src;
        if (!--pOld->m_nRefCount)
            pOld->Release();
    }
    else
    {
        dst = src;
    }
}

FORCEINLINE void PushObj(SQVM* v, const SQObject& obj)
{
    u32 idx = v->m_nTop;
    v->m_nTop = idx + 1;
    AssignObj(v->m_pStack[idx], obj);
}

FORCEINLINE void PushStringInline(SQVM* v, const char* pszStr)
{
    SQSharedState* ss = v->m_pSharedState;
    SQString* str = SQString_Create_140B34C60(ss->m_pStringTable, pszStr, -1);
    SQObject obj;
    obj.m_Type = 0x08000010;
    obj.m_Pad04 = 0;
    obj.m_pRef = str;
    str->m_pSharedState = ss;
    ++obj.m_pRef->m_nRefCount;
    PushObj(v, obj);
    if (!--obj.m_pRef->m_nRefCount)
        obj.m_pRef->Release();
}

struct ScriptVM
{
    void* methods;
    SQVM* vm;
};
extern "C" ScriptVM* g_Client_14D4151F0;
extern "C" ScriptVM* g_UI_14D4EA680;
extern "C" SQVM* BeginEvent_140275750(const char*, void*, const char*);
extern "C" void DispatchEvent_141055F90(ScriptVM*, int, bool);
extern "C" int g_Paused_16069BDEC;
extern "C" u32 g_Elapsed_16069BDF0;
extern "C" u32 g_Start_16069BDF4;
extern "C" u32 Plat_MSTime();

static FORCEINLINE void Finish(SQVM* vm)
{
    if (vm == g_Client_14D4151F0->vm)
        DispatchEvent_141055F90(g_Client_14D4151F0, 3, false);
    else
        DispatchEvent_141055F90(g_UI_14D4EA680, 4, false);
}

// @decomp va=0x140276160 symbol=BootEnd_140276160 status=cleaned name=Telemetry_BootEnd subsys=engine_core
extern "C" void BootEnd_140276160(const char* reason, void* context)
{
    SQVM* vm = BeginEvent_140275750(reason, context, "boot_end");
    if (!vm)
        return;
    PushStringInline(vm, "end_reason");
    SQ_PushString(vm, reason, -1);
    SQ_NewSlot_141064250(vm, -3);
    PushStringInline(vm, "sdur");
    u32 elapsed = g_Elapsed_16069BDF0;
    if (!g_Paused_16069BDEC)
        elapsed += Plat_MSTime() - g_Start_16069BDF4;
    sq_pushinteger(vm, elapsed / 1000);
    SQ_NewSlot_141064250(vm, -3);
    Finish(vm);
}

// @decomp va=0x140275f30 symbol=BootStart_140275F30 status=cleaned name=Telemetry_BootStart subsys=engine_core
extern "C" void BootStart_140275F30(const char* source, void* context)
{
    SQVM* vm = BeginEvent_140275750(source, context, "boot_start");
    if (!vm)
        return;
    PushStringInline(vm, "source");
    SQ_PushString(vm, source, -1);
    SQ_NewSlot_141064250(vm, -3);
    PushStringInline(vm, "status");
    PushStringInline(vm, "success");
    SQ_NewSlot_141064250(vm, -3);
    Finish(vm);
}
}
} // namespace src_m21

// --- Merged from zqec_bounds34.cpp ---
namespace src_m22 {
// Updates transformed world bounding boxes for scene items from model view and hull bounds.

namespace
{
struct Vector
{
    float x, y, z;
    Vector() = default;
    Vector(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct Bounds
{
    Vector low, high;
};
struct Header
{
    byte pad[0x6c];
    Bounds hull, view;
};
struct Models
{
    struct Methods
    {
        void* pad[13];
        Header* (*Get)(Models*, u16, bool);
    }* methods;
};
struct SpatialIndex
{
    struct Methods
    {
        void* pad[20];
        void (*Update)(SpatialIndex*, u16, Vector*, Vector*);
        void (*Refresh)(SpatialIndex*, u16);
        void (*Finish)(SpatialIndex*);
    }* methods;
};
struct Model
{
    u16 handle;
    byte pad[6];
    u32 transform;
    byte reserved[20];
};
struct Item
{
    u16 id, flags;
    u32 index;
    byte reserved[8];
};
struct Matrix
{
    float m[16];
};
struct Scene
{
    byte pad[0x10];
    Model* models;
    byte pad2[0x10];
    Item* items;
    byte pad3[8];
    Matrix* matrices;
    byte pad4[12];
    u32 count;
};
extern "C" Models* g_Models_14D40B328;
extern "C" SpatialIndex g_Index_14173B210;
extern "C" void TransformBounds_14028F170(Vector*, Vector*, Matrix*, const Vector&, const Vector&);

static FORCEINLINE Vector Lower(const Vector& a, const Vector& b)
{
    return Vector(
        _mm_cvtss_f32(_mm_min_ss(_mm_load_ss(&a.x), _mm_load_ss(&b.x))),
        _mm_cvtss_f32(_mm_min_ss(_mm_load_ss(&a.y), _mm_load_ss(&b.y))),
        _mm_cvtss_f32(_mm_min_ss(_mm_load_ss(&a.z), _mm_load_ss(&b.z))));
}
static FORCEINLINE Vector Upper(const Vector& a, const Vector& b)
{
    return Vector(
        _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&a.x), _mm_load_ss(&b.x))),
        _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&a.y), _mm_load_ss(&b.y))),
        _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&a.z), _mm_load_ss(&b.z))));
}
}

// @decomp va=0x1402911d0 symbol=UpdateBounds_1402911D0 status=cleaned name=Scene_UpdateBounds subsys=engine_core
extern "C" void UpdateBounds_1402911D0(Scene* scene)
{
    for (u32 i = 0, count = scene->count; i < count; ++i)
    {
        Item& item = scene->items[i];
        Model& __restrict model = scene->models[item.index];
        Header* __restrict header = g_Models_14D40B328->methods->Get(g_Models_14D40B328, model.handle, false);
        Bounds box;
        box.low = Lower(header->view.low, header->hull.low);
        box.high = Upper(header->view.high, header->hull.high);
        u32 transform = model.transform;
        u32 index = (transform >> 1) + (transform & 1) * 3 * scene->count;
        Bounds out;
        TransformBounds_14028F170(&out.low, &out.high, scene->matrices + index, box.low, box.high);
        g_Index_14173B210.methods->Update(&g_Index_14173B210, item.id, &out.low, &out.high);
        g_Index_14173B210.methods->Refresh(&g_Index_14173B210, item.id);
    }
    g_Index_14173B210.methods->Finish(&g_Index_14173B210);
}
} // namespace src_m22

// --- Merged from zqec_buffers25.cpp ---
namespace src_m23 {
// Engine core: grows a record vector and inserts uninitialized elements at an index.

namespace
{
struct Record
{
    void* ptr;
    s64 capacity, grow;
    int count;
};
static_assert(sizeof(Record) == 32, "Record size");

struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static VectorAllocator* g_pMemAlloc_14D40B538;
extern "C" VectorAllocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <size_t ElemSize>
struct TailStorage
{
    Record* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (Record*)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (Record*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct TailVector
{
    TailStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                                      // +0x18

    FORCEINLINE void ReserveTail(s32 elem, s32 num)
    {
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
    }

};

static TailVector<sizeof(Record)> g_Records_160676E70;
}

// @decomp va=0x14026c650 symbol=InsertRecords_14026C650 status=cleaned name=InsertRecords subsys=engine_core
extern "C" int InsertRecords_14026C650(void*, int index, int n)
{
    auto* list = &g_Records_160676E70;
    if (!n)
        return index;
    list->ReserveTail(list->m_Size, n);
    Record* data = list->m_Memory.m_pMemory;
    list->m_Size += n;
    s64 remain = list->m_Size - index - n;
    if (remain > 0 && n > 0)
    {
        memmove(data + (index + n), data + index, remain * sizeof(Record));
    }
    for (int i = 0; i < n; ++i)
    {
        Record& rec = list->m_Memory.m_pMemory[index + i];
        rec.ptr = nullptr;
        rec.capacity = 0;
        rec.grow = 0;
        rec.count = 0;
    }
    return index;
}
} // namespace src_m23
