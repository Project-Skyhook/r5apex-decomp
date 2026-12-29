// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

// --- Merged from zqfr_destroy_material.cpp ---
namespace src_m0 {
// Material system: tears down a material object and optionally frees its storage.

namespace
{
struct Material
{
    void* vtable;
    byte pad08[0x68];
    u32 flags;
    byte pad74[0x6c];
    void* owned;
    void** state;
    void* allocation;
    size_t capacity;
    ptrdiff_t growth;
    int count;
    int reserved;
    void* entries;
    byte pad118[0x20];
    void* config;
};
static_assert(sizeof(Material) == 0x140, "Material size");

struct CommandBuffer
{
    void* reserved;
    byte* data;
    u32 writeOffset;
};

struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

struct KeySystem
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Free(void*);
};

extern "C" {
extern byte g_MaterialVtable_1413585D8[];
extern byte g_Queue_1635A6540[];
extern byte g_KeyValues_141F105C0[];
extern Allocator* g_Allocator_14D40B538;
extern void* g_StateList_14187AB80;
extern int g_StateCount_14187AB6C;
extern void* g_MaterialList_14187AB50;
extern int g_MaterialCount_14187AB3C;
void IssueQueuedCall_1401E9C20(CommandBuffer*);
void ReleaseMaterial_1403B2098(void*, Material*);
CommandBuffer* Reserve_1403DE660(void (*)(CommandBuffer*), u32, u32);
void Commit_1403DF1B0(u32);
void Flush_1403DF090();
void ResetMaterial_1403ADD50(Material*);
void DestroyKeyValues_140473210(void*);
void FreeStorage_14117FCF0(void*, size_t);
void FreeMaterial_1401B3280(void*, size_t);
Allocator* CreateGlobalMemAlloc();
}

struct ReleaseCommand
{
    void (*callback)(void*, Material*);
    void* queue;
    Material* material;
};

static FORCEINLINE void Purge(Material* mat)
{
    if (mat->growth >= 0)
    {
        void* allocation = mat->allocation;
        if (allocation)
        {
            Allocator* allocator = g_Allocator_14D40B538;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                allocation = mat->allocation;
                _ReadWriteBarrier();
                g_Allocator_14D40B538 = allocator;
            }
            allocator->methods->Free(allocator, allocation);
            mat->allocation = nullptr;
        }
        mat->capacity = 0;
    }
}
}

// @decomp va=0x1403ab7d0 symbol=DestroyMaterial_1403AB7D0 status=cleaned name=DestroyMaterial subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Material* DestroyMaterial_1403AB7D0(Material* mat, unsigned flags)
{
    mat->vtable = g_MaterialVtable_1413585D8;
    u32 size;
    _addcarry_u32(0, sizeof(ReleaseCommand), 0, &size);
    CommandBuffer* buffer = Reserve_1403DE660(IssueQueuedCall_1401E9C20, size, size - 17);
    u64 address;
    _addcarry_u64(0, buffer->writeOffset, reinterpret_cast<u64>(buffer->data), &address);
    auto command = reinterpret_cast<ReleaseCommand*>(address);
    command->callback = ReleaseMaterial_1403B2098;
    command->queue = g_Queue_1635A6540;
    command->material = mat;
    Commit_1403DF1B0(sizeof(ReleaseCommand));
    Flush_1403DF090();
    ResetMaterial_1403ADD50(mat);
    if (void* config = mat->config)
    {
        DestroyKeyValues_140473210(config);
        reinterpret_cast<KeySystem*>(g_KeyValues_141F105C0)->Free(config);
        mat->config = nullptr;
    }
    if (void** state = mat->state)
    {
        u64 bits;
        _addcarry_u64(0, mat->flags, 0, &bits);
        if (bits & size_t(0x80000000))
        {
            FreeStorage_14117FCF0(mat->owned, 1);
            mat->owned = nullptr;
        }
        --g_StateCount_14187AB6C;
        *state = g_StateList_14187AB80;
        g_StateList_14187AB80 = state;
    }
    mat->entries = nullptr;
    Flush_1403DF090();
    mat->count = 0;
    Purge(mat);
    Purge(mat);
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            --g_MaterialCount_14187AB3C;
            mat->vtable = g_MaterialList_14187AB50;
            g_MaterialList_14187AB50 = mat;
        }
        else
            FreeMaterial_1401B3280(mat, sizeof(Material));
    }
    return mat;
}
} // namespace src_m0

