// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>
#include <cstring>

// --- Merged from sc4_append_entry.cpp ---
namespace src_m0 {
// CUtlVector<Record> append helper querying a global interface for entry metadata.


namespace AppendEntry
{
struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

struct RecordMgr
{
    void** vtbl;
    bool QueryFlag()
    {
        return reinterpret_cast<bool (*)(void*)>(vtbl[0xf8 / 8])(this);
    }
    void* Lookup(void* key)
    {
        return reinterpret_cast<void* (*)(void*, void*)>(vtbl[0x138 / 8])(this, key);
    }
};

extern "C" VectorAllocator* g_pMemAlloc_14D40B538;
extern "C" VectorAllocator* CreateGlobalMemAlloc_140462930();
extern "C" RecordMgr* g_pRecordMgr_14D40B358;

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <size_t ElemSize>
struct TailStorage
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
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
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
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
            m_pMemory = (u8*)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct TailVector
{
    TailStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                     // +0x18

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }
};

struct Record
{
    bool flag;
    void* key;
    void* value;
};
}
using namespace AppendEntry;

// @decomp va=0x140283c00 symbol=AppendEntry_140283C00 status=cleaned name=sub_140283c00 subsys=engine_core
extern "C" DECOMP_NOINLINE void AppendEntry_140283C00(TailVector<24>* list, void* key)
{
    Record item;
    item.key = key;
    item.flag = g_pRecordMgr_14D40B358->QueryFlag();
    item.value = g_pRecordMgr_14D40B358->Lookup(key);
    int index = list->m_Size;
    list->AddMultipleToTail(1);
    reinterpret_cast<Record*>(list->m_Memory.m_pMemory)[index] = item;
}
} // namespace src_m0

// --- Merged from zq2e_binds.cpp ---
namespace src_m1 {
namespace
{
struct InputSystem
{
    struct Methods
    {
        void* beforeTick[12];
        int (*GetTick)(InputSystem*);
        void* beforeKeyName[12];
        const char* (*GetKeyName)(InputSystem*, int);
    }* methods;
};

struct InputClient
{
    struct Methods
    {
        void* beforeBindingChanged[82];
        void (*BindingChanged)(InputClient*, int, const char*, const char*);
    }* methods;
};

struct Allocator
{
    struct Methods
    {
        void* beforeAlloc;
        void* (*Alloc)(Allocator*, size_t);
        void* beforeFree[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

struct KeyState
{
    char* bindings[2];
    int owner;
    int pressed;
    char reserved[12];
    bool changed;
};

struct InputEvent
{
    int type;
    int tick;
    int key;
    int data2;
    int data3;
};

extern "C" char* g_keys_160676EE0[];
extern "C" InputSystem* g_input_14D40B380;
extern "C" InputClient* g_client_14B37C3C0;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" bool g_BindingsChanged_1606865D4;
extern "C" const char g_EmptyBinding_141324120[];
extern "C" void Input_Event_140242970(InputEvent*, int);
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" char* CopyBinding_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE Allocator* GetAllocator()
{
    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
    {
        allocator = CreateGlobalMemAlloc();
        g_Allocator_14D40B538 = allocator;
    }
    return allocator;
}

static FORCEINLINE void ClearBinding(int key, ptrdiff_t slot)
{
    if (key == -1)
        return;
    char*& binding = g_keys_160676EE0[static_cast<ptrdiff_t>(key) * 5 + slot];
    KeyState& state = reinterpret_cast<KeyState*>(g_keys_160676EE0)[key];
    if (state.pressed)
    {
        InputSystem* input = g_input_14D40B380;
        InputEvent event = {1, input->methods->GetTick(input), key, 0, 0};
        Input_Event_140242970(&event, 1);
        state.changed = true;
    }
    if (char* previous = binding)
    {
        char lead = previous[0];
        _ReadWriteBarrier();
        if (lead == g_EmptyBinding_141324120[0])
            return;
        Allocator* allocator = GetAllocator();
        allocator->methods->Free(allocator, previous);
        binding = nullptr;
    }

    Allocator* allocator = GetAllocator();
    auto* replacement = static_cast<char*>(allocator->methods->Alloc(allocator, 1));
    CopyBinding_1411BD6D0(replacement, g_EmptyBinding_141324120, 1);
    InputClient* client = g_client_14B37C3C0;
    replacement[0] = '\0';
    binding = replacement;
    g_BindingsChanged_1606865D4 = true;
    if (client)
    {
        InputSystem* input = g_input_14D40B380;
        const auto* methods = client->methods;
        auto* inputMethods = reinterpret_cast<InputSystem::Methods*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(input->methods))));
        auto* name = inputMethods->GetKeyName(input, key);
        methods->BindingChanged(g_client_14B37C3C0, key, name, replacement);
    }
}
}

// @decomp va=0x140241f30 symbol=ClearControllerBindings_140241F30 status=cleaned name=ClearControllerBindings subsys=engine_core
extern "C" void ClearControllerBindings_140241F30()
{
    for (int key = 0x73; key < 0xf2; ++key)
        for (ptrdiff_t slot = 0; slot < 2; ++slot)
            ClearBinding(key, slot);
}
} // namespace src_m1

