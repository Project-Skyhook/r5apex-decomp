#include "tier0/wide_bits.h"
#include "tier0/index_bits.h"
#include "filesystem/file_list.h"
#include "tier0/memalloc.h"
// @decomp-flags /d2mtschedlimit16384
// @decomp-ltcg
#include <intrin.h>
#include <cassert>
#include "tier0/pointer_bits.h"
// Load BSP map lumps and initialize the map state.
#include "tier0/platform.h"
#include <string.h>

namespace ModLoadBsp
{
struct Lump
{
    unsigned offset;
    int length;
    unsigned version, unpacked;
};
struct Header
{
    int magic, version, revision;
    unsigned last; // Last valid index, inclusive.
    Lump lumps[128];
};
struct Allocator
{
    virtual void v0() = 0;
    virtual void* alloc(size_t bytes) = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void free(void*) = 0;
};
struct VecAlloc
{
    void* (*Alloc)(VecAlloc* self, size_t bytes, u32 align);
    void  (*Free)(VecAlloc* self, void* ptr);
};
template<typename T, u32 Align = 4>
struct BspVec
{
    T* data;
    u32 count;
    u32 capacity;
    u64 pad;
    VecAlloc* alloc;

    FORCEINLINE void Resize(u32 newCount)
    {
        u32 oldCap = capacity;
        if (newCount > oldCap)
        {
            T* newData = static_cast<T*>(alloc->Alloc(alloc, static_cast<size_t>(newCount) * sizeof(T), Align));
            assert(newData && (!oldCap || data));
            for (u32 i = 0; i < oldCap; ++i)
                newData[i] = data[i];
            VecAlloc* a = alloc;
            if (data)
                a->Free(a, data);
            data = newData;
            capacity = newCount;
        }
        count = newCount;
    }

    FORCEINLINE void ResizeRecords(u32 newCount)
    {
        u32 oldCap = capacity;
        if (newCount > oldCap)
        {
            T* newData = static_cast<T*>(alloc->Alloc(alloc, static_cast<size_t>(newCount) * sizeof(T), Align));
            assert(newData && (!oldCap || data));
            auto* output = reinterpret_cast<u8*>(newData);
            const auto step = sizeof(T);
            if (oldCap)
            {
                size_t offset = 0;
                size_t remaining = oldCap;
                do
                {
                    const auto* input = reinterpret_cast<const u8*>(data);
                    memcpy(output + offset, input + offset, step);
                    offset += step;
                }
                while (--remaining);
            }
            VecAlloc* a = alloc;
            if (data)
                a->Free(a, data);
            data = newData;
            capacity = newCount;
        }
        count = newCount;
    }