// --- Merged from zqfr_dispatch.cpp ---
namespace src_m1 {
// Filesystem: dispatches file events and attaches material references.

extern "C" void Dispatch_14039F520(void*, int, int, int, int, int, int);
extern "C" void Dispatch_14039F470(void*, int, int, int, int, int);

// @decomp va=0x1403a01a0 symbol=File_DispatchEvent status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void File_DispatchEvent(void* self, const int* event)
{
    int code = event[0];
    unsigned type = unsigned(code) - 2000;
    int d = event[4];
    int c = event[3];
    int b = event[2];
    int a = event[1];
    if (type < 10)
        Dispatch_14039F520(self, type + 2, code, a, b, c, d);
    else
        Dispatch_14039F470(self, code, a, b, c, d);
}

// @decomp va=0x1403b40c0 symbol=Material_AttachReferences status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Material_AttachReferences(void*** entries, void* object)
{
    using AddRef = void(*)(void*);
    for (s64 i = 10; i; ++entries, --i)
    {
        void** entry = *entries;
        if (entry && !entry[33])
        {
            entry[33] = object;
            (*static_cast<AddRef**>(object))[1](object);
        }
    }
}
} // namespace src_m1

// --- Merged from zqfr_elements.cpp ---
namespace src_m2 {
// Filesystem: destroys element arrays in search/container records.

namespace
{
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

static Allocator* allocator;
extern "C" Allocator* CreateGlobalMemAlloc();

struct Memory
{
    void* data;
    s64 capacity;
    s64 growSize;

    FORCEINLINE void Purge()
    {
        if (growSize >= 0)
        {
            if (data)
            {
                if (!allocator)
                    allocator = CreateGlobalMemAlloc();
                allocator->Free(data);
                data = nullptr;
            }
            capacity = 0;
        }
    }
};

struct Vector
{
    Memory storage;
    int count;

    FORCEINLINE void Purge()
    {
        count = 0;
        storage.Purge();
    }

    FORCEINLINE void Destroy()
    {
        Purge();
        storage.Purge();
    }
};

extern "C" void FreeStorage_14117FCF0(void*, size_t);
}

// @decomp va=0x14038d200 symbol=DestroyElements_14038D200 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void DestroyElements_14038D200(Vector* list)
{
    for (int i = 0; i < list->count; ++i)
        FreeStorage_14117FCF0(static_cast<void**>(list->storage.data)[i], 1);
    list->Purge();
}
} // namespace src_m2

// --- Merged from zqfr_encode_frames.cpp ---
namespace src_m3 {
// Voice codec: compresses PCM audio frames into an encoded output buffer.

namespace
{
struct Codec
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual bool Encode(const short* samples, byte* output);
};

struct Encoder
{
    void* vtable;
    short samples[1024];
    int buffered;
    Codec* codec;
    int reserved;
    int frameSize;
    int frameBytes;
};

#define Minimum(a, b) ((a) < (b) ? (a) : (b))
}

// @decomp va=0x140364200 symbol=EncodeAudioFrames_140364200 status=cleaned name=VoiceCodec_Frame::Compress subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int EncodeAudioFrames_140364200(Encoder* encoder, const short* input, int count, byte* output, int capacity)
{
    if (!encoder->codec)
        return 0;

    int written = 0;
    while (encoder->buffered + count >= encoder->frameSize)
    {
        if (capacity - written < encoder->frameBytes)
            break;

        short frame[1024];
        memcpy(frame, encoder->samples, 2 * encoder->buffered);
        int remaining = encoder->frameSize - encoder->buffered;
        memcpy(frame + encoder->buffered, input, 2 * remaining);
        count += encoder->buffered - encoder->frameSize;
        input += remaining;
        encoder->buffered = 0;
        if (encoder->codec->Encode(frame, output + written))
            written += encoder->frameBytes;
    }

    int tail = Minimum(count, Minimum(encoder->frameSize - encoder->buffered, encoder->frameSize));
    if (tail)
    {
        memcpy(encoder->samples + encoder->buffered, input + (count - tail), 2 * tail);
        encoder->buffered += tail;
    }
    return written;
}
} // namespace src_m3

