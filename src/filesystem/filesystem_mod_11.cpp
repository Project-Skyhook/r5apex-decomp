// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <cstring>
#include <xmmintrin.h>
#include "tier1/utl_tree_ops.h"

// --- Merged from zqfr_unpack.cpp ---
namespace src_m0 {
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
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}

extern "C" bool GetOverflow_1401F9930(Buffer*, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(Buffer*, ptrdiff_t);

struct Archive
{
    struct Methods
    {
        void* pad[3];
        bool (*Read)(Archive*, void*, const char*, int, Buffer*);
        void* reserved[2];
        int (*Next)(Archive*, int, char*, int, int*);
        void* others[7];
        void* (*Open)(Archive*, const char*);
    }* methods;

    FORCEINLINE int Next(int index, char* name, int* size)
    {
        *name = 0;
        *size = 0;
        return methods->Next(this, index, name, 260, size);
    }
};
struct Base
{
    struct Methods
    {
        void* slots[22];
        void (*CreateDir)(Base*, const char*, const char*);
    }* methods;
};
struct Files
{
    struct Methods
    {
        void* slots[15];
        void (*WriteFile)(Files*, const char*, const char*, Buffer*);
    }* methods;
};
extern "C" Archive* CreateArchive_140391C20(Files*, bool);
extern "C" void DestroyArchive_140391DF0(Archive*);
extern "C" int FormatPath_14047CBE0(char*, size_t, const char*, ...);
extern "C" __declspec(dllimport) int CloseHandle(void*);
}

// @decomp va=0x140385d60 symbol=UnzipFile_140385D60 status=cleaned name=UnzipFile subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool UnzipFile_140385D60(Files* fs, const char* filename, const char* pathID, const char* target)
{
    Archive* zip = CreateArchive_140391C20(fs, true);
    void* file = zip->methods->Open(zip, filename);
    if (!file)
        return false;
    Base* base = reinterpret_cast<Base*>(fs) - 1;
    base->methods->CreateDir(base, target, pathID);
    char name[260], path[260];
    int size;
    int index = -1;
    while ((index = zip->Next(index, name, &size)) != -1)
    {
        size_t end = strlen(name);
        if (name[end - 1] == '/')
        {
            name[end - 1] = 0;
            FormatPath_14047CBE0(path, sizeof(path), "%s\\%s", target, name);
            base->methods->CreateDir(base, path, pathID);
        }
    }
    while ((index = zip->Next(index, name, &size)) != -1)
    {
        if (name[strlen(name) - 1] == '/')
            continue;
        Buffer buffer;
        buffer.data = nullptr;
        buffer.grow = 0;
        buffer.tabs = 0;
        buffer.error = buffer.flags = 0;
        buffer.get = 0;
        buffer.put = 0;
        buffer.maxPut = buffer.offset = 0;
        buffer.capacity = 0;
        buffer.getOverflow = GetOverflow_1401F9930;
        buffer.putOverflow = PutOverflow_14047F000;
        buffer.swap = buffer.bigEndian = false;
        if (zip->methods->Read(zip, file, name, 0, &buffer))
        {
            FormatPath_14047CBE0(path, sizeof(path), "%s\\%s", target, name);
            fs->methods->WriteFile(fs, path, pathID, &buffer);
        }
        if (buffer.grow >= 0 && buffer.data)
            Memory()->Free(buffer.data);
    }
    CloseHandle(file);
    DestroyArchive_140391DF0(zip);
    return true;
}
} // namespace src_m0

// --- Merged from zqfr_upload.cpp ---
namespace src_m1 {
// Material system: uploads material constant parameters to the render context.

namespace
{
struct Mapping
{
    struct Data* data;
    unsigned pitch;
    unsigned depthPitch;
};
struct Context;
struct Methods
{
    void* pad[14];
    void (*map)(Context*, void*, unsigned, unsigned, unsigned, Mapping*);
    void (*unmap)(Context*, void*, unsigned);
};
struct Context { Methods* methods; };
struct Vec { float x, y, z; };
struct __declspec(align(16)) Header { __m128 values[2]; };
struct Params
{
    Vec color;
    float scale;
    Vec position;
    float amount;
    Vec direction;
    Vec offset;
    bool useDefault;
};
struct Data
{
    Header header;
    Vec color;
    float scale;
    Vec position;
    float amount;
    Vec direction;
    float pad;
    Vec offset;
};
extern "C" Context* g_Context_14D3F7F10;
extern "C" void* g_Buffer_167173D68;
extern "C" Header g_Default_1635A63D0;
extern "C" Header* g_Current_14171AE88;

__forceinline Data* MapMaterialConstants()
{
    Mapping mapping;
    g_Context_14D3F7F10->methods->map(g_Context_14D3F7F10, g_Buffer_167173D68, 0, 4, 0, &mapping);
    return mapping.data;
}
}

// @decomp va=0x1403b37f0 symbol=UploadMaterialConstants status=cleaned name=UploadMaterialConstants subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void UploadMaterialConstants(const Params* params)
{
    auto* data = MapMaterialConstants();
    data->header = !params->useDefault ? *g_Current_14171AE88 : g_Default_1635A63D0;
    data->color = params->color;
    data->scale = params->scale;
    data->position = params->position;
    data->amount = params->amount;
    data->direction = params->direction;
    data->offset = params->offset;
    g_Context_14D3F7F10->methods->unmap(g_Context_14D3F7F10, g_Buffer_167173D68, 0);
}
} // namespace src_m1

