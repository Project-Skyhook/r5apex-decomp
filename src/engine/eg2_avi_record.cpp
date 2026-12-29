// Source Engine: AVI recording stream creation (CreateAVIStream)

#include "tier0/platform.h"
#include <string.h>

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