// --- Merged from zq2e_startup.cpp ---
namespace src_m2 {
namespace
{
extern "C" void TraceInitImpl_14029A1D0(const char*, const char*);
static DECOMP_NOINLINE void TraceInit_14029A1D0(void*, const char* init, const char* shutdown)
{
    TraceInitImpl_14029A1D0(init, shutdown);
}
extern "C" __declspec(dllexport) void KeepStartupTrace(const char* init, const char* shutdown)
{
    TraceInit_14029A1D0(nullptr, init, shutdown);
}

struct StartupInfo
{
    void* instance;
    char baseDirectory[260];
    char initialMod[260];
    char initialGame[260];
    int flags;
    void* context;
};
static_assert(sizeof(StartupInfo) == 800, "StartupInfo size");

struct EngineAPI
{
    byte pad[24];
    StartupInfo info;
};

struct FileInterface
{
    void** vtable;
    template<int Slot, class R, class... A>
    FORCEINLINE R Call(A... args)
    {
        return reinterpret_cast<R (*)(FileInterface*, A...)>(vtable[Slot])(this, args...);
    }
};

extern "C" FileInterface* g_FileSystem_14D40B390;
extern "C" bool g_StartupSet_1696A9E88;
extern "C" char g_BaseDir_1699EDD00[260];
extern "C" char* g_BaseDirectory_160676EC0;
extern "C" void InitFilesystem_140210F70(const char*);
}

// @decomp va=0x140342da0 symbol=EngineAPI_SetStartupInfo_140342DA0 status=cleaned name=CEngineAPI::SetStartupInfo subsys=engine_core
extern "C" DECOMP_NOINLINE bool EngineAPI_SetStartupInfo_140342DA0(EngineAPI* self, const StartupInfo* info)
{
    if (!g_StartupSet_1696A9E88)
    {
        strncpy(g_BaseDir_1699EDD00, info->baseDirectory, 260);
        g_BaseDir_1699EDD00[259] = 0;
        g_BaseDirectory_160676EC0 = g_BaseDir_1699EDD00;
        self->info = *info;
        char path[260];
        auto fs = *reinterpret_cast<FileInterface* volatile*>(&g_FileSystem_14D40B390);
        if (!fs->Call<40, bool>(path, 260))
            path[0] = 0;
        size_t length = strlen(path);
        size_t append = 15;
        if (length + append >= sizeof(path))
            append = sizeof(path) - 1 - length;
        if (append)
            strncat(path, "/vpk/enable.txt", append)[259] = 0;
        for (char* p = path; *p; ++p)
            if (*p == '/' || *p == '\\')
                *p = '/';
        if (g_FileSystem_14D40B390[1].Call<10, bool>(path, nullptr))
        {
            g_FileSystem_14D40B390->Call<78, void>();
            g_FileSystem_14D40B390->Call<12, void>(".", "MAIN", 1);
            g_FileSystem_14D40B390->Call<92, void>("vpk/client_frontend.bsp");
        }
        TraceInit_14029A1D0(nullptr, "COM_InitFilesystem( m_StartupInfo.m_szInitialMod )", "COM_ShutdownFileSystem()");
        InitFilesystem_140210F70(self->info.initialMod);
        g_StartupSet_1696A9E88 = true;
    }
    return true;
}
} // namespace src_m2

