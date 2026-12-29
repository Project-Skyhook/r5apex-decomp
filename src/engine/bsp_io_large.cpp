// Source Engine: BSP lump write and file load helpers managing header lump metadata and I/O errors.

#include "tier0/platform.h"

namespace
{
struct Lump
{
    int offset, length;
    u64 metadata;
};
struct Header
{
    int magic, version, revision;
    unsigned last;
    Lump lumps[];
};
struct FileSystem
{
    struct Methods
    {
        s64 (*read)(FileSystem*, void*, s64, void*);
        s64 (*write)(FileSystem*, const void*, s64, void*);
        void* reserved;
        void (*close)(FileSystem*, void*);
        void* pad;
        s64 (*tell)(FileSystem*, void*);
        void* pad2;
        s64 (*size)(FileSystem*, void*);
    }* methods;
};
struct Allocator
{
    struct Methods
    {
        void* pad;
        void* (*allocate)(Allocator*, size_t);
    }* methods;
};
}

extern "C" Header* g_header_14832D538;
extern "C" void* g_file_14832D530;
extern "C" int g_lumpStatus_148185290[];
extern "C" FileSystem* g_fs_14B35CC68;
extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void* Open_1401E0E00(const char*);
extern "C" void Error_140464C60(const char*);
extern "C" void Pad_1401DBE30(void*, int, s64);

// @decomp va=0x1401dec90 symbol=BSP_WriteLump status=cleaned name=BSP_WriteLump subsys=engine_core
extern "C" DECOMP_NOINLINE void BSP_WriteLump(int index, const void* bytes, int size)
{
    g_lumpStatus_148185290[index] = 0;
    Header* header = g_header_14832D538;
    Lump* lump = unsigned(index) > header->last ? nullptr : &header->lumps[index];
    int offset = int(g_fs_14B35CC68->methods->tell(g_fs_14B35CC68, g_file_14832D530));
    void* output = g_file_14832D530;
    FileSystem* writer = g_fs_14B35CC68;
    lump->offset = offset;
    lump->length = size;
    lump->metadata = 0;
    if (writer->methods->write(writer, bytes, size, output) != size)
        Error_140464C60("File write failure");
    void* file = g_file_14832D530;
    Pad_1401DBE30(file, 4, g_fs_14B35CC68->methods->tell(g_fs_14B35CC68, file));
}

// @decomp va=0x1401e0fa0 symbol=BSP_LoadFile status=cleaned name=BSP_LoadFile subsys=engine_core
extern "C" DECOMP_NOINLINE int BSP_LoadFile(const char* path)
{
    void* file = Open_1401E0E00(path);
    if (file)
    {
        int size = int(g_fs_14B35CC68->methods->size(g_fs_14B35CC68, file));
        if (!g_allocator_14D40B538)
            g_allocator_14D40B538 = CreateAllocator_140462930();
        char* data = static_cast<char*>(g_allocator_14D40B538->methods->allocate(g_allocator_14D40B538, size_t(size) + 1));
        FileSystem* fs = g_fs_14B35CC68;
        data[size] = 0;
        if (fs->methods->read(fs, data, size, file) != size)
            Error_140464C60("File read failure");
        g_fs_14B35CC68->methods->close(g_fs_14B35CC68, file);
        g_header_14832D538 = reinterpret_cast<Header*>(data);
        return size;
    }
    g_header_14832D538 = nullptr;
    return 0;
}