// --- Merged from zqfr_utf8.cpp ---
namespace src_m2 {
// Filesystem: wide-string sizing and UTF-8 conversion helpers.

extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned, unsigned, const wchar_t*, int, char*, int, const char*, int*);

// @decomp va=0x1403a61e0 symbol=File_ToUTF8WideSize status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s64 File_ToUTF8WideSize(void*, const wchar_t* input, char* result, size_t size)
{
    int count = WideCharToMultiByte(65001, 0, input, -1, result, int(size), nullptr, nullptr);
    result[size - 1] = 0;
    return count;
}

// @decomp va=0x1403a6280 symbol=File_ToUTF8 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int File_ToUTF8(void*, const wchar_t* input, char* result, int size)
{
    int count = WideCharToMultiByte(65001, 0, input, -1, result, size, nullptr, nullptr);
    result[size - 1] = 0;
    return count;
}
} // namespace src_m2

// --- Merged from zqfr_vector.cpp ---
namespace src_m3 {
// Source Tier1: CUtlMemory / CUtlVector growth and append template instantiations


struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

// Internal alias model matches whole-program optimization of g_pMemAlloc.
static IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize, s64 InitCount>
struct CUtlMemorySized
{
    u8* m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = InitCount;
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
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested);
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
            m_pMemory = (u8*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)GetMemAlloc()->Alloc(nBytes);
        }
    }

    FORCEINLINE void Grow(s64 num)
    {
        EnsureCapacity(m_nAllocationCount + num);
    }
};

template <size_t ElemSize, s64 InitCount>
struct CUtlVectorSized
{
    CUtlMemorySized<ElemSize, InitCount> m_Memory; // +0x00
    s32                                  m_Size;   // +0x18

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }

};

// @decomp va=0x1403a6e30 symbol=FileVector_Append16 status=cleaned subsys=files_and_rpak
extern "C" void FileVector_Append16(CUtlVectorSized<2, 16>* self, s32 count)
{
    self->AddMultipleToTail(count);
}
} // namespace src_m3