// --- Merged from zqfr_expand.cpp ---
namespace src_m4 {
// Resolve material patch includes and retain referenced file identifiers.

namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void (*Free)(KeySystem*, void*);
        void* reserved;
        const char* (*GetName)(KeySystem*, int);
        void* slots[5];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName;
    u32 reserved;
    const char* narrowValue;
    const wchar_t* wideValue;
    union
    {
        void* data;
        int integer;
        float real;
    };
    u64 reserved2;
    u32 type;
    u32 reserved3;
    KeyValues* peer;
    KeyValues* child;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE static void operator delete(void* storage)
    {
        g_KeySystem_141F105C0.methods->Free(&g_KeySystem_141F105C0, storage);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = 0;
        child = nullptr;
        peer = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = (keyName & 0xff000000u) | (foldedSymbol & 0xffffff);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
    }

    FORCEINLINE ~KeyValues();
};

extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void ClearKeyValues_140473210(KeyValues*);
FORCEINLINE KeyValues::~KeyValues()
{
    ClearKeyValues_140473210(this);
}

struct Allocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Free(void*);
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    return g_Allocator_14D40B538;
}

struct FileSystem
{
    struct Methods
    {
        void* slots[41];
        int (*Find)(FileSystem*, const char*);
    }* methods;
    void* base;
};
extern "C" FileSystem* g_Files_14D40B390;
struct Files
{
    int* data;
    s64 capacity, grow;
    int count;
};
struct Path
{
    char* data;
    s64 capacity, grow, count;
    FORCEINLINE void Release(char* text)
    {
        if (grow >= 0 && text)
        {
            if (!g_Allocator_14D40B538) g_Allocator_14D40B538 = GetAllocator_140462930();
            g_Allocator_14D40B538->Free(text);
        }
    }
};

extern "C" void Reset_1404759D0(KeyValues*);
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" KeyValues* Copy_140475760(KeyValues*);
extern "C" void Extract_1403AFA40(KeyValues*, KeyValues*);
extern "C" const char* ReadString_140474AE0(KeyValues*, const char*, const char*);
extern "C" void Assign_14047FA30(Path*, const char*, size_t);
extern "C" bool Load_140473670(KeyValues*, void*, const char*, const char*, void*);
extern "C" void Grow_140225F70(Files*, int);
static FORCEINLINE const char* Name(KeyValues* kv)
{
    return kv ? g_KeySystem_141F105C0.methods->GetName(&g_KeySystem_141F105C0,
        reinterpret_cast<byte*>(&kv->keyName)[3] | (reinterpret_cast<u16*>(&kv->type)[1] << 8)) : "";
}
}

// @decomp va=0x1403afc50 symbol=ExpandPatch_1403AFC50 status=cleaned name=ExpandPatch subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool ExpandPatch_1403AFC50(void*, KeyValues* result, KeyValues** out, KeyValues* base, const char* pathId, Files* __restrict files)
{
    if (files)
    {
        files->count = 0;
        if (files->grow >= 0)
        {
            if (files->data)
            {
                if (!g_Allocator_14D40B538) g_Allocator_14D40B538 = GetAllocator_140462930();
                g_Allocator_14D40B538->Free(files->data);
                files->data = nullptr;
            }
            files->capacity = 0;
        }
    }
    Reset_1404759D0(result);
    if (Compare_140466D30(Name(base), "patch"))
    {
        if (out)
            *out = nullptr;
        return true;
    }
    KeyValues* current = Copy_140475760(base);
    for (int i = 0; i < 10;)
    {
        if (Compare_140466D30(Name(current), "patch"))
            break;
        Extract_1403AFA40(current, result);
        const char* include = ReadString_140474AE0(current, "include", "");
        if (!include)
            break;
        Path path;
        _mm_storeu_si128((__m128i*)&path,_mm_setzero_si128());
        _mm_storeu_si128((__m128i*)&path.grow,_mm_castps_si128(_mm_setzero_ps()));
        Assign_14047FA30(&path, include, strlen(include) + 1);
        delete current->child;
        current->child = nullptr;
        *reinterpret_cast<byte*>(&current->type) = 0;
        void* fs = g_Files_14D40B390 ? &g_Files_14D40B390->base : nullptr;
        s64 length = path.count;
        char* text = path.data;
        if (!Load_140473670(current, fs, length ? text : "", pathId, nullptr))
        {
            delete current;
            path.Release(text);
            return false;
        }
        if (files)
        {
            _addcarry_u64(0,u64(length),0,(u64*)&length);
            int handle = g_Files_14D40B390->methods->Find(g_Files_14D40B390, length ? text : "");
            int slot = files->count;
            Grow_140225F70(files, 1);
            files->data[slot] = handle;
        }
        ++i;
        path.Release(text);
    }
    if (out)
        *out = current;
    else
        delete current;
    return true;
}
} // namespace src_m4