// --- Merged from zq2r_lump_sizes.cpp ---
namespace src_m3 {
namespace
{
struct MapLump
{
    byte reserved[8];
    unsigned size;
    byte tail[12];
};

extern "C" unsigned g_MapLumpCount_16705B9E8;
extern "C" MapLump g_MapLumps_167043860[];
}

// @decomp va=0x1402702d0 symbol=SumMapLumpSizes_1402702D0 status=cleaned name=SumMapLumpSizes subsys=engine_core
extern "C" DECOMP_NOINLINE unsigned SumMapLumpSizes_1402702D0()
{
    const unsigned count = g_MapLumpCount_16705B9E8;
    unsigned total = 0;
    for (unsigned index = 0; index < count; ++index)
        total += g_MapLumps_167043860[index].size;
    return total;
}
} // namespace src_m3

// --- Merged from zqec_allocate72.cpp ---
namespace src_m4 {
// Engine core: allocates and initializes a 72-byte red-black tree record.

namespace
{
struct Allocator
{
    virtual void* Reserved0() = 0;
    virtual void* Allocate(size_t) = 0;
    virtual void* Reserved2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

struct Node
{
    u16 left, right, parent, color;
    int id;
    u64 data[4];
    int count;
    u64 more[2];
};
struct Tree
{
    u64 reserved;
    Node* memory;
    s64 capacity;
    s64 growSize;
    u16 root, size, firstFree, lastAllocated;
    Node* nodes;

    FORCEINLINE void Grow()
    {
        s64 grow = growSize;
        if (grow < 0)
            return;
        s64 requested = capacity + 1;
        s64 count = capacity;
        if (grow)
        {
            s64 current = requested - 1;
            count = current - current % grow + grow;
        }
        else
        {
            if (!count)
                count = 1;
            while (count < requested)
                count *= 2;
        }
        if (u16(count) < requested)
        {
            if (u16(count) == 0 && requested <= 0xffff)
                --count;
            else
            {
                if (u16(requested) != requested)
                    return;
                while (u16(count) < requested)
                    count = (count + requested) / 2;
            }
        }
        capacity = count;
        if (memory)
        {
            if (!g_MemAlloc_14D40B538)
                g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            memory = static_cast<Node*>(g_MemAlloc_14D40B538->Reallocate(memory, capacity * sizeof(Node)));
        }
        else
        {
            size_t bytes = count * sizeof(Node);
            if (!g_MemAlloc_14D40B538)
                g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            memory = static_cast<Node*>(g_MemAlloc_14D40B538->Allocate(bytes));
        }
    }

    struct Iterator
    {
        u16 index;
        FORCEINLINE Iterator(u16 value) : index(value) {}
    };
    FORCEINLINE bool IsValid(const Iterator& it) const
    {
        return it.index < u16(capacity);
    }
    FORCEINLINE Iterator After(const Iterator& it) const
    {
        u16 index = it.index;
        ++index;
        return IsValid(index) ? Iterator(index) : Iterator(0xffff);
    }
    FORCEINLINE Iterator First() const
    {
        return IsValid(0) ? Iterator(0) : Iterator(0xffff);
    }
    FORCEINLINE Iterator NextIndex() const
    {
        return IsValid(lastAllocated) ? After(lastAllocated) : First();
    }
};
}

// @decomp va=0x14026bd70 symbol=AllocateTreeRecord_14026BD70 status=cleaned name=AllocateTreeRecord subsys=engine_core
extern "C" DECOMP_NOINLINE u16 AllocateTreeRecord_14026BD70(Tree* tree)
{
    u16 index;
    if (tree->firstFree == 0xffffu)
    {
        Tree::Iterator next = tree->NextIndex();
        if (!tree->IsValid(next))
        {
            tree->Grow();
            next = tree->NextIndex();
        }
        tree->lastAllocated = next.index;
        index = tree->lastAllocated;
    }
    else
    {
        index = tree->firstFree;
        tree->firstFree = tree->memory[tree->firstFree].right;
    }
    _ReadWriteBarrier();
    const size_t offset = static_cast<size_t>(index) * sizeof(Node);
    byte* storage = reinterpret_cast<byte*>(tree->memory);
    Node& node = *reinterpret_cast<Node*>(storage + offset);
    *reinterpret_cast<int*>(storage + offset + 8) = -1;
    node.data[0] = 0;
    node.data[1] = 0;
    node.data[2] = 0;
    node.data[3] = 0;
    node.count = 0;
    node.more[0] = 0;
    node.more[1] = 0;
    tree->nodes = tree->memory;
    return index;
}
} // namespace src_m4

// --- Merged from zqec_base20.cpp ---
namespace src_m5 {
// Engine networking: applies baseline delta-encoded properties from a message reader.

namespace
{
struct MessageReader
{
    byte pad[8];
    bool overflow;
    byte reserved[7];
    s64 bitCount;
    int byteCount, reserved2;
    u32 word;
    int available;
    const u32* next;
    const u32* end;
    const u32* start;

