// @decomp-ltcg
#include "engine/bsp_io.h"
#include "filesystem/file_list.h"
#include "tier0/memalloc.h"
#include "tier0/pointer_bits.h"

extern "C" void* Clear_14119FFD0(void*, int, size_t);

using namespace BSP;

namespace
{
struct Buffer
{
    byte* data;
    s64 capacity, grow, get, put;
    byte error, flags;
    int tabs;
    s64 maxPut, offset;
    bool (*getOverflow)(Buffer*, s64);
    bool (*putOverflow)(Buffer*, s64);
    unsigned swap : 1;
    unsigned bigEndian : 1;
};
struct Archive
{
    struct Methods
    {
        void* pad[10];
        void (*save)(Archive*, Buffer*);
        void* pad58[5];
        int (*alignment)(Archive*);
        void* reserved;
        void (*setMode)(Archive*, int);
    }* methods;
    unsigned swap : 1;
    unsigned bigEndian : 1;
    int alignment;
    u16 format;
    int (*less)(const void*, const void*);
    void* nodes;
    u64 capacity, growth;
    int root, count;
    u64 freeIndices;
    void* items;
    bool dirty;
    s64 file;
    void* data;
    u64 reservedBytes, growBytes, length;
    struct { char* text; u64 capacity, growth, length; } name;
    bool active;
};
static_assert(sizeof(Archive) == 0xA8, "Archive layout");
extern "C" void* g_ExtraLumps_148184E90[];
extern "C" int g_Revision_1428B83A8;
extern "C" Archive* g_Archive_142FB84B0;
extern "C" Archive::Methods g_ArchiveMethods_141356BE0;
extern "C" void SetName_14047FA30(void*, const char*, s64);
extern "C" void SortDirectory_14038F670(void*);
extern "C" int ComparePaths_14038F6E0(const void*, const void*);
extern "C" int CompareNames_140269030(const void*, const void*);

static DECOMP_NOINLINE Archive* CreateArchive_140391C20(void*, bool paths)
{
    auto* zip = static_cast<Archive*>(MemAlloc_Get()->AllocImpl(sizeof(Archive)));
    if (zip)
    {
        zip->methods = &g_ArchiveMethods_141356BE0;
        zip->swap = zip->bigEndian = false;
        zip->less = nullptr;
        zip->nodes = nullptr;
        zip->capacity = 32;
        zip->growth = 0;
        zip->nodes = MemAlloc_Get()->AllocImpl(0x800);
        zip->root = -1;
        zip->count = 0;
        zip->freeIndices = ~u64(0);
        zip->items = zip->nodes;
        zip->data = nullptr;
        zip->reservedBytes = 0;
        zip->growBytes = 0;
        zip->length = 0;
        zip->name.text = nullptr;
        zip->name.capacity = 0;
        zip->name.growth = 0;
        zip->name.length = 0;
        zip->alignment = 0;
        zip->format = 0x100;
        zip->active = false;
        zip->dirty = false;
        SetName_14047FA30(&zip->name, nullptr, 0);
        zip->file = -1;
        if (paths)
        {
            if (!zip->less)
                zip->less = ComparePaths_14038F6E0;
        }
        else
        {
            if (!zip->less)
                zip->less = CompareNames_140269030;
        }
        SortDirectory_14038F670(reinterpret_cast<byte*>(zip) + 8);
    }

    using namespace FileSystemList;
    const u16 index = UtlLinkedList16_AllocGlobal_141877440();
    if (index != 0xffff)
    {
        auto& list = g_FileList_141877440;
        FileList_Unlink_393790(&list, index);
        list.nodes[index].next = 0xffff;
        u16 tail = list.tail;
        list.nodes[index].prev = tail;
        list.tail = index;
        if (tail == 0xffff)
            list.head = index;
        else
            list.nodes[tail].next = index;
        ++list.count;
        list.nodes[index].object = zip;
    }
    return zip;
}

extern "C" void* OpenWrite_1401E0C20(const char*);
extern "C" void WriteGameLump_1401DC120();
extern "C" bool GetOverflow_1401F9930(Buffer*, s64);
extern "C" bool PutOverflow_14047F000(Buffer*, s64);
extern "C" int g_Count_148185514;
extern "C" byte g_Lump_144FB84C0[];
extern "C" int g_Count_148185510;
extern "C" byte g_Lump_151C8BB30[];
extern "C" int g_Count_14832D540;
extern "C" byte g_Lump_15FA15D50[];
extern "C" int g_Count_1450855C0;
extern "C" byte g_Lump_1452855D0[];
extern "C" int g_Count_148390FCC;
extern "C" byte g_Lump_147F5CC80[];
extern "C" int g_Count_14908C74C;
extern "C" byte g_Lump_148325528[];
extern "C" int g_Count_142FB84B8;
extern "C" byte g_Lump_145ABDC80[];
extern "C" int g_Count_142FB84BC;
extern "C" byte g_Lump_149105760[];
extern "C" int g_Count_1428B83AC;
extern "C" byte g_Lump_148C10FE0[];
extern "C" int g_Count_14832D548;
extern "C" byte g_Lump_147F5D080[];
extern "C" int g_Count_14908C748;
extern "C" byte g_Lump_14838EFD0[];
extern "C" int g_Count_14832D54C;
extern "C" byte g_Lump_148185520[];
extern "C" int g_Count_147F7D08C;
extern "C" byte g_Lump_15F655D50[];
extern "C" int g_Count_147F7D084;
extern "C" byte g_Lump_1490CC750[];
extern "C" byte g_Lump_148390FD0[];
extern "C" int g_Count_1428B3B84;
extern "C" byte g_Lump_14908C750[];
extern "C" byte g_Lump_1481E5520[];
extern "C" int g_Count_14832D528;
extern "C" byte g_Lump_147F84E90[];
extern "C" byte g_Lump_148490FD0[];
extern "C" byte g_Lump_148BD0FE0[];
extern "C" int g_Count_148185518;
extern "C" byte g_Lump_155994B50[];
extern "C" int g_Count_148325520;
extern "C" byte g_Lump_14529DC70[];
extern "C" int g_Count_148BD0FD0;
extern "C" byte g_Lump_1589ACB50[];
extern "C" int g_Count_14908C744;
extern "C" byte g_Lump_144FC1CC0[];
extern "C" int g_Count_147F7D088;
extern "C" byte g_Lump_14832D550[];
extern "C" int g_Count_148BD0FDC;
extern "C" byte g_Lump_148CBBE40[];
extern "C" byte g_Lump_158FD0350[];
extern "C" byte g_Lump_14D4F3CE8[];
extern "C" int g_Count_1428B83A4;
extern "C" byte g_Lump_14D623D30[];
extern "C" int g_Count_145ABDC7C;
extern "C" byte g_Lump_15F715D50[];
extern "C" int g_Count_1428B83A0;
extern "C" byte g_Lump_148690FD0[];
extern "C" int g_Count_1450855CC;
extern "C" byte g_Lump_1428B3BA0[];
extern "C" int g_Count_148390FC8;
extern "C" byte g_Lump_14DF23D30[];
extern "C" int g_Count_145ABDC74;
extern "C" byte g_Lump_148225520[];
extern "C" int g_Count_1450855C4;
extern "C" byte g_Lump_1450855D0[];
extern "C" int g_Count_148BD0FD4;
extern "C" byte g_Lump_15F654B50[];
extern "C" int g_Count_14172DD68;
extern "C" byte* g_Lump_14172DD60;
extern "C" int g_Count_14172DE88;
extern "C" byte* g_Lump_14172DE80;
extern "C" int g_Count_14818551C;
extern "C" byte g_Lump_1559ACB50[];
extern "C" int g_Count_14172DD88;
extern "C" byte* g_Lump_14172DD80;
extern "C" int g_Count_14172DF68;
extern "C" byte* g_Lump_14172DF60;
extern "C" int g_Count_14172DF88;
extern "C" byte* g_Lump_14172DF80;
extern "C" int g_Count_14172DD18;
extern "C" byte* g_Lump_14172DD10;
extern "C" int g_Count_14832D544;
extern "C" byte g_Lump_142FB84C0[];
extern "C" int g_Count_14832D52C;
extern "C" byte g_Lump_1428B83B0[];
extern "C" byte g_Lump_1452BDC70[];
extern "C" int g_Count_147F7D080;
extern "C" byte g_Lump_1490EC750[];
extern "C" int g_Count_1450855C8;
extern "C" byte g_Lump_142FB83B0[];
extern "C" int g_Count_14172DF48;
extern "C" byte* g_Lump_14172DF40;
extern "C" int g_Count_14172DE28;
extern "C" byte* g_Lump_14172DE20;
extern "C" int g_Count_149105750;
extern "C" byte g_Lump_147F7D090[];
extern "C" int g_Count_148325524;
extern "C" byte g_Lump_15AE54B50[];
extern "C" int g_Count_14172DE48;
extern "C" byte* g_Lump_14172DE40;
extern "C" int g_Count_14172DDA8;
extern "C" byte* g_Lump_14172DDA0;
extern "C" int g_Count_14172DEA8;
extern "C" byte* g_Lump_14172DEA0;
extern "C" int g_Count_14172DEE8;
extern "C" byte* g_Lump_14172DEE0;
extern "C" int g_Count_14172DE68;
extern "C" byte* g_Lump_14172DE60;
extern "C" int g_Count_148BD0FD8;
extern "C" byte g_Lump_144FC04C0[];
extern "C" int g_Count_149105754;
extern "C" byte g_Lump_1450851C0[];
extern "C" int g_Count_14908C740;
extern "C" byte g_Lump_15F855D50[];
extern "C" int g_Count_145ABDC78;
extern "C" byte g_Lump_14D4F3D30[];
extern "C" int g_Count_145ABDC70;
extern "C" byte g_Lump_149104750[];

FORCEINLINE Archive* GetArchive()
{
    Archive* archive = g_Archive_142FB84B0;
    if (!archive)
        g_Archive_142FB84B0 = archive = CreateArchive_140391C20(nullptr, false);
    return archive;
}

FORCEINLINE void WriteHeader()
{
    FileSystem* writer = g_fs_14B35CC68;
    if (writer->methods->write(writer, g_header_14832D538, sizeof(Header), g_file_14832D530) != sizeof(Header))
        Error_140464C60("File write failure");
}
}