    FORCEINLINE void ResizeByteBuffer(u32 newCount)
    {
        u32 oldCap = capacity;
        if (newCount > oldCap)
        {
            T* newData = static_cast<T*>(alloc->Alloc(alloc, static_cast<size_t>(newCount) * sizeof(T), Align));
            assert(newData && (!oldCap || data));
            T* out = newData;
            for (u32 i = 0; i < oldCap; ++i)
            {
                out[i] = data[WideOps::ThroughCarry(size_t(i))];
            }
            VecAlloc* a = alloc;
            if (data)
                a->Free(a, data);
            data = newData;
            capacity = newCount;
        }
        count = newCount;
    }
};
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
struct BspArchive
{
    struct Methods
    {
        void (*Reset)(BspArchive*); void* pad[9];
        void (*save)(BspArchive*, Buffer*);
        void* pad58[2]; void (*ParseFromBuffer)(BspArchive*, void*, int); void* pad70[2];
        int (*alignment)(BspArchive*);
        void* reserved;
        void (*setMode)(BspArchive*, int);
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
static_assert(sizeof(BspArchive) == 0xA8, "BspArchive layout");
extern "C" BspArchive::Methods g_ArchiveMethods_141356BE0;
extern "C" void SetName_14047FA30(void*, const char*, s64);
extern "C" void SortDirectory_14038F670(void*);
extern "C" int ComparePaths_14038F6E0(const void*, const void*);
extern "C" int CompareNames_140269030(const void*, const void*);

static DECOMP_NOINLINE BspArchive* CreateBspArchive_140391C20(void*, bool paths)
{
    auto* zip = static_cast<BspArchive*>(MemAlloc_Get()->AllocImpl(sizeof(BspArchive)));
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

template<size_t N> struct Blob { u8 bytes[N]; };

} // namespace ModLoadBsp

using namespace ModLoadBsp;

extern "C" {
extern Header* g_header_14832D538;
extern Allocator* g_allocator_14D40B538;
extern Allocator* CreateAllocator_140462930();
extern void* Unpack_1401DC3F0(void*, unsigned);
extern int BSP_LoadFile(const char*);
extern bool BSP_ValidateHeader(const char*);

extern unsigned BSP_CopyElements_1401E0240(int, int, void*);
extern void BSP_PostLoadLump71_1401E0010();

extern void BSP_PostLoadLump4_1401DF780(const char*);

extern void Error_140464C60(const char*, ...);

struct LumpTable
{
    void* data[128];   // +0x000 (0x400)
    int   size[128];   // +0x400 (0x200)
    bool  used[128];   // +0x600 (0x080)
};
extern LumpTable g_lumpTable_148184E90;
extern BspArchive* g_bspPack_142FB84B0;

// Lump count/state globals
extern int g_revision_1428B83A8;
extern int g_cnt_14818551C;
extern int g_cnt_148185510;
extern int g_cnt_14832D540;
extern int g_cnt_1450855C0;
extern int g_cnt_148390FCC;
extern int g_cnt_14908C74C;
extern int g_cnt_142FB84B8;
extern int g_cnt_142FB84BC;
extern int g_cnt_1428B83AC;
extern int g_cnt_14832D548;
extern int g_cnt_14908C748;
extern int g_cnt_14832D54C;
extern int g_cnt_147F7D08C;
extern int g_cnt_147F7D084;
extern int g_cnt_1428B3B84;
extern int g_cnt_14832D528;
extern int g_cnt_148185518;
extern int g_cnt_148325520;
extern int g_cnt_148BD0FD0;
extern int g_cnt_14908C744;
extern int g_cnt_147F7D088;
extern int g_cnt_148BD0FDC;
extern int g_cnt_1428B83A4;
extern int g_cnt_145ABDC7C;
extern int g_cnt_1428B83A0;
extern int g_cnt_1450855CC;
extern int g_cnt_148390FC8;
extern int g_cnt_145ABDC74;
extern int g_cnt_1450855C4;
extern int g_cnt_148BD0FD4;
extern int g_cnt_148185514;
extern int g_cnt_14832D544;
extern int g_cnt_14832D52C;
extern int g_cnt_147F7D080;
extern int g_cnt_1450855C8;
extern int g_cnt_149105750;
extern int g_cnt_145ABDC70;
extern int g_cnt_14908C740;
extern int g_cnt_145ABDC78;
extern int g_cnt_148BD0FD8;
extern int g_cnt_148325524;
extern int g_cnt_149105754;

// Destination buffers
extern u8 g_dst_1559ACB50[];
extern u8 g_dst_151C8BB30[];
extern u8 g_dst_15FA15D50[];
extern u8 g_dst_1452855D0[];
extern u8 g_dst_147F5CC80[];
extern u8 g_dst_148325528[];
extern u8 g_dst_145ABDC80[];
extern u8 g_dst_149105760[];
extern u8 g_dst_148C10FE0[];
extern u8 g_dst_147F5D080[];
extern u8 g_dst_14838EFD0[];
extern u8 g_dst_148185520[];
extern u8 g_dst_15F655D50[];
extern u8 g_dst_1490CC750[];
extern u8 g_dst_148390FD0[];
extern u8 g_dst_14908C750[];
extern u8 g_dst_1481E5520[];
extern u8 g_dst_147F84E90[];
extern u8 g_dst_148490FD0[];
extern u8 g_dst_148BD0FE0[];
extern u8 g_dst_155994B50[];
extern u8 g_dst_14529DC70[];
extern u8 g_dst_1589ACB50[];
extern u8 g_dst_144FC1CC0[];
extern u8 g_dst_14832D550[];
extern u8 g_dst_148CBBE40[];
extern u8 g_dst_158FD0350[];
extern u8 g_dst_14D4F3CE8[];
extern u8 g_dst_14D623D30[];
extern u8 g_dst_15F715D50[];
extern u8 g_dst_148690FD0[];
extern u8 g_dst_1428B3BA0[];
extern u8 g_dst_14DF23D30[];
extern u8 g_dst_148225520[];
extern u8 g_dst_1450855D0[];
extern u8 g_dst_15F654B50[];
extern u8 g_dst_144FB84C0[];
extern u8 g_dst_142FB84C0[];
extern u8 g_dst_1428B83B0[];
extern u8 g_dst_1452BDC70[];
extern u8 g_dst_1490EC750[];
extern u8 g_dst_142FB83B0[];
extern u8 g_dst_147F7D090[];
extern u8 g_dst_149104750[];
extern u8 g_dst_15F855D50[];
extern u8 g_dst_14D4F3D30[];
extern u8 g_dst_144FC04C0[];
extern u8 g_dst_15AE54B50[];
extern u8 g_dst_1450851C0[];

extern BspVec<Blob<20>, 4> g_vec_14172DD80;
extern BspVec<Blob<32>, 4> g_vec_14172DF80;
extern BspVec<Blob<24>, 4> g_vec_14172DD10;
extern BspVec<Blob<4>,  1> g_vec_14172DF40;
extern BspVec<u8,       1> g_vec_14172DE20;
extern BspVec<Blob<8>,  4> g_vec_14172DE40;
extern BspVec<Blob<20>, 4> g_vec_14172DDA0;
extern BspVec<Blob<48>, 2> g_vec_14172DEA0;
extern BspVec<u32,      4> g_vec_14172DEE0;
extern BspVec<Blob<28>, 4> g_vec_14172DE60;
extern BspVec<u8, 1> g_arg_14172DD60;
extern BspVec<u8, 1> g_arg_14172DE80;
}

static FORCEINLINE Lump* Select(Header* header, unsigned index, bool present)
{
    if (!present)
        return nullptr;
    return &header->lumps[index];
}
static FORCEINLINE Lump* Fetch(Header* header, unsigned index)
{
    return Select(header, index, index <= header->last);
}
static FORCEINLINE Lump* GetLump(int index)
{
    return static_cast<unsigned>(index) > g_header_14832D538->last ? nullptr : &g_header_14832D538->lumps[index];
}

static FORCEINLINE unsigned GetLumpSize(Lump* l)
{
    assert(l && l->length >= 0);
    return l->unpacked ? l->unpacked : static_cast<unsigned>(l->length);
}

static FORCEINLINE Allocator* GetAlloc()
{
    if (!g_allocator_14D40B538)
        g_allocator_14D40B538 = CreateAllocator_140462930();
    assert(g_allocator_14D40B538);
    return g_allocator_14D40B538;
}

template<bool Series>
static FORCEINLINE unsigned LoadRecordBytes(int index, void* dst)
{
    g_lumpTable_148184E90.used[index] = true;
    Lump* l = Fetch(g_header_14832D538, index);
    assert(l && l->length >= 0);
    unsigned bytes = l->length;
    const unsigned expandedSize = l->unpacked;
    unsigned offset = l->offset;
    void* data = reinterpret_cast<u8*>(g_header_14832D538) + offset;
    if (expandedSize)
    {
        void* expanded = Unpack_1401DC3F0(data, expandedSize);
        bytes = l->unpacked;
        data = Series ? PointerOps::ThroughCarry(expanded) : expanded;
    }
    assert(dst && data);
    memcpy(dst, data, bytes);
    if (l->unpacked)
        GetAlloc()->free(data);
    return bytes;
}

static FORCEINLINE unsigned LoadLumpBytes(int index, void* dst)
{
    g_lumpTable_148184E90.used[index] = true;
    Lump* l = Fetch(g_header_14832D538, index);
    assert(l && l->length >= 0);
    void* data = reinterpret_cast<u8*>(g_header_14832D538) + l->offset;
    unsigned bytes = l->length;
    if (l->unpacked)
    {
        data = Unpack_1401DC3F0(data, l->unpacked);
        bytes = l->unpacked;
    }
    assert(dst && data);
    memcpy(dst, data, bytes);
    if (l->unpacked)
        GetAlloc()->free(data);
    return bytes;
}

static FORCEINLINE unsigned LoadLumpCount(int index, void* dst, size_t stride)
{
    g_lumpTable_148184E90.used[index] = true;
    Lump* l = Fetch(g_header_14832D538, index);
    assert(l && l->length >= 0);
    void* data = reinterpret_cast<u8*>(g_header_14832D538) + l->offset;
    unsigned bytes = l->length;
    if (l->unpacked)
    {
        data = Unpack_1401DC3F0(data, l->unpacked);
        bytes = l->unpacked;
    }
    assert(stride && bytes % stride == 0);
    unsigned n = static_cast<unsigned>(static_cast<size_t>(bytes) / stride);
    assert(dst && data);
    memcpy(dst, data, bytes);
    if (l->unpacked)
        GetAlloc()->free(data);
    return n;
}

static DECOMP_NOINLINE void BSP_ReadLumpBytes(void*, s32 index, BspVec<u8,1>* buffer)
{
    Lump* lump = GetLump(index);
    assert(lump && lump->length >= 0 && static_cast<unsigned>(lump->length) >= lump->unpacked);
    // Byte buffers use the stored length as their allocation size.
    buffer->Resize(lump->length);
    LoadLumpBytes(index, buffer->data);
}

static DECOMP_NOINLINE unsigned BSP_CopyBytes_1401E0190(int, int index, void* dst)
{
    return LoadLumpBytes(index, dst);
}

static DECOMP_NOINLINE int BSP_ReadLumpAlloc_1401DFE50(void*, s32 index, void** data)
{
    Lump* lump = GetLump(index);
    assert(lump && lump->length >= 0 && static_cast<unsigned>(lump->length) >= lump->unpacked);
    *data = GetAlloc()->alloc(lump->length);
    return BSP_CopyBytes_1401E0190(0, index, *data);
}

namespace GameLumps
{
namespace
{
using Lump = ModLoadBsp::Lump;
using Map = ModLoadBsp::Header;
struct Entry { int id; u16 flags, version; int offset, size; };
struct Directory { int count; Entry entries[]; };
struct Bytes { byte* data; s64 capacity, grow; };
struct Node { int id; u16 flags, version; Bytes buffer; u16 prev, next; };
struct List
{
    Node* nodes;
    s64 capacity, grow;
    u16 head, tail, free, count, total, last;
};
}
extern "C" List g_List_14172DD30;

extern "C" void GlobalLinkedBufList_PurgeAll();
extern "C" u16 UtlLinkedList40_AllocGlobal_14172DD30();
extern "C" void Resize_1401C78E0(Bytes*, s64);
extern "C" void* Copy_14119E100(void*, const void*, size_t);

static DECOMP_NOINLINE void Unlink_1401E0370(List*, u16 index)
{
    List& list = g_List_14172DD30;
    if (index >= (u16)list.capacity || index > list.last)
        return;
    Node& node = list.nodes[index];
    if (node.prev == index)
        return;
    if (node.prev != 0xffff)
        list.nodes[node.prev].next = node.next;
    else
        list.head = node.next;
    if (node.next != 0xffff)
        list.nodes[node.next].prev = node.prev;
    else
        list.tail = node.prev;
    node.prev = node.next = index;
    --list.count;
}

static FORCEINLINE u16 Append(void*)
{
    List& list = g_List_14172DD30;
    u16 index = UtlLinkedList40_AllocGlobal_14172DD30();
    if (index == 0xffff)
        return 0xffff;
    Unlink_1401E0370(&list, index);
    Node& node = list.nodes[index];
    node.next = 0xffff;
    u16 tail = list.tail;
    node.prev = tail;
    list.tail = index;
    if (tail == 0xffff)
        list.head = index;
    else
        list.nodes[tail].next = index;
    ++list.count;
    Bytes& buffer = list.nodes[index].buffer;
    buffer.data = nullptr;
    buffer.capacity = 0;
    buffer.grow = 0;
    return index;
}

static DECOMP_NOINLINE void LoadGameLumps_1401DBF40(void*, void* data)
{
    Map* map = g_header_14832D538;
    GlobalLinkedBufList_PurgeAll();
    g_lumpTable_148184E90.used[35] = true;
    Lump* lump = map->last < 35 ? nullptr : &map->lumps[35];
    if (!lump || lump->length <= 0)
        return;
    Directory* directory = (Directory*)((byte*)map + static_cast<int>(lump->offset));
    for (int i = 0; i < directory->count; ++i)
    {
        Entry& entry = directory->entries[i];
        int size = entry.size;
        u16 version = entry.version;
        u16 flags = entry.flags;
        int id = entry.id;
        u16 index = Append(data);
        assert(index != 0xffff);
        g_List_14172DD30.nodes[index].id = id;
        g_List_14172DD30.nodes[index].flags = flags;
        g_List_14172DD30.nodes[index].version = version;
        Resize_1401C78E0(&g_List_14172DD30.nodes[index].buffer, size);
        Copy_14119E100(g_List_14172DD30.nodes[index].buffer.data, (byte*)map + entry.offset, size);
    }
}
} // namespace GameLumps

// @decomp va=0x1401dc4b0 symbol=Mod_LoadBSP status=cleaned name=Mod_LoadBSP subsys=engine_core
extern "C" DECOMP_NOINLINE void Mod_LoadBSP(const char* mapPath)
{
    memset(&g_lumpTable_148184E90, 0, sizeof(g_lumpTable_148184E90));
    BSP_LoadFile(mapPath);
    // The caller supplies a complete BSP with validated lump ranges and record sizes.
    // Both the header and the destination table have 128 slots. Raw buffers
    // require the unpacked payload to fit the stored length.
    assert(g_header_14832D538 && g_header_14832D538->last == 127);
    if (BSP_ValidateHeader(mapPath))
        g_revision_1428B83A8 = g_header_14832D538->revision;

    {
        unsigned count = LoadLumpCount(3, g_dst_1559ACB50, 12);
        g_cnt_14818551C = count;
        count = LoadLumpCount(1, g_dst_151C8BB30, 16);
        g_cnt_148185510 = count;
        count = LoadLumpCount(14, g_dst_15FA15D50, 64);
        g_cnt_14832D540 = count;
    }
    g_cnt_1450855C0 = LoadLumpBytes(15, g_dst_1452855D0);
    {
        unsigned count = LoadLumpCount(16, g_dst_147F5CC80, 4);
        g_cnt_148390FCC = count;
        count = LoadLumpCount(17, g_dst_148325528, 8);
        g_cnt_14908C74C = count;
        count = LoadLumpCount(18, g_dst_145ABDC80, 64);
        g_cnt_142FB84B8 = count;
        count = LoadLumpCount(19, g_dst_149105760, 4);
        g_cnt_142FB84BC = count;
        count = LoadLumpCount(20, g_dst_148C10FE0, 6);
        g_cnt_1428B83AC = count;
        count = LoadLumpCount(106, g_dst_147F5D080, 8);
        g_cnt_14832D548 = count;
        count = LoadLumpCount(107, g_dst_14838EFD0, 8);
        g_cnt_14908C748 = count;
        count = LoadLumpCount(108, g_dst_148185520, 12);
        g_cnt_14832D54C = count;
    }
    g_cnt_147F7D08C = LoadLumpBytes(109, g_dst_15F655D50) / 12;
    g_cnt_147F7D084 = LoadLumpCount(110, g_dst_1490CC750, 4);
    LoadLumpBytes(111, g_dst_148390FD0);
    g_cnt_1428B3B84 = LoadLumpBytes(112, g_dst_14908C750) / 2;
    LoadLumpBytes(113, g_dst_1481E5520);
    g_cnt_14832D528 = LoadLumpCount(114, g_dst_147F84E90, 16);
    LoadLumpBytes(115, g_dst_148490FD0);
    LoadLumpBytes(116, g_dst_148BD0FE0);
    g_cnt_148185518 = LoadLumpBytes(117, g_dst_155994B50) / 12;
    g_cnt_148325520 = LoadLumpBytes(118, g_dst_14529DC70) / 2;
    {
        unsigned count = LoadLumpCount(119, g_dst_1589ACB50, 32);
        g_cnt_148BD0FD0 = count;
        count = LoadLumpCount(37, g_dst_144FC1CC0, 4);
        g_cnt_14908C744 = count;
        count = LoadLumpCount(39, g_dst_14832D550, 2);
        g_cnt_147F7D088 = count;
    }
    g_cnt_148BD0FDC = BSP_CopyElements_1401E0240(7, 120, g_dst_148CBBE40);
    LoadLumpBytes(121, g_dst_158FD0350);
    if (Lump* l = GetLump(123))
    {
        if (l->length)
            LoadLumpBytes(123, g_dst_14D4F3CE8);
    }
    g_cnt_1428B83A4 = LoadLumpBytes(124, g_dst_14D623D30) / 12;
    g_cnt_145ABDC7C = LoadLumpCount(125, g_dst_15F715D50, 20);
    g_cnt_1428B83A0 = LoadLumpBytes(126, g_dst_148690FD0) / 2;
    {
        unsigned count = LoadLumpCount(127, g_dst_1428B3BA0, 12);
        g_cnt_1450855CC = count;
        count = LoadLumpCount(99, g_dst_14DF23D30, 32);
        g_cnt_148390FC8 = count;
        count = LoadLumpCount(38, g_dst_148225520, 4);
        g_cnt_145ABDC74 = count;
    }
    g_cnt_1450855C4 = BSP_CopyElements_1401E0240(7, 100, g_dst_1450855D0);
    {
        unsigned count = LoadLumpCount(5, g_dst_15F654B50, 36);
        g_cnt_148BD0FD4 = count;
        count = LoadLumpCount(2, g_dst_144FB84C0, 16);
        g_cnt_148185514 = count;
    }
    {
        assert(GetLumpSize(GetLump(71)) % 20 == 0);
        unsigned sz = static_cast<unsigned>(static_cast<size_t>(GetLumpSize(GetLump(71))) / 20);
        g_vec_14172DD80.Resize(sz);
        LoadLumpBytes(71, g_vec_14172DD80.data);
        BSP_PostLoadLump71_1401E0010();
    }
    {
        assert(GetLumpSize(GetLump(73)) % 32 == 0);
        unsigned sz = GetLumpSize(GetLump(73)) / 32;
        g_vec_14172DF80.Resize(sz);
        LoadRecordBytes<false>(73, g_vec_14172DF80.data);
        _ReadBarrier();
    }
    {
        assert(GetLumpSize(GetLump(74)) % 24 == 0);
        unsigned sz = static_cast<unsigned>(static_cast<size_t>(GetLumpSize(GetLump(74))) / 24);
        g_vec_14172DD10.Resize(sz);
        LoadLumpBytes(74, g_vec_14172DD10.data);
        _ReadBarrier();
    }
    {
        unsigned count = LoadLumpBytes(79, g_dst_142FB84C0) / 2;
        g_cnt_14832D544 = count;
        count = LoadLumpCount(80, g_dst_1428B83B0, 28);
        g_cnt_14832D52C = count;
        const unsigned boundsCount = LoadLumpCount(81, g_dst_1452BDC70, 32);
        if (boundsCount != g_cnt_14832D52C)
            Error_140464C60("mesh bounds lump doesn't have the same size as the mesh lump");
    }
    {
        unsigned count = LoadLumpCount(82, g_dst_1490EC750, 12);
        g_cnt_147F7D080 = count;
        count = LoadLumpCount(83, g_dst_142FB83B0, 8);
        g_cnt_1450855C8 = count;
    }
    if (Lump* l = GetLump(98))
    {
        if (l->length)
        {
            assert(GetLumpSize(l) % 4 == 0);
            unsigned sz = GetLumpSize(l) / 4;
            g_vec_14172DF40.Resize(sz);
            LoadLumpBytes(98, g_vec_14172DF40.data);
            _ReadBarrier();
        }
    }
    if (Lump* l = GetLump(105))
    {
        unsigned sz = l->length;
        if (sz)
        {
            const unsigned unpacked = IndexOps::ThroughSimd(l->unpacked);
            if (unpacked)
                sz = unpacked;
            g_vec_14172DE20.ResizeByteBuffer(sz);
            BSP_CopyBytes_1401E0190(0, 105, g_vec_14172DE20.data);
        }
    }
    if (Lump* l = GetLump(122))
    {
        if (l->length)
        {
            assert(GetLumpSize(l) % 126 == 0);
            unsigned sz = static_cast<unsigned>(static_cast<size_t>(GetLumpSize(l)) / 126);
            LoadRecordBytes<true>(122, g_dst_147F7D090);
            g_cnt_149105750 = sz;
        }
        else
        {
            g_cnt_149105750 = 0;
        }
    }
    else
    {
        g_cnt_149105750 = 0;
    }
    if (Lump* l = GetLump(103))
    {
        if (l->length)
        {
            assert(!l->unpacked && l->length > 0 && l->length % 8 == 0);
            unsigned sz = static_cast<unsigned>(static_cast<size_t>(l->length) / 8);
            g_vec_14172DE40.ResizeRecords(sz);
            LoadLumpBytes(103, g_vec_14172DE40.data);
            _ReadBarrier();
        }
    }
    if (Lump* l = GetLump(104))
    {
        if (l->length)
        {
            assert(!l->unpacked && l->length > 0 && l->length % 20 == 0);
            unsigned sz = static_cast<unsigned>(static_cast<size_t>(l->length) / 20);
            g_vec_14172DDA0.ResizeRecords(sz);
            LoadLumpBytes(104, g_vec_14172DDA0.data);
            _ReadBarrier();
        }
    }
    if (Lump* l = GetLump(101))
    {
        if (l->length)
        {
            assert(!l->unpacked && l->length > 0 && l->length % 48 == 0);
            unsigned sz = static_cast<unsigned>(static_cast<size_t>(l->length) / 48);
            g_vec_14172DEA0.ResizeRecords(sz);
            LoadLumpBytes(101, g_vec_14172DEA0.data);
            _ReadBarrier();
        }
    }
    if (Lump* l = GetLump(102))
    {
        if (l->length)
        {
            assert(GetLumpSize(l) % 4 == 0);
            unsigned sz = static_cast<unsigned>(GetLumpSize(l) / 4);
            g_vec_14172DEE0.ResizeRecords(sz);
            BSP_CopyElements_1401E0240(5, 102, g_vec_14172DEE0.data);
        }
    }
    if (Lump* l = GetLump(4))
    {
        if (l->length)
        {
            assert(!l->unpacked && l->length > 0 && l->length % 28 == 0);
            unsigned sz = static_cast<unsigned>(static_cast<size_t>(l->length) / 28);
            g_vec_14172DE60.Resize(sz);
            LoadLumpBytes(4, g_vec_14172DE60.data);
        }
    }
    BSP_ReadLumpBytes(nullptr, 0, &g_arg_14172DD60);
    BSP_ReadLumpBytes(nullptr, 24, &g_arg_14172DE80);
    BSP_PostLoadLump4_1401DF780(mapPath);
    if (GetLump(85))
        g_cnt_145ABDC70 = LoadLumpCount(85, g_dst_149104750, 4);
    else
        g_cnt_145ABDC70 = 0;
    if (GetLump(54))
        g_cnt_14908C740 = LoadLumpCount(54, g_dst_15F855D50, 112);
    else
        g_cnt_14908C740 = 0;
    if (GetLump(55))
        g_cnt_145ABDC78 = LoadLumpCount(55, g_dst_14D4F3D30, 76);
    else
        g_cnt_145ABDC78 = 0;
    g_cnt_148BD0FD8 = LoadLumpCount(36, g_dst_144FC04C0, 12);
    g_cnt_148325524 = LoadLumpBytes(30, g_dst_15AE54B50) / 12;
    g_cnt_149105754 = LoadLumpCount(42, g_dst_1450851C0, 16);

    void* archiveBuffer = nullptr;
    const int archiveSize = BSP_ReadLumpAlloc_1401DFE50(nullptr, 40, &archiveBuffer);
    void* const archiveData = archiveBuffer;
    if (archiveSize > 0)
    {
        BspArchive* archive = g_bspPack_142FB84B0;
        if (!archive)
            g_bspPack_142FB84B0 = archive = CreateBspArchive_140391C20(nullptr, false);
        assert(archive && archiveData);
        archive->methods->setMode(archive, 0);
        archive = g_bspPack_142FB84B0;
        if (!archive)
            g_bspPack_142FB84B0 = archive = CreateBspArchive_140391C20(nullptr, false);
        assert(archive);
        archive->methods->ParseFromBuffer(archive, archiveData, archiveSize);
    }
    else
    {
        BspArchive* archive = g_bspPack_142FB84B0;
        if (!archive)
            g_bspPack_142FB84B0 = archive = CreateBspArchive_140391C20(nullptr, false);
        assert(archive);
        auto* methods = PointerOps::ThroughCarry(archive)->methods;
        methods->Reset(archive);
    }
    GetAlloc()->free(archiveData);

    GameLumps::LoadGameLumps_1401DBF40(nullptr, nullptr);

    // Preserve the remaining lumps for the map writer.
    auto* header = g_header_14832D538;
    const unsigned numLumps = header->last + 1;
    {
        const auto& records = g_header_14832D538->lumps;
        bool* used = g_lumpTable_148184E90.used;
        int* size = g_lumpTable_148184E90.size;
        void** data = g_lumpTable_148184E90.data;
        int index = 0;
        while (static_cast<unsigned>(index) < numLumps)
        {
            if (!used[index] && records[index].length)
                size[index] = BSP_ReadLumpAlloc_1401DFE50(nullptr, index, &data[index]);
            ++index;
        }
    }
    Header* storage = g_header_14832D538;
    GetAlloc()->free(storage);
    g_header_14832D538 = nullptr;
}

// The archive factory supports both path and name comparison.
extern "C" __declspec(dllexport) BspArchive* BSP_CreateMapArchive(void* owner, int paths)
{
    return CreateBspArchive_140391C20(owner, paths != 0);
}