    FORCEINLINE s64 Position() const
    {
        if (!start) return 0;
        s64 bits = 8 * ((byteCount & 3) + (next - start) * 4 - 4) + (32 - available);
        return bits < bitCount ? bits : bitCount;
    }
};

struct Property
{
    int type;
};

struct PropertyFunctions
{
    void (*skip)(Property*, MessageReader*);
    void* other[5];
};

struct EncodedIndex
{
    u64 value;
    byte bits;
};

struct CopyContext
{
    bool terminate;
    void* writer;
    int last;
};

extern "C" PropertyFunctions g_PropFunctions_141717008[];
extern "C" EncodedIndex* g_EncodedIndices_14C198A88;
extern "C" bool Seek_140479E60(MessageReader*, s64);
extern "C" void WriteBits_14046D130(void*, const void*, s64);
extern "C" void CopyBits_14046D400(void*, MessageReader*, s64);
}

static DECOMP_NOINLINE void CopyEncodedProperty(Property* property, void*, int index,
    MessageReader* reader, CopyContext* context)
{
    int start = static_cast<int>(reader->Position());
    g_PropFunctions_141717008[property->type].skip(property, reader);
    int end = static_cast<int>(reader->Position());
    Seek_140479E60(reader, start);

    int delta = index - context->last;
    context->last = index;
    const EncodedIndex& entry = g_EncodedIndices_14C198A88[delta - 1];
    WriteBits_14046D130(context->writer, &entry.value, entry.bits);
    CopyBits_14046D400(context->writer, reader, end - start);
}
struct Decoder
{
    byte pad[24];
    Property** properties;
};
struct RecvTable
{
    byte pad[1216];
    Decoder* decoder;
    const char* name;
};
struct Writer
{
    byte pad[20];
    bool overflow;
};
struct IndexReader
{
    MessageReader* input;
    bool finished;
    int last;