// --- Merged from zqfr_file_list.cpp ---
namespace src_m5 {
// ---------------------------------------------------------------------------
// Source Engine global CUtlLinkedList<T, unsigned short>::AllocInternal
// ---------------------------------------------------------------------------

struct LinkedAlloc_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern LinkedAlloc_IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" LinkedAlloc_IMemAlloc* CreateGlobalMemAlloc(void);

struct LinkedAlloc_Iterator
{
    u16 index;

    LinkedAlloc_Iterator(u16 i) : index(i) {}
};

template<typename Elem>
struct LinkedAlloc_List
{
    Elem* m_pMemory;        // +0x00
    s64 m_nAllocationCount; // +0x08
    typename Elem::GrowthType m_nGrowSize;        // +0x10
    u16 m_Head;             // +0x18
    u16 m_Tail;             // +0x1a
    u16 m_FirstFree;        // +0x1c
    u16 m_ElementCount;     // +0x1e
    u16 m_TotalElements;    // +0x20
    LinkedAlloc_Iterator m_LastAlloc;     // +0x22
    u8 pad_24[4];
    Elem* m_pElements;      // +0x28

    FORCEINLINE bool valid(const LinkedAlloc_Iterator& i) const
    {
        return i.index < u16(m_nAllocationCount);
    }

    FORCEINLINE LinkedAlloc_Iterator next(const LinkedAlloc_Iterator& i) const
    {
        u16 idx = i.index;
        ++idx;
        return valid(idx) ? LinkedAlloc_Iterator(idx) : LinkedAlloc_Iterator(0xffff);
    }

    FORCEINLINE LinkedAlloc_Iterator first() const
    {
        return !valid(0) ? LinkedAlloc_Iterator(0xffff) : LinkedAlloc_Iterator(0);
    }
};

struct LinkedAlloc_Elem16
{
    using GrowthType = s64;
    static constexpr bool cacheFirst = false;
    u64 m_Data;      // +0x00
    u16 m_Previous;  // +0x08
    u16 m_Next;      // +0x0a
    u32 m_pad0c;     // +0x0c
}; // sizeof = 0x10
static_assert(sizeof(LinkedAlloc_Elem16) == 0x10, "LinkedAlloc_Elem16 must be 16 bytes");

template<typename Elem, s64 MinGrow>
static __forceinline void LinkedAlloc_Grow(LinkedAlloc_List<Elem>* self)
{
    s64 nGrowSize = self->m_nGrowSize;

    if (nGrowSize < 0)
        return;
    s64 nNewAlloc = 0;
    s64 nNewSize = self->m_nAllocationCount + 1;
    if (nGrowSize)
    {
        s64 current = nNewSize - 1;
        nNewAlloc = current - current % nGrowSize + nGrowSize;
    }
    else
    {
        nNewAlloc = self->m_nAllocationCount;
        if (!nNewAlloc)
            nNewAlloc = MinGrow;
        while (nNewAlloc < nNewSize)
            nNewAlloc *= 2;
    }
    if ((u16)nNewAlloc < nNewSize)
    {
        if ((u16)nNewAlloc == 0 && nNewSize <= 0xFFFF)
        {
            --nNewAlloc;
        }
        else
        {
            if ((u16)nNewSize != nNewSize)
                return;
            while ((u16)nNewAlloc < nNewSize)
                nNewAlloc = (nNewAlloc + nNewSize) / 2;
        }
    }
    self->m_nAllocationCount = nNewAlloc;
    if (self->m_pMemory)
    {
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Realloc(self->m_pMemory, (size_t)self->m_nAllocationCount * sizeof(Elem));
    }
    else
    {
        size_t bytes = nNewAlloc * sizeof(Elem);
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Alloc(bytes);
    }
}

template<typename Elem, s64 MinGrow>
static __forceinline u16 LinkedAlloc_AllocInternal(LinkedAlloc_List<Elem>* self, int& overflow, int& invalid)
{
    u16 elem;
    u16 first = self->m_FirstFree;
    if (first == 0xFFFF)
    {
        LinkedAlloc_Iterator candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
        if (!self->valid(candidate))
        {
            LinkedAlloc_Grow<Elem, MinGrow>(self);

            self->m_pElements = self->m_pMemory;
            candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
            if (!self->valid(candidate))
            {
                if (overflow < 10)
                    ++overflow;
                return 0xFFFF;
            }
        }

        if (candidate.index == 0xFFFF)
        {
            if (invalid < 10)
                ++invalid;
            return 0xFFFF;
        }
        ++self->m_TotalElements;
        self->m_LastAlloc = candidate;
        elem = candidate.index;
    }
    else
    {
        elem = Elem::cacheFirst ? first : self->m_FirstFree;
        self->m_FirstFree = self->m_pMemory[elem].m_Next;
    }

    self->m_pMemory[elem].m_Next = elem;
    self->m_pMemory[elem].m_Previous = elem;
    return elem;
}

extern LinkedAlloc_List<LinkedAlloc_Elem16> g_list_141877440;
extern int g_overflow_1696A9F00;
extern int g_invalid_1696A9F04;

// @decomp va=0x140392f80 symbol=UtlLinkedList16_AllocGlobal_141877440 status=cleaned name=UtlLinkedList16_AllocGlobal_141877440 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE u16 UtlLinkedList16_AllocGlobal_141877440()
{
    return LinkedAlloc_AllocInternal<LinkedAlloc_Elem16, 2>(&g_list_141877440, g_overflow_1696A9F00, g_invalid_1696A9F04);
}
} // namespace src_m5