// @decomp va=0x1401ded60 symbol=BSP_WriteFile_1401DED60 size=2588 status=cleaned name=BSP_WriteFile subsys=engine_core
extern "C" DECOMP_NOINLINE void BSP_WriteFile_1401DED60(const char* name)
{
    Header header;
    g_header_14832D538 = &header;
    Clear_14119FFD0(&header, 0, sizeof(header));
    const int rev = g_Revision_1428B83A8;
    g_header_14832D538->magic = 0x50534272;
    g_header_14832D538->version = 47;
    g_header_14832D538->revision = rev;
    g_header_14832D538->last = 127;
    void* output = OpenWrite_1401E0C20(name);
    g_file_14832D530 = PointerOps::ThroughSimd(output);
    FileSystem* fs = PointerOps::ThroughSimd(g_fs_14B35CC68);
    auto* api = PointerOps::ThroughSimd(fs->methods);
    if (api->write(fs, g_header_14832D538, sizeof(Header), output) != sizeof(Header))
        Error_140464C60("File write failure");
    void* file = g_file_14832D530;
    Pad_1401DBE30(file, 4, g_fs_14B35CC68->methods->tell(g_fs_14B35CC68, file));

    BSP_WriteLump(2, g_Lump_144FB84C0, g_Count_148185514 * 16);
    BSP_WriteLump(1, g_Lump_151C8BB30, g_Count_148185510 * 16);
    BSP_WriteLump(14, g_Lump_15FA15D50, g_Count_14832D540 * 64);
    BSP_WriteLump(15, g_Lump_1452855D0, g_Count_1450855C0);
    BSP_WriteLump(16, g_Lump_147F5CC80, g_Count_148390FCC * 4);
    BSP_WriteLump(17, g_Lump_148325528, g_Count_14908C74C * 8);
    BSP_WriteLump(18, g_Lump_145ABDC80, g_Count_142FB84B8 * 64);
    BSP_WriteLump(19, g_Lump_149105760, g_Count_142FB84BC * 4);
    BSP_WriteLump(20, g_Lump_148C10FE0, g_Count_1428B83AC * 6);
    BSP_WriteLump(106, g_Lump_147F5D080, g_Count_14832D548 * 8);
    BSP_WriteLump(107, g_Lump_14838EFD0, g_Count_14908C748 * 8);
    BSP_WriteLump(108, g_Lump_148185520, g_Count_14832D54C * 12);
    BSP_WriteLump(109, g_Lump_15F655D50, g_Count_147F7D08C * 12);
    BSP_WriteLump(110, g_Lump_1490CC750, g_Count_147F7D084 * 4);
    BSP_WriteLump(111, g_Lump_148390FD0, g_Count_147F7D08C * 16);
    BSP_WriteLump(112, g_Lump_14908C750, g_Count_1428B3B84 * 2);
    BSP_WriteLump(113, g_Lump_1481E5520, g_Count_1428B3B84 * 2);
    BSP_WriteLump(114, g_Lump_147F84E90, g_Count_14832D528 * 16);
    BSP_WriteLump(115, g_Lump_148490FD0, g_Count_14832D528 * 16);
    BSP_WriteLump(116, g_Lump_148BD0FE0, g_Count_147F7D084 * 8);
    BSP_WriteLump(117, g_Lump_155994B50, g_Count_148185518 * 12);
    BSP_WriteLump(118, g_Lump_14529DC70, g_Count_148325520 * 2);
    BSP_WriteLump(119, g_Lump_1589ACB50, g_Count_148BD0FD0 * 32);
    BSP_WriteLump(37, g_Lump_144FC1CC0, g_Count_14908C744 * 4);
    BSP_WriteLump(39, g_Lump_14832D550, g_Count_147F7D088 * 2);
    BSP_WriteLump(120, g_Lump_148CBBE40, g_Count_148BD0FDC * 4);
    BSP_WriteLump(121, g_Lump_158FD0350, g_Count_148BD0FDC * 32);
    BSP_WriteLump(123, g_Lump_14D4F3CE8, 36);
    BSP_WriteLump(124, g_Lump_14D623D30, g_Count_1428B83A4 * 12);
    BSP_WriteLump(125, g_Lump_15F715D50, g_Count_145ABDC7C * 20);
    BSP_WriteLump(126, g_Lump_148690FD0, g_Count_1428B83A0 * 2);
    BSP_WriteLump(127, g_Lump_1428B3BA0, g_Count_1450855CC * 12);
    BSP_WriteLump(99, g_Lump_14DF23D30, g_Count_148390FC8 * 32);
    BSP_WriteLump(38, g_Lump_148225520, g_Count_145ABDC74 * 4);
    BSP_WriteLump(100, g_Lump_1450855D0, g_Count_1450855C4 * 4);
    BSP_WriteLump(5, g_Lump_15F654B50, g_Count_148BD0FD4 * 36);
    BSP_WriteLump(0, g_Lump_14172DD60, g_Count_14172DD68);
    BSP_WriteLump(24, g_Lump_14172DE80, g_Count_14172DE88);
    BSP_WriteLump(3, g_Lump_1559ACB50, g_Count_14818551C * 12);
    BSP_WriteLump(71, g_Lump_14172DD80, g_Count_14172DD88 * 20);
    BSP_WriteLump(72, g_Lump_14172DF60, g_Count_14172DF68 * 28);
    BSP_WriteLump(73, g_Lump_14172DF80, g_Count_14172DF88 * 32);
    BSP_WriteLump(74, g_Lump_14172DD10, g_Count_14172DD18 * 24);
    BSP_WriteLump(79, g_Lump_142FB84C0, g_Count_14832D544 * 2);
    BSP_WriteLump(80, g_Lump_1428B83B0, g_Count_14832D52C * 28);
    BSP_WriteLump(81, g_Lump_1452BDC70, g_Count_14832D52C * 32);
    BSP_WriteLump(82, g_Lump_1490EC750, g_Count_147F7D080 * 12);
    BSP_WriteLump(83, g_Lump_142FB83B0, g_Count_1450855C8 * 8);
    BSP_WriteLump(98, g_Lump_14172DF40, g_Count_14172DF48 * 4);
    BSP_WriteLump(105, g_Lump_14172DE20, g_Count_14172DE28);
    BSP_WriteLump(122, g_Lump_147F7D090, g_Count_149105750 * 126);
    BSP_WriteLump(30, g_Lump_15AE54B50, g_Count_148325524 * 12);
    BSP_WriteLump(103, g_Lump_14172DE40, g_Count_14172DE48 * 8);
    BSP_WriteLump(104, g_Lump_14172DDA0, g_Count_14172DDA8 * 20);
    BSP_WriteLump(101, g_Lump_14172DEA0, g_Count_14172DEA8 * 48);
    BSP_WriteLump(102, g_Lump_14172DEE0, g_Count_14172DEE8 * 4);
    BSP_WriteLump(4, g_Lump_14172DE60, g_Count_14172DE68 * 28);
    BSP_WriteLump(36, g_Lump_144FC04C0, g_Count_148BD0FD8 * 12);
    BSP_WriteLump(42, g_Lump_1450851C0, g_Count_149105754 * 16);
    BSP_WriteLump(54, g_Lump_15F855D50, g_Count_14908C740 * 112);
    BSP_WriteLump(55, g_Lump_14D4F3D30, g_Count_145ABDC78 * 76);
    BSP_WriteLump(85, g_Lump_149104750, g_Count_145ABDC70 * 4);
    WriteGameLump_1401DC120();

    // The packed archive buffer starts on a SIMD boundary.
    alignas(16) Buffer buffer;
    buffer.data = nullptr;
    buffer.capacity = 0;
    buffer.grow = 0;
    buffer.swap = 0;
    buffer.bigEndian = 0;
    buffer.error = 0;
    buffer.flags = 0;
    buffer.get = 0;
    buffer.put = 0;
    buffer.tabs = 0;
    buffer.offset = 0;
    buffer.maxPut = 0;
    buffer.getOverflow = GetOverflow_1401F9930;
    buffer.putOverflow = PutOverflow_14047F000;
    Archive* archive = GetArchive();
    archive->methods->setMode(archive, 0);
    archive = GetArchive();
    archive->methods->save(archive, &buffer);
    archive = GetArchive();
    int alignment = archive->methods->alignment(archive);
    file = g_file_14832D530;
    s64 pos = g_fs_14B35CC68->methods->tell(g_fs_14B35CC68, file);
    if (alignment >= 2)
        Pad_1401DBE30(file, alignment, pos);
    BSP_WriteLump(40, buffer.data, int(buffer.put));
    if (buffer.grow >= 0)
    {
        if (buffer.data)
        {
            MemAlloc_Get()->FreeImpl(buffer.data);
            buffer.data = nullptr;
        }
        buffer.capacity = 0;
    }

    for (int i = 0; i < 128; ++i)
    {
        if (g_lumpStatus_148185290[i])
            BSP_WriteLump(i, g_ExtraLumps_148184E90[i], g_lumpStatus_148185290[i]);
        if (auto* extra = g_ExtraLumps_148184E90[i])
        {
            MemAlloc_Get()->FreeImpl(extra);
            g_ExtraLumps_148184E90[i] = nullptr;
        }
    }
    g_fs_14B35CC68->methods->seek(g_fs_14B35CC68, g_file_14832D530, 0, 0);
    WriteHeader();
    g_fs_14B35CC68->methods->close(g_fs_14B35CC68, g_file_14832D530);
}

extern "C" __declspec(dllexport) Archive* CreateBSPPack_140391C20(void* owner, int paths)
{
    return CreateArchive_140391C20(owner, paths != 0);
}
