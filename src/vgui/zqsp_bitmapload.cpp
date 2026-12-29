// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Bitmap
{
    void* handle;
    void* color;
    void* mask;
    bool masked;
    byte reserved[7];
    void* palette;
    int width, height;
    byte* pixels;
};
struct Context
{
    void* window;
    void* destination;
    void* reserved;
    void* source;
};
struct View
{
    struct Methods
    {
        void* pad[2];
        Context* (*Get)(View*);
    }* methods;
    FORCEINLINE Context* Get() { return methods->Get(this); }
};
struct Surface
{
    byte pad[0x58];
    View* view;
    byte rest[0x170 - 0x60];
    Bitmap* bitmap;
};
struct BITMAPINFOHEADER_40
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

extern "C"
{
    extern void* (*CreateDIBSection_141296208)(void* hDC, const void* pbmi, u32 usage, void** ppvBits, void* hSection, u32 offset);
    void Warning_140464C60(const char* fmt, ...);
}

static DECOMP_NOINLINE void* CreateDIB_140516380(s32 wide, s32 tall, void* hDC, void* unusedR9, void** outBits)
{
    BITMAPINFOHEADER_40 bmi = {};
    bmi.biSize = sizeof(BITMAPINFOHEADER_40);
    bmi.biWidth = wide;
    bmi.biHeight = -tall;
    bmi.biPlanes = 1;
    bmi.biBitCount = 32;
    bmi.biCompression = 0;

    void* hBmp = CreateDIBSection_141296208(hDC, &bmi, 0, outBits, nullptr, 0);
    if (!hBmp)
        Warning_140464C60("staticCreateBitmapHandle: can't create DIB");
    return hBmp;
}

struct FileSystem
{
    struct Methods
    {
        int (*Read)(FileSystem*, void*, int, void*);
        void* slot;
        void* (*Open)(FileSystem*, const char*, const char*, const char*, unsigned);
        void (*Close)(FileSystem*, void*);
        void* pad[3];
        u64 (*Size)(FileSystem*, void*);
    }* methods;
};
struct Files
{
    void* primary;
    FileSystem api;
};
struct DIB
{
    unsigned size;
    int width, height;
    byte rest[28];
    byte palette[256][4];

};
extern "C" Files* Files_14D40B390;
extern "C" int Format_1401B5A10(char*, size_t, const char*, ...);
extern "C" void* (*GlobalAlloc_141296350)(unsigned, size_t);
extern "C" void* (*GlobalLock_141296338)(void*);
extern "C" int (*GlobalUnlock_141296328)(void*);
extern "C" void* (*GlobalFree_141296348)(void*);
}

// @decomp va=0x140516400 symbol=LoadBitmap_140516400 status=cleaned name=Win32Surface::LoadBitmap subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool LoadBitmap_140516400(Surface* self, Bitmap* image, const char* name)
{
    char path[1024];
    Format_1401B5A10(path, sizeof(path), "%s.bmp", name);
    auto* fs = &Files_14D40B390->api;
    auto* file = fs->methods->Open(fs, path, "rb", nullptr, 0);
    if (!file)
        return false;

    bool loaded = false;
    fs = &Files_14D40B390->api;
    auto size = fs->methods->Size(fs, file);
    u16 header[7];
    fs = &Files_14D40B390->api;
    fs->methods->Read(fs, header, sizeof(header), file);
    if (header[0] == 0x4d42)
    {
        unsigned length = unsigned(size) - sizeof(header);
        unsigned bytes;
        _addcarry_u32(0, length, 0, &bytes);
        auto* block = GlobalAlloc_141296350(0x42, length);
        auto* dib = static_cast<DIB*>(GlobalLock_141296338(block));
        fs = &Files_14D40B390->api;
        fs->methods->Read(fs, dib, bytes, file);
        image->width = dib->width;
        image->height = dib->height;
        image->palette = nullptr;
        image->masked = false;
        auto* output = &image->pixels;
        auto* dc = self->view->Get()->destination;
        image->color = CreateDIB_140516380(image->width, image->height, dc, nullptr, reinterpret_cast<void**>(output));
        for (int y = 0; y < image->height; ++y)
        {
            for (int x = 0; x < image->width; ++x)
            {
                int height = *static_cast<volatile int*>(&image->height);
                int width = image->width;
                // Stored rows run bottom to top. Keep the byte offsets separate.
                int source = (height - y - 1) * width + x;
                int offset = (y * width + x) * 4;
                auto* base = reinterpret_cast<byte*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(dib))));
                u64 pos;
                _addcarry_u64(0, static_cast<s64>(source), 0, &pos);
                s64 index = pos;
                unsigned dest;
                _addcarry_u32(0, offset, 0, &dest);
                offset = int(dest);
                auto* pixel = *output + offset;
                pixel[0] = dib->palette[base[sizeof(DIB) + index]][2];
                pixel[1] = dib->palette[base[sizeof(DIB) + index]][1];
                pixel[2] = dib->palette[base[sizeof(DIB) + index]][0];
                pixel[3] = 255;
            }
        }
        loaded = true;
        GlobalUnlock_141296328(block);
        GlobalFree_141296348(block);
    }
    fs = &Files_14D40B390->api;
    fs->methods->Close(fs, file);
    return loaded;
}