// --- Merged from zqfr_file_search.cpp ---
namespace src_m6 {
// Filesystem: implements ImeGetDefaultBounds, FileSearchFirst, WaitForInputMessages, VoiceCodecReset, and 2 more.
extern "C" __declspec(dllimport) void* FindFirstFileExA(const char*, int, void*, int, void*, unsigned);
extern "C" __declspec(dllimport) unsigned MsgWaitForMultipleObjects(unsigned, void*, int, unsigned, unsigned);
extern "C" unsigned Localize_FindIndex_1403A57C0(void*, const char*);
struct InputRect { int left, top, right, bottom; };
// @decomp va=0x14039cff0 symbol=ImeGetDefaultBounds status=cleaned name=ImeGetDefaultBounds subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int ImeGetDefaultBounds(void*, int, int, InputRect* bounds, int* clipped)
{
    if (bounds)
        *bounds = {0, 0, 1, 1};
    if (clipped)
        *clipped = 0;
    return 0;
}
// @decomp va=0x14038e3b0 symbol=FileSearchFirst status=cleaned name=FileSearchFirst subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* FileSearchFirst(void*, const char* pattern, void* data)
{
    return FindFirstFileExA(pattern, 1, data, 0, nullptr, 0);
}
// @decomp va=0x14039ef30 symbol=WaitForInputMessages status=cleaned name=WaitForInputMessages subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void WaitForInputMessages(u8* self, int timeout)
{
    MsgWaitForMultipleObjects(1, self + 0x17c8, 0, timeout >= 0 ? timeout : -1, 0x1cbf);
}
// @decomp va=0x140364f60 symbol=VoiceCodecReset status=cleaned name=VoiceCodecReset subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool VoiceCodecReset(void*** self)
{
    using Control = void(*)(void*, int, void*);
    reinterpret_cast<Control>((*reinterpret_cast<void***>(self[2]))[10])(self[2], 26, nullptr);
    reinterpret_cast<Control>((*reinterpret_cast<void***>(self[3]))[11])(self[3], 26, nullptr);
    return true;
}
// @decomp va=0x1403a5780 symbol=LocalizeFindValueSafe status=cleaned name=LocalizeFindValueSafe subsys=files_and_rpak
extern "C" DECOMP_NOINLINE const wchar_t* LocalizeFindValueSafe(u8* self, const char* token)
{
    unsigned index = Localize_FindIndex_1403A57C0(self, token);
    if (index != ~0u)
    {
        const u8* table = *reinterpret_cast<u8**>(self + 0x50);
        int offset = *reinterpret_cast<const int*>(table + u64(index) * 32 + 16);
        const wchar_t* result = *reinterpret_cast<wchar_t**>(self + 0xa0) + offset;
        if (result)
            return result;
    }
    return L"";
}
// @decomp va=0x1403aa3e0 symbol=CountActiveColorLookups status=cleaned name=CountActiveColorLookups subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int CountActiveColorLookups(u8* self)
{
    int count = 0;
    for (int i = 0; i < *reinterpret_cast<int*>(self + 32); ++i)
    {
        if (i >= 3 || (*reinterpret_cast<float***>(self + 8))[i][7] <= 0.0f)
            break;
        ++count;
    }
    return count;
}
} // namespace src_m6