    IndexReader(MessageReader* reader) : input(reader), finished(false), last(-1) {}
};
extern "C" int NextIndex_140214680(IndexReader*);
extern "C" void Error_140464C60(const char*, ...);

// @decomp va=0x14021c400 symbol=ApplyBaselineDeltas_14021C400 status=cleaned name=ApplyBaselineDeltas subsys=engine_core
extern "C" int ApplyBaselineDeltas_14021C400(RecvTable* table, MessageReader* base, MessageReader* updates, Writer* writer)
{
    if (!table || !updates || !writer)
        Error_140464C60("RecvTable_UseBaselinePlusDeltasForChangesToEveryField: invalid parameters passed.");
    Decoder* decoder = table->decoder;
    if (!decoder)
        Error_140464C60("RecvTable_UseBaselinePlusDeltasForChangesToEveryField: table '%s' is missing its decoder.", table->name);
    int count = 0;
    IndexReader a(base);
    IndexReader b(updates);
    CopyContext dst;
    dst.writer = writer;
    dst.last = -1;
    dst.terminate = true;
    int oldIndex = 65535;
    if (base)
        oldIndex = NextIndex_140214680(&a);
    int index = NextIndex_140214680(&b);
    for (;;)
    {
        while (oldIndex < index)
        {
            CopyEncodedProperty(decoder->properties[oldIndex], nullptr, oldIndex, base, &dst);
            oldIndex = NextIndex_140214680(&a);
        }
        if (index == 65535)
            break;
        if (oldIndex == index)
        {
            Property* prop = decoder->properties[oldIndex];
            g_PropFunctions_141717008[prop->type].skip(prop, base);
            oldIndex = NextIndex_140214680(&a);
        }
        CopyEncodedProperty(decoder->properties[index], nullptr, index, updates, &dst);
        ++count;
        index = NextIndex_140214680(&b);
    }
    if ((base && base->overflow) || updates->overflow || writer->overflow)
        Error_140464C60("RecvTable_UseBaselinePlusDeltasForChangesToEveryField: overflowed in RecvTable '%s'.", table->name);
    if (dst.terminate)
    {
        const EncodedIndex& entry = g_EncodedIndices_14C198A88[2047];
        WriteBits_14046D130(dst.writer, &entry.value, entry.bits);
    }
    return count;
}
} // namespace src_m5

// --- Merged from zqec_cmd64.cpp ---
namespace src_m6 {
struct Writer
{
    unsigned* data;
    int bytes, bits, pos;
    bool overflow, assertOverflow;
    const char* name;
};
struct Message
{
    struct Methods
    {
        void* slots[5];
        bool (*Write)(Message*, Writer*);
        bool (*Reliable)(Message*);
        void* unused;
        int (*Type)(Message*);
        int (*Group)(Message*);
    }* methods;
    int group;
    bool reliable;
    void* channel;
    u64 reserved;
    const char* text;
    char storage[1024];
};
struct Channel
{
    byte pad[32];
    void* lock;
    Writer reliable;
    byte other[24];
    Writer unreliable;
    byte reserved[0x1a30];
    int type;
};
extern "C" Channel* g_Channel_14180A0F0;
extern "C" Message::Methods g_MessageMethods_141344810;
extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];
static DECOMP_NOINLINE void WriteCheckedBits_1401F9620(Writer* writer, unsigned value, int bits, bool = true, const char* = nullptr)
{
    if (writer->pos + bits > writer->bits)
    {
        writer->pos = writer->bits;
        writer->overflow = true;
        return;
    }
    unsigned word = writer->pos >> 5;
    unsigned offset = writer->pos & 31;
    unsigned& dest = writer->data[word];
    dest &= g_WriteMasks_14D40D6A0[offset][bits];
    dest |= value << offset;
    int available = 32 - offset;
    if (available < bits)
    {
        ++word;
        unsigned& next = writer->data[word];
        next &= g_WriteMasks_14D40D6A0[0][bits - available];
        next |= value >> available;
    }
    writer->pos += bits;
}
__declspec(dllexport) DECOMP_NOINLINE void WriteCommandBits(Writer* writer, unsigned value, int bits)
{
    WriteCheckedBits_1401F9620(writer, value, bits);
}


namespace
{
struct Command
{
    int source, count;
    s64 offset;
    char text[1024];
    const char* args[64];
    FORCEINLINE const char* Name() const { if (count <= 0) return ""; return args[0]; }
};
extern "C"
{
extern void (*Acquire_141296960)(void*);
extern void (*Release_141296968)(void*);
char* Cat_1411C1A80(char*, const char*, size_t);
const char* Search_14119E548(const char*, const char*);
void Transmit_140261D10(Channel*, bool);
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

int Format_14047CBE0(char*, size_t, const char*, ...);
__declspec(dllexport) DECOMP_NOINLINE int CompareCommandNames(const char* a, const char* b)
{
    return Compare_140466D30(a, b);
}
}
template<size_t N> static FORCEINLINE void Append(char (&out)[N], const char* text)
{
    size_t size = strlen(out);
    size_t length = strlen(text);
    if (size + length >= N)
        length = N - 1 - size;
    if (length)
        Cat_1411C1A80(out, text, length)[N - 1] = 0;
}
}

// @decomp va=0x14020f060 symbol=ForwardCommand_14020F060 status=cleaned name=sub_14020f060 subsys=engine_core
extern "C" DECOMP_NOINLINE void ForwardCommand_14020F060(Command* cmd)
{
    char text[1024];
    text[0] = 0;
    if (Compare_140466D30(cmd->Name(), "cmd"))
    {
        Append(text, cmd->Name());
        Append(text, " ");
    }
    if (cmd->count > 1)
        Append(text, cmd->offset ? cmd->text + cmd->offset : "");
    Channel* channel = g_Channel_14180A0F0;
    if (channel)
    {
        Message msg;
        msg.methods = &g_MessageMethods_141344810;
        msg.reliable = true;
        msg.group = 0;
        msg.channel = nullptr;
        msg.text = text;
        msg.reserved = 0;
        if (channel->type)
        {
            Writer* writer = &channel->unreliable;
            if (msg.methods->Reliable(&msg))
                writer = &channel->reliable;
            if (writer != &channel->unreliable || ((writer->bits - writer->pos) & ~7) >= 2048)
            {
                writer = reinterpret_cast<Writer*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(writer))));
                Acquire_141296960(&channel->lock);
                msg.methods->Group(&msg);
                WriteCheckedBits_1401F9620(writer, msg.methods->Type(&msg), 7);
                if (!writer->overflow)
                    msg.methods->Write(&msg, writer);
                Release_141296968(&channel->lock);
            }
        }
        if (Search_14119E548(text, "disconnect"))
            Transmit_140261D10(g_Channel_14180A0F0, false);
    }
}
} // namespace src_m6