// --- Merged from zqfr_voice.cpp ---
namespace src_m4 {
// Voice codec: implements DestroyVoiceCodec, DecodeVoicePacket.

namespace
{
struct Bits
{
    u8* data;
    int bitCount;
    int bytePosition;
    int bitPosition;
    int owned;
    int overflow;
    int capacity;
};
struct Codec
{
    void** methods;
    int quality;
    int reserved;
    void*** encoder;
    void*** decoder;
    void* process;
    void* reserved2;
    Bits bits;
    byte tail[16];
};
struct Filter
{
    int mode;
    byte pad[44];
    double step;
    double gain;
    double factor;
    byte tail[16];
};
extern "C" void* memset(void*, int, u64);
extern "C" void* g_VoiceMethods_141354410[];
extern "C" void* g_BaseVoiceMethods_1413543D8[];
extern "C" void FreeProcess_1411F71A0(void*);
extern "C" Filter* g_FirstFilter_1635975F8;
extern "C" Filter* g_SecondFilter_1635A3A88;
extern "C" Filter* g_ThirdFilter_1635A3A80;
extern "C" void InitVoiceFilter_140364FA0(Filter*);
extern "C" void*** g_MemAlloc_14D40B538;
extern "C" void*** CreateGlobalMemAlloc();
extern "C" void DeleteCodec_14117FCF0(void*, u64);
extern "C" int g_PacketSizes_141306EC0[];
extern "C" void* GetStdStream_1411AC5A8(int);
extern "C" int PrintStream_1401DBCB0(void*, const char*, ...);
extern "C" u8* ResizeVoicePacket_140461330(u8*, u64);

__forceinline void ResetFilter(Filter* filter)
{
    memset(filter, 0, sizeof(*filter));
    filter->mode = 1;
    filter->gain = 1.0;
    filter->step = 0.0009070294784580499;
    filter->factor = 1.0;
    InitVoiceFilter_140364FA0(filter);
}
}

// @decomp va=0x140364510 symbol=DestroyVoiceCodec status=cleaned name=DestroyVoiceCodec subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Codec* DestroyVoiceCodec(Codec* self, unsigned flags)
{
    self->methods = g_VoiceMethods_141354410;
    if (self->encoder)
    {
        reinterpret_cast<void(*)(void*)>((*self->encoder)[5])(self->encoder);
        self->encoder = nullptr;
    }
    if (self->decoder)
    {
        reinterpret_cast<void(*)(void*)>((*self->decoder)[8])(self->decoder);
        self->decoder = nullptr;
    }
    if (self->process)
    {
        FreeProcess_1411F71A0(self->process);
        self->process = nullptr;
    }
    ResetFilter(g_FirstFilter_1635975F8);
    ResetFilter(g_SecondFilter_1635A3A88);
    ResetFilter(g_ThirdFilter_1635A3A80);
    if (self->bits.owned)
    {
        auto* data = self->bits.data;
        if (!g_MemAlloc_14D40B538)
            g_MemAlloc_14D40B538 = CreateGlobalMemAlloc();
        reinterpret_cast<void(*)(void*, void*)>((*g_MemAlloc_14D40B538)[5])(g_MemAlloc_14D40B538, data);
    }
    self->methods = g_BaseVoiceMethods_1413543D8;
    if (flags & 1)
        DeleteCodec_14117FCF0(self, sizeof(*self));
    return self;
}

// @decomp va=0x140364da0 symbol=DecodeVoicePacket status=cleaned name=DecodeVoicePacket subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void DecodeVoicePacket(Codec* self, const u8* input, short* output)
{
    auto& bits = self->bits;
    int size = g_PacketSizes_141306EC0[self->quality];
    if (size > bits.capacity)
    {
        PrintStream_1401DBCB0(GetStdStream_1411AC5A8(2), "notification: %s\n", "Packet is larger than allocated buffer");
        if (bits.owned)
        {
            if (auto* resized = ResizeVoicePacket_140461330(bits.data, size))
            {
                bits.capacity = size;
                bits.data = resized;
            }
            else
            {
                size = bits.capacity;
                PrintStream_1401DBCB0(GetStdStream_1411AC5A8(2), "warning: %s\n", "Could not resize input buffer: truncating input");
            }
        }
        else
        {
            PrintStream_1401DBCB0(GetStdStream_1411AC5A8(2), "warning: %s\n", "Do not own input buffer: truncating oversize input");
            size = bits.capacity;
        }
    }
    for (int i = 0; i < size; ++i)
        bits.data[i] = input[i];
    bits.bytePosition = 0;
    bits.bitPosition = 0;
    bits.bitCount = size * 8;
    bits.overflow = 0;
    float samples[160];
    reinterpret_cast<void(*)(void*, Bits*, float*)>((*self->decoder)[9])(self->decoder, &bits, samples);
    for (int i = 0; i < 160; ++i)
        output[i] = short(samples[i]);
}
} // namespace src_m4

// --- Merged from zqnt_detachtex.cpp ---
namespace src_m5 {
namespace
{
struct Texture
{
    struct Ops
    {
        void* reserved[133];
        void (*Detach)(Texture*, int);
    }* ops;
};

struct TextureNode
{
    u16 left;
    u16 right;
    u16 parent;
    u16 color;
    Texture* texture;
    u64 reserved;
};

struct TextureTree
{
    void* less;
    TextureNode* nodes;
    byte reserved[16];
    u16 root;
    u16 count;
    u16 firstFree;
};

extern "C" TextureNode* TreeLinks_1403B2D20(TextureTree*, u16);
extern "C" void Tree_Unlink_1403B28A0(TextureTree*, u16);

FORCEINLINE u16 First(TextureTree* tree, u16 index)
{
    while (TreeLinks_1403B2D20(tree, index)->left != 0xffff)
        index = TreeLinks_1403B2D20(tree, index)->left;
    return index;
}

FORCEINLINE u16 Next(TextureTree* tree, u16 index)
{
    if (TreeLinks_1403B2D20(tree, index)->right != 0xffff)
        return First(tree, TreeLinks_1403B2D20(tree, index)->right);

    u16 parent = TreeLinks_1403B2D20(tree, index)->parent;
    while (TreeLinks_1403B2D20(tree, TreeLinks_1403B2D20(tree, index)->parent)->right == index)
    {
        index = parent;
        if (parent == 0xffff)
            break;
        parent = TreeLinks_1403B2D20(tree, parent)->parent;
    }
    return parent;
}
}

// @decomp va=0x1403b22c0 symbol=DetachTexture_1403B22C0 status=cleaned name=DetachTexture subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void DetachTexture_1403B22C0(TextureTree* tree, Texture* texture)
{
    u16 index = First(tree, tree->root);
    while (index != 0xffff)
    {
        const u16 next = Next(tree, index);
        if (tree->nodes[index].texture == texture)
        {
            if (index != 0xffff)
            {
                Tree_Unlink_1403B28A0(tree, index);
                tree->nodes[index].left = index;
                tree->nodes[index].right = tree->firstFree;
                --tree->count;
                tree->firstFree = index;
            }
            break;
        }
        index = next;
    }
    texture->ops->Detach(texture, 0xffff);
}
} // namespace src_m5