// --- Merged from zqfr_file_state.cpp ---
namespace src_m7 {
// Filesystem: accessors and flag updates for file state handles and buffers.

// @decomp va=0x1403ae030 symbol=FileState_Remaining status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int FileState_Remaining(const volatile int* state)
{
    int used = state[11];
    return state[10] - used;
}

// @decomp va=0x14039ca30 symbol=FileState_FirstBuffer status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE u8* FileState_FirstBuffer(u8* state, int* size)
{
    *size = *reinterpret_cast<int*>(state + 0xf8 + 0x94ULL * state[0x17f2]);
    return state + 0x78 + 0x94ULL * state[0x17f2];
}

// @decomp va=0x14039ca60 symbol=FileState_SecondBuffer status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE u8* FileState_SecondBuffer(u8* state, int* size)
{
    *size = *reinterpret_cast<int*>(state + 0x220 + 0x94ULL * state[0x17f2]);
    return state + 0x1a0 + 0x94ULL * state[0x17f2];
}

// @decomp va=0x14039ceb0 symbol=FileState_PushEvent status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int FileState_PushEvent(u8* state)
{
    if (state[0x17e4] < 32)
    {
        reinterpret_cast<int*>(state + 0x1734)[state[0x17e4]] = 211;
        ++state[0x17e4];
    }
    return 0;
}

// @decomp va=0x1403997c0 symbol=FileState_RefreshHandle status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FileState_RefreshHandle(void** state)
{
    using Query = void*(*)(void*);
    state[3] = static_cast<Query*>(state[4])[1](state[2]);
}

// @decomp va=0x1403b6370 symbol=FileState_UpdateFlags status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FileState_UpdateFlags(u8* state)
{
    using Query = bool(*)(u8*);
    auto& table = *reinterpret_cast<Query**>(state);
    auto& flags = *reinterpret_cast<unsigned*>(state + 0x38);
    if (table[139](state))
        flags &= ~1u;
    if (table[140](state))
        flags &= ~2u;
}
} // namespace src_m7

// --- Merged from zqfr_file_table.cpp ---
namespace src_m8 {
// Filesystem: destroys a file table and releases its tree entries.

namespace
{
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

static Allocator* allocator;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" const void* g_FileTable_141357E60[];
extern "C" const void* g_BaseTable_141324A78[];

struct Memory
{
    void* data;
    s64 capacity;
    s64 growSize;

    FORCEINLINE void Purge()
    {
        if (growSize >= 0)
        {
            if (data)
            {
                if (!allocator)
                    allocator = CreateGlobalMemAlloc();
                allocator->Free(data);
                data = nullptr;
            }
            capacity = 0;
        }
    }
};

struct Vector
{
    Memory storage;
    int count;

    FORCEINLINE void Purge()
    {
        count = 0;
        storage.Purge();
    }

    FORCEINLINE void Destroy()
    {
        Purge();
        storage.Purge();
    }
};

struct Tree
{
    void* compare;
    Memory storage;
    int root, count, firstFree, last;
    void* elements;
};

struct FileTable
{
    const void** methods;
    u8 reserved[0x40];
    Tree entries;
    Vector lists[3];
    Tree index;
    u8 padding[8];
    Vector extra;
    Memory scratch;
};

extern "C" void TreeRemoveAll_1403A6B50(Tree*);
extern "C" void TreePurge_1403A6990(Tree*);
}

// @decomp va=0x1403a3580 symbol=FileTable_Destroy status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FileTable_Destroy(FileTable* self)
{
    self->methods = g_FileTable_141357E60;
    self->lists[0].Purge();
    self->lists[1].Purge();
    self->lists[2].Purge();
    self->scratch.Purge();
    self->extra.Destroy();

    Tree& index = self->index;
    TreeRemoveAll_1403A6B50(&index);
    index.firstFree = -1;
    index.storage.Purge();
    index.last = -1;
    index.storage.Purge();

    self->lists[2].Destroy();
    self->lists[1].Destroy();
    self->lists[0].Destroy();
    TreePurge_1403A6990(&self->entries);
    self->entries.storage.Purge();
    self->methods = g_BaseTable_141324A78;
}
} // namespace src_m8