// --- Merged from zqec_copy70.cpp ---
namespace src_m7 {
struct Writer
{
    unsigned* data;
    int bytes, bits, pos;
    bool overflow, assertOverflow;
    const char* name;
};
extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];
static FORCEINLINE void WriteUnsigned(Writer* writer, unsigned value, int bits, bool = true, const char* = nullptr)
{
    if (writer->pos + bits > writer->bits)
    {
        writer->pos = writer->bits;
        writer->overflow = true;
        return;
    }
    unsigned word = writer->pos >> 5;
    unsigned offset = writer->pos & 31;
    unsigned& dest = writer->data[word];
    dest &= g_WriteMasks_14D40D6A0[offset][bits];
    dest |= value << offset;
    int available = 32 - offset;
    if (available < bits)
    {
        ++word;
        unsigned& next = writer->data[word];
        next &= g_WriteMasks_14D40D6A0[0][bits - available];
        next |= value >> available;
    }
    writer->pos += bits;
}
static DECOMP_NOINLINE void WriteCheckedBits_1401F9620(Writer* writer, unsigned value, int bits, bool = true, const char* = nullptr)
{
    WriteUnsigned(writer, value, bits);
}

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct MessageReader
{
    void* vtable;
    bool overflow;
    byte reserved[7];
    s64 bitCount;
    int byteCount, reserved2;
    u32 word;
    int available;
    const u32* next;
    const u32* end;
    const u32* start;

    FORCEINLINE void Grab(bool immediate)
    {
        if (next == end)
        {
            available = 1;
            word = 0;
            ++next;
            if (immediate) overflow = true;
        }
        else if (next > end)
        {
            if (!overflow) overflow = true;
            word = 0;
        }
        else
            word = *next++;
    }

    FORCEINLINE u32 Read(int bits)
    {
        if (available >= bits)
        {
            u32 result = word & g_BitMasks_141314490[bits];
            available -= bits;
            if (available)
                word = word >> bits;
            else
            {
                available = 32;
                Grab(false);
            }
            return result;
        }
        else
        {
            u32 result = word;
            bits -= available;
            Grab(true);
            if (overflow)
                return 0;
            result |= (word & g_BitMasks_141314490[bits]) << available;
            available = 32 - bits;
            word >>= bits;
            return result;
        }
    }
};


// @decomp va=0x14046d400 symbol=CopyBits_14046D400 status=cleaned name=sub_14046d400 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CopyBits_14046D400(Writer* writer, MessageReader* reader, s64 bits)
{
    while (bits > 32)
    {
        WriteUnsigned(writer, reader->Read(32), 32);
        bits -= 32;
    }
    WriteCheckedBits_1401F9620(writer, reader->Read(int(bits)), int(bits));
    return !writer->overflow && !reader->overflow;
}
} // namespace src_m7
