#include "engine/bsp_io.h"
#include "tier0/memalloc.h"

using namespace BSP;

extern "C" void* Open_1401E0E00(const char*);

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
        char* data = static_cast<char*>(MemAlloc_Get()->AllocImpl(size_t(size) + 1));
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