// --- Merged from zqfr_find_iterator.cpp ---
namespace src_m9 {
// Filesystem: tears down a directory find iterator and frees its lists.

namespace
{
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

static Allocator* allocator;
extern "C" Allocator* CreateGlobalMemAlloc();

struct Memory
{
    void* data;
    s64 capacity;
    s64 growSize;

    FORCEINLINE void Purge()
    {
        if (growSize >= 0)
        {
            if (data)
            {
                if (!allocator)
                    allocator = CreateGlobalMemAlloc();
                allocator->Free(data);
                data = nullptr;
            }
            capacity = 0;
        }
    }
};

struct Vector
{
    Memory storage;
    int count;

    FORCEINLINE void Purge()
    {
        count = 0;
        storage.Purge();
    }

    FORCEINLINE void Destroy()
    {
        Purge();
        storage.Purge();
    }
};

struct Tree
{
    void* compare;
    Memory storage;
    byte nodes[24];
};

struct FindIterator
{
    byte reserved[0x148];
    Vector filenames;
    byte handle[8];
    Vector visited;
    byte symbol[8];
    Tree records;
    Vector pending;
    Vector loaded;
};
extern "C" void DestroyElements_14038D200(Vector*);
extern "C" void TreeFreeValues_140224560(Tree*);
extern "C" void PurgeTree_140224700(Tree*);
}

// @decomp va=0x14038a090 symbol=DestroyFindIterator_14038A090 status=cleaned name=DestroyFindIterator subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void DestroyFindIterator_14038A090(FindIterator* state)
{
    DestroyElements_14038D200(&state->loaded);
    state->loaded.Purge();
    state->loaded.storage.Purge();
    DestroyElements_14038D200(&state->pending);
    state->pending.Purge();
    state->pending.storage.Purge();
    Tree* records = &state->records;
    TreeFreeValues_140224560(records);
    PurgeTree_140224700(records);
    PurgeTree_140224700(records);
    records->storage.Purge();
    state->visited.Purge();
    state->visited.storage.Purge();
    state->filenames.Purge();
    state->filenames.storage.Purge();
}
} // namespace src_m9

// --- Merged from zqfr_frequency.cpp ---
namespace src_m10 {
// Localization: reads character frequency data for a language from the filesystem.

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

    FORCEINLINE bool CheckPut(ptrdiff_t size)
    {
        if ((error & 1) || (flags & 8))
            return false;
        if (put < offset || capacity < put - offset + size)
        {
            if (!putOverflow(this, size))
            {
                error |= 1;
                return false;
            }
        }
        return true;
    }

    FORCEINLINE void Terminate(ptrdiff_t end)
    {
        if (end > maxPut)
        {
            if (!(flags & 8) && !(error & 1))
            {
                if (CheckPut(1))
                    data[end - offset] = 0;
                else
                    error &= ~1;
            }
            maxPut = end;
        }
    }
};
}
extern "C" void BufferPrintf_14047EEA0(Buffer*, const char*, ...);


namespace
{
struct Localize
{
    byte pad[0x140];
    Buffer buffer;
    byte reserved[0xe];
    bool loaded;
};
struct FileSystem
{
    void* base;
    void** methods;
};
extern "C" FileSystem* g_FileSystem_14D40B390;
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);

FORCEINLINE void PutShort(Buffer* b, u16 value)
{
    if (!(b->flags & 1))
    {
        if (b->CheckPut(2))
        {
            *reinterpret_cast<u16*>(&b->data[b->put - b->offset]) = value;
            b->put += 2;
            b->Terminate(b->put);
        }
    }
    else
        BufferPrintf_14047EEA0(b, "%hu", value);
}
}

