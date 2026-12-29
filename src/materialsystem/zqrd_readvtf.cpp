#include "tier0/platform.h"
#include <malloc.h>

namespace
{
struct Buffer
{
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);

    unsigned swap : 1;
    unsigned bigEndian : 1;
};
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

extern "C" bool GetOverflow_1401F9930(Buffer*, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(Buffer*, ptrdiff_t);

struct FileSystem
{
    struct Methods
    {
        void* reserved[14];
        bool (*Read)(FileSystem*, const char*, const char*, Buffer*, s64, s64, void*);
    }* table;
};

struct Image
{
    struct Methods
    {
        void* slots[10];
        bool (*Read)(Image*, Buffer*, bool, int, bool, bool, int);
        void* reserved[5];
        int (*Width)(Image*);
        int (*Height)(Image*);
        int (*Depth)(Image*);
        void* slots2[5];
        int (*Frames)(Image*);
        u32 (*Flags)(Image*);
        void* slots3[32];
        void (*Release)(Image*, bool);
    }* methods;
};
struct Texture
{
    byte pad[8];
    u16 name;
    byte pad2[10];
    u32 flags, state;
    byte reserved[12];
    u16 width, height, depth;
    byte rest[10];
    u16 frames;
};
struct FileInterfaces
{
    void* primary;
    FileSystem files;
};
extern "C" FileInterfaces* g_FS_14D40B390;
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" const char* Name_14047FED0(const u16*);
extern "C" Image* LoadImage_1403D5DC0();

static FORCEINLINE bool IsCube(const u16* symbol)
{
    size_t n = sizeof("env_cubemap");
    const char* cube = "env_cubemap";
    const char* name = Name_14047FED0(symbol);
    u64 delta = (u64)name - (u64)cube;
    while (n--)
    {
        int a = *reinterpret_cast<const char*>(delta + (u64)cube);
        int b = *cube++;
        if (a != b)
        {
            if (unsigned(a - 'a') <= 25)
                a -= 32;
            if (unsigned(b - 'a') <= 25)
                b -= 32;
            if (a != b)
                return false;
        }
        if (!a)
            break;
    }
    return true;
}
}

// @decomp va=0x1403d7b90 symbol=ReadTextureHeader_1403D7B90 status=cleaned name=ReadTextureHeader subsys=rendering
extern "C" DECOMP_NOINLINE void ReadTextureHeader_1403D7B90(Texture* texture)
{
    u32 flags = texture->flags;
    bool file = !(flags & 0x618000) && !(flags & 0x800) && (flags & 0x8800000) != 0x8800000;
    if (!file || (u8(texture->state >> 1) & 1) || IsCube(&texture->name))
        return;

    u32 preserved = texture->flags & 0x80000;
    Image* image = LoadImage_1403D5DC0();
    char filename[256];
    Format_14047CBE0(filename, sizeof(filename), "materials/%s.vtf", Name_14047FED0(&texture->name));
    Buffer buffer;
    buffer.data = static_cast<byte*>(_alloca(0x150));
    buffer.swap = buffer.bigEndian = 0;
    buffer.capacity = 0x150;
    buffer.grow = -1;
    buffer.error = buffer.flags = 0;
    buffer.get = 0;
    buffer.put = 0;
    buffer.tabs = 0;
    buffer.offset = 0;
    buffer.data[0] = 0;
    buffer.maxPut = 0;
    buffer.getOverflow = GetOverflow_1401F9930;
    buffer.putOverflow = PutOverflow_14047F000;
    FileSystem* fs = &g_FS_14D40B390->files;
    if (fs->table->Read(fs, filename, nullptr, &buffer, 0x150, 0, nullptr) &&
        image->methods->Read(image, &buffer, true, 0, false, true, 0))
    {
        texture->width = image->methods->Width(image);
        texture->height = image->methods->Height(image);
        texture->depth = image->methods->Depth(image);
        texture->flags = image->methods->Flags(image) | preserved;
        texture->frames = image->methods->Frames(image);
        image->methods->Release(image, true);
    }
    else
    {
        image->methods->Release(image, true);
        texture->flags = preserved | 0x100;
        texture->width = texture->height = 32;
        texture->depth = 1;
        texture->frames = 1;
        texture->state |= 1;
    }
    if (buffer.grow >= 0 && buffer.data)
        Memory()->Free(buffer.data);
}
