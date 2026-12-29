// @decomp-ltcg
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace
{
struct Buffer
{
    void* data;
    s64 capacity, grow, get, put;
    byte error, flags;
    int tab;
    s64 maximum, offset;
    void (*read)();
    void (*write)();
    unsigned state : 2;
};
struct Device
{
    struct Methods
    {
        void* slots[57];
        void (*Size)(Device*, int*, int*);
    }* methods;
};
struct FS
{
    struct Methods
    {
        void* pad;
        int (*Write)(FS*, void*, s64, void*);
        void* (*Open)(FS*, const char*, const char*, const char*, unsigned);
        void (*Close)(FS*, void*);
        void* pad2;
        int (*Tell)(FS*, void*);
    }* methods;
};
struct Manager { void* pad; FS fs; };
struct Memory
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Memory*, void*);
    }* methods;
};
struct Unused {};
extern "C"
{
extern Device* g_Device_14D40B378;
extern Manager* g_Manager_14171A598;
extern Memory* g_Memory_14D40B538;
extern int g_Quality_14171A08C;
void Read_1401F9930();
void Write_14047F000();
const char* Format_14047CD00(float, int, int);
void Copy_1411BD6D0(char*, const char*, int);
Memory* Init_140462930();
void EncodeImage(Buffer*, int, int, int);
static DECOMP_NOINLINE void Encode_14027FEA0(Unused, Buffer* buffer, int quality, int width, int height)
{
    EncodeImage(buffer, quality, width, height);
}
}
}

// @decomp va=0x1402801c0 symbol=Screenshot_1402801C0 status=matched name=sub_1402801c0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Screenshot_1402801C0(u64 width, const char* filename, int height)
{
    alignas(16) Buffer buffer;
    buffer.data = nullptr;
    buffer.capacity = 0;
    buffer.grow = 0;
    buffer.error = 0;
    buffer.flags = 0;
    buffer.get = 0;
    buffer.put = 0;
    buffer.tab = 0;
    buffer.offset = 0;
    buffer.maximum = 0;
    buffer.read = Read_1401F9930;
    buffer.write = Write_14047F000;
    buffer.state = 0;
    int quality = g_Quality_14171A08C;
    Device* device = (Device*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)g_Device_14D40B378));
    device->methods->Size(device, (int*)&width, &height);
    Encode_14027FEA0({}, &buffer, quality, int(width), height);
    int size = 0;
    void* file = g_Manager_14171A598->fs.methods->Open(&g_Manager_14171A598->fs, filename, "wb", nullptr, 0);
    if (file)
    {
        g_Manager_14171A598->fs.methods->Write(&g_Manager_14171A598->fs, buffer.data, buffer.put, file);
        size = _mm_cvtsi128_si32(_mm_cvtsi32_si128(g_Manager_14171A598->fs.methods->Tell(&g_Manager_14171A598->fs, file)));
        g_Manager_14171A598->fs.methods->Close(&g_Manager_14171A598->fs, file);
    }
    int w, h;
    g_Device_14D40B378->methods->Size(g_Device_14D40B378, &w, &h);
    char raw[64], compressed[64];
    const char* rawSize = Format_14047CD00(float(w * h * 3), 2, 0);
    _ReadWriteBarrier();
    Copy_1411BD6D0(raw, rawSize, 64);
    raw[63] = 0;
    const char* fileSize = Format_14047CD00(float(size), 2, 0);
    _ReadWriteBarrier();
    Copy_1411BD6D0(compressed, fileSize, 64);
    compressed[63] = 0;
    if (buffer.grow >= 0 && buffer.data)
    {
        if (!g_Memory_14D40B538)
            g_Memory_14D40B538 = Init_140462930();
        g_Memory_14D40B538->methods->Free(g_Memory_14D40B538, buffer.data);
    }
}