// @decomp va=0x1403a67a0 symbol=Localize_Frequency_1403A67A0 status=cleaned name=Localize_Frequency subsys=files_and_rpak
extern "C" DECOMP_NOINLINE wchar_t* Localize_Frequency_1403A67A0(Localize* self, const char* language)
{
    if (!self->loaded)
    {
        self->loaded = true;
        char path[128];
        Format_14047CBE0(path, sizeof(path), "resource/%s_frequency.txt", language);
        auto b = &self->buffer;
        using ReadFile = bool (*)(void*, const char*, const char*, Buffer*, size_t, size_t, void*);
        auto fs = g_FileSystem_14D40B390;
        reinterpret_cast<ReadFile>(fs->methods[14])(&fs->methods, path, "GAME", b, 0, 0, nullptr);
        size_t length = self->buffer.put / sizeof(wchar_t);
        PutShort(b, 0);
        auto data = reinterpret_cast<wchar_t*>(b->data);
        if (*data == 0xfffe)
        {
#pragma loop(no_vector)
            for (size_t i = 0; i < length; ++i)
                data[i] = _rotl16(data[i], 8);
        }
    }
    wchar_t* data;
    if (self->buffer.put > 2)
    {
        data = reinterpret_cast<wchar_t*>(self->buffer.data);
        if (*data == 0xfeff)
        {
            u64 p;
            _addcarry_u64(0, u64(data), 2, &p);
            data = reinterpret_cast<wchar_t*>(p);
        }
        return data;
    }
    return nullptr;
}
} // namespace src_m10

// --- Merged from zqfr_hardware_patch.cpp ---
namespace src_m11 {
// Material system: looks up a GPU-level hardware patch KeyValues section for a material.

namespace
{
extern "C" int* g_GpuLevel_1418845D8;
extern "C" void** g_MaterialSystem_141F03730;
extern "C" void* FindKey_1404744E0(void*, const char*, bool);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
extern "C" void* Material_FindPatchKV(const char*, const char*, void*);

__forceinline void* FindGpuPatch(const char* prefix, const char* name, void* kv)
{
    void* result = FindKey_1404744E0(kv, name, false);
    if (result)
        return result;
    char key[256];
    Format_14047CBE0(key, sizeof(key), "%s_%s", prefix, name);
    return FindKey_1404744E0(kv, key, false);
}

__forceinline int FeatureLevel()
{
    return reinterpret_cast<int(*)(void*)>(g_MaterialSystem_141F03730[11])(&g_MaterialSystem_141F03730);
}
}

// @decomp va=0x1403ac000 symbol=FindMaterialHardwarePatch status=cleaned name=FindMaterialHardwarePatch subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* FindMaterialHardwarePatch(const char* prefix, void* kv)
{
    int gpu = g_GpuLevel_1418845D8[27];
    void* result;
    if (gpu < 1 && (result = FindGpuPatch(prefix, "GPU<1", kv)))
        return result;
    if (gpu < 2 && (result = FindGpuPatch(prefix, "GPU<2", kv)))
        return result;
    if (gpu >= 1 && (result = Material_FindPatchKV(prefix, "GPU>=1", kv)))
        return result;
    if (gpu >= 2 && (result = Material_FindPatchKV(prefix, "GPU>=2", kv)))
        return result;

    if (FeatureLevel() < 90 && (result = Material_FindPatchKV(prefix, "<DX90", kv)))
        return result;
    if (FeatureLevel() < 95 && (result = Material_FindPatchKV(prefix, "<DX95", kv)))
        return result;
    if (FeatureLevel() < 92 && (result = Material_FindPatchKV(prefix, "<DX90_20b", kv)))
        return result;
    if (FeatureLevel() >= 92 && (result = Material_FindPatchKV(prefix, ">=DX90_20b", kv)))
        return result;
    if (FeatureLevel() <= 90 && (result = Material_FindPatchKV(prefix, "<=DX90", kv)))
        return result;
    if (FeatureLevel() >= 90 && (result = Material_FindPatchKV(prefix, ">=DX90", kv)))
        return result;
    if (FeatureLevel() > 90 && (result = Material_FindPatchKV(prefix, ">DX90", kv)))
        return result;

    if (reinterpret_cast<int(*)(void*)>(g_MaterialSystem_141F03730[23])(&g_MaterialSystem_141F03730))
    {
        if ((result = Material_FindPatchKV(prefix, "hdr_dx9", kv)))
            return result;
        if ((result = Material_FindPatchKV(prefix, "hdr", kv)))
            return result;
    }
    else if ((result = Material_FindPatchKV(prefix, "ldr", kv)))
        return result;

    if (reinterpret_cast<bool(*)(void*)>(g_MaterialSystem_141F03730[26])(&g_MaterialSystem_141F03730))
        if ((result = Material_FindPatchKV(prefix, "srgb", kv)))
            return result;
    if (FeatureLevel() >= 90 && (result = Material_FindPatchKV(prefix, "dx9", kv)))
        return result;
    return nullptr;
}
} // namespace src_m11
