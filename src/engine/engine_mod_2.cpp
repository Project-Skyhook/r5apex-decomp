// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include <cstring>
#include <intrin.h>

// --- Merged from zqec_callbacks.cpp ---
namespace src_m0 {
// Engine core: queues studio render context callbacks onto the render command buffer.

struct CommandBuffer
{
    void *pad;
    byte *data;
    u32 writePosition;
};

extern "C" int (*IsQueued_14C1DF2F8)();
extern "C" CommandBuffer *(*BeginCommand_14C1DF318)(void (*)(CommandBuffer *), u32, u32);
extern "C" void (*EndCommand_14C1DF328)(u32);
extern "C" void ReadCommand_140223ED0(CommandBuffer *);
extern "C" void ReadCommand_1402A08E0(CommandBuffer *);
extern "C" void ReadCommand_14026AA90(CommandBuffer *);
extern "C" void ReadCommand_1402A0370(CommandBuffer *);
extern "C" void Execute_14022BEE0(int, int, int);
extern "C" void Execute_1401B3280(void *);
extern "C" byte g_Context_1641E4330[];
extern "C" void (*FinishCommand_14C1DF348)(u32);

// @decomp va=0x140457960 symbol=QueueStudioCommand_140457960 status=cleaned name=CStudioRenderContext::vfunc_8 subsys=engine_core
extern "C" NOINLINE void QueueStudioCommand_140457960(void *)
{
    if (IsQueued_14C1DF2F8())
    {
        struct Command
        {
            void (*execute)(void *);
            void *context;
        };
        CommandBuffer *buffer = BeginCommand_14C1DF318(ReadCommand_1402A0370, sizeof(Command), 7);
        Command *cmd = reinterpret_cast<Command *>(buffer->data + buffer->writePosition);
        cmd->execute = Execute_1401B3280;
        cmd->context = g_Context_1641E4330;
        EndCommand_14C1DF328(sizeof(Command));
    }
}

// @decomp va=0x14029a910 symbol=QueueCallback_14029A910 status=cleaned name=QueueCallback subsys=engine_core
extern "C" NOINLINE void QueueCallback_14029A910(void (*callback)(void *, int), void *data, int index)
{
    struct Command
    {
        void (*execute)(void *, int);
        void *data;
        int index;
    };
    CommandBuffer *buffer = BeginCommand_14C1DF318(ReadCommand_140223ED0, sizeof(Command), 7);
    Command *cmd = reinterpret_cast<Command *>(buffer->data + buffer->writePosition);
    memset(cmd, 0, sizeof(*cmd));
    cmd->execute = callback;
    cmd->data = data;
    cmd->index = index;
    EndCommand_14C1DF328(sizeof(Command));
}

// @decomp va=0x14029f170 symbol=QueueCallback_14029F170 status=cleaned name=QueueCallbackWithData subsys=engine_core
extern "C" NOINLINE void QueueCallback_14029F170(void (*callback)(int, void *, int), int index, void *data)
{
    struct Command
    {
        void (*execute)(int, void *, int);
        int index;
        void *data;
        int flags;
    };
    CommandBuffer *buffer = BeginCommand_14C1DF318(ReadCommand_1402A08E0, sizeof(Command), 7);
    Command *cmd = reinterpret_cast<Command *>(buffer->data + buffer->writePosition);
    memset(cmd, 0, sizeof(*cmd));
    cmd->execute = callback;
    cmd->index = index;
    cmd->data = data;
    cmd->flags = 0;
    FinishCommand_14C1DF348(sizeof(Command));
}

// @decomp va=0x140269b00 symbol=QueueTriple_140269B00 status=cleaned name=QueueTriple subsys=engine_core
extern "C" NOINLINE void QueueTriple_140269B00(void *, int a, int b, int c)
{
    struct Command
    {
        void (*execute)(int, int, int);
        int a, b, c;
    };
    CommandBuffer *buffer = BeginCommand_14C1DF318(ReadCommand_14026AA90, sizeof(Command), 7);
    Command *cmd = reinterpret_cast<Command *>(buffer->data + buffer->writePosition);
    memset(cmd, 0, sizeof(*cmd));
    cmd->execute = Execute_14022BEE0;
    cmd->a = a;
    cmd->b = b;
    cmd->c = c;
    EndCommand_14C1DF328(sizeof(Command));
}
} // namespace src_m0

// --- Merged from zqec_calloc.cpp ---
namespace src_m1 {
// Engine core: zero-initialized allocation wrapper over the global allocator.

namespace
{
struct Allocator
{
    struct Methods
    {
        void *pad;
        void *(*Alloc)(Allocator *, size_t);
    } *methods;
};
extern "C" Allocator *g_Allocator_14D40B538;
extern "C" Allocator *GetAllocator_140462930();
}

// @decomp va=0x1404613c0 symbol=AllocateZeroed_1404613C0 status=cleaned name=AllocateZeroed subsys=engine_core
extern "C" NOINLINE void *AllocateZeroed_1404613C0(size_t count, size_t size)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    count *= size;
    void *ptr = g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, count);
    memset(ptr, 0, count);
    return ptr;
}
} // namespace src_m1

// --- Merged from zqec_channel28.cpp ---
namespace src_m2 {
// Reuses or allocates and initializes a CNetChan under the channel critical section.

namespace
{
struct Channel;
struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static VectorAllocator* g_pMemAlloc_14D40B538;
extern "C" VectorAllocator* CreateGlobalMemAlloc();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_pMemAlloc_14D40B538;
}

template <size_t ElemSize>
struct TailStorage
{
    Channel** m_pMemory;           // +0x00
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
        s64 nAllocationRequested = m_nAllocationCount + num;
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
            m_pMemory = (Channel**)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (Channel**)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct TailVector
{
    TailStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                                      // +0x18

    FORCEINLINE void ReserveTail(s32 elem, s32 num)
    {
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity(_mm_cvtsi128_si64(_mm_cvtsi64_si128(need)));
    }

};

static TailVector<8> g_Channels_160697C40;
extern "C" void* g_Sockets_1666ED2E0[];
extern "C" byte g_ChannelLock_160697C60[];
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" Channel* Find_140264920(int, const void*);
extern "C" void Reset_14025EF70(Channel*, bool);
extern "C" Channel* Init_14025F350(void*);
extern "C" void RemoveSocket_1402647B0(void**);
extern "C" void Setup_14025F8B0(Channel*, int, const void*, const char*, void*);
}

// @decomp va=0x140264c90 symbol=CreateChannel_140264C90 status=cleaned name=NET_CreateNetChannel subsys=engine_core
extern "C" Channel* CreateChannel_140264C90(int socket, const void* addr, const char* name, void* handler, bool force)
{
    Channel* channel;
    if (!force && addr && (channel = Find_140264920(socket, addr)) != nullptr)
        Reset_14025EF70(channel, true);
    else
    {
        void* mem = VectorAllocatorInstance()->Alloc(0x1ac8);
        channel = mem ? Init_14025F350(mem) : nullptr;
        EnterCriticalSection(g_ChannelLock_160697C60);
        auto& list = g_Channels_160697C40;
        int index = list.m_Size;
        list.ReserveTail(index, 1);
        Channel** data = list.m_Memory.m_pMemory;
        ++list.m_Size;
        data[index] = channel;
        LeaveCriticalSection(g_ChannelLock_160697C60);
    }
    if (socket < 4 && g_Sockets_1666ED2E0[socket])
        RemoveSocket_1402647B0(&g_Sockets_1666ED2E0[socket]);
    Setup_14025F8B0(channel, socket, addr, name, handler);
    return channel;
}
} // namespace src_m2

// --- Merged from zqec_close27.cpp ---
namespace src_m3 {
// Removes a network channel from active and queued lists, unlinks it, and optionally destroys it.

struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_pMemAlloc_14D40B538;
}

struct Channel;
struct Packet
{
    Channel* owner;
    byte pad[8];
    void* data;
    s64 capacity, grow;
    byte rest[88];
    u16 prev, next;
    unsigned spare;
};
struct Queue
{
    Packet* packets;
    byte pad[16];
    u16 head, tail, free;
};
struct List
{
    Channel** items;
    s64 capacity, grow;
    int count;

    FORCEINLINE int Find(Channel* channel)
    {
        for (int i = 0; i < count; ++i)
            if (items[i] == channel)
                return i;
        return -1;
    }
    FORCEINLINE void Remove(Channel* channel)
    {
        int i = Find(channel);
        if (i != -1)
        {
            s64 remain = count - i - 1;
            if (remain > 0)
                memmove(items + i, items + (i + 1), remain * sizeof(Channel*));
            --count;
        }
    }
};
extern "C" List g_Channels_160697C40;
extern "C" Queue g_Queue_14173B538;
extern "C" byte g_ChannelLock_160697C60[];
extern "C" byte g_QueueLock_14173B568[];
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" void Unlink_14026C820(Queue*, u16);
extern "C" void Destroy_14025F5D0(Channel*);
extern "C" void Delete_14117FCF0(void*, size_t);

// @decomp va=0x140264ed0 symbol=Close_140264ED0 status=cleaned name=NET_CloseNetChannel subsys=engine_core
extern "C" void Close_140264ED0(Channel* channel, bool destroy)
{
    if (!channel)
        return;
    EnterCriticalSection(g_ChannelLock_160697C60);
    if (g_Channels_160697C40.Find(channel) != -1)
    {
        g_Channels_160697C40.Remove(reinterpret_cast<Channel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)channel))));
        EnterCriticalSection(g_QueueLock_14173B568);
        Queue& queue = g_Queue_14173B538;
        for (u16 i = queue.head; i != 0xffff; )
        {
            u16 next = queue.packets[i].next;
            if (queue.packets[i].owner == channel)
            {
                Unlink_14026C820(&queue, i);
                Packet& packet = queue.packets[i];
                if (packet.grow >= 0)
                {
                    if (packet.data)
                    {
                        GetMemAlloc()->Free(packet.data);
                        packet.data = nullptr;
                    }
                    packet.capacity = 0;
                }
                packet.next = queue.free;
                queue.free = i;
            }
            i = next;
        }
        LeaveCriticalSection(g_QueueLock_14173B568);
        if (destroy)
        {
            Destroy_14025F5D0(channel);
            Delete_14117FCF0(channel, 0x1ac8);
        }
    }
    LeaveCriticalSection(g_ChannelLock_160697C60);
}
} // namespace src_m3

// --- Merged from zqec_commands.cpp ---
namespace src_m4 {
// Engine core: queued render command buffer dispatchers.

namespace
{
struct CommandStream
{
    void *pad;
    byte *data;
    u32 writePosition, readPosition;
};

struct AlignedCommand
{
    void (*execute)(void *, const void *, const void *, void *, int);
    void *context;
    byte data[0x70], params[0x150];
    void *object;
    int flags;
};

struct DataCommand
{
    void (*execute)(void *, const void *, int, void *, int, int);
    void *context;
    byte data[0x150];
    int index;
    void *object;
    int first, count;
};

struct VectorCommand
{
    void (*execute)(void *, int, u16, void *, const float *, const float *, const float *, void *, float, int);
    void *context;
    int index;
    u16 handle;
    void *object;
    float a[3], b[3], c[3];
    void *user;
    float scale;
    int flags;
};

struct ObjectCommand
{
    void (*execute)(void *, int, void *, void *, void *, int, int);
    void *context;
    int index;
    void *a, *b, *c;
    int first, count;
};
}

// @decomp va=0x140458b70 symbol=ExecuteDataCommand_140458B70 status=cleaned name=ExecuteDataCommand subsys=engine_core
extern "C" NOINLINE void ExecuteDataCommand_140458B70(CommandStream *stream)
{
    DataCommand *cmd = reinterpret_cast<DataCommand *>(stream->data + stream->readPosition);
    cmd->execute(cmd->context, cmd->data, cmd->index, cmd->object, cmd->first, cmd->count);
    stream->readPosition += sizeof(*cmd);
}

// @decomp va=0x140458c00 symbol=ExecuteVectorCommand_140458C00 status=cleaned name=ExecuteVectorCommand subsys=engine_core
extern "C" NOINLINE void ExecuteVectorCommand_140458C00(CommandStream *stream)
{
    VectorCommand *cmd = reinterpret_cast<VectorCommand *>(stream->data + stream->readPosition);
    cmd->execute(cmd->context, cmd->index, cmd->handle, cmd->object, cmd->a, cmd->b, cmd->c,
                 cmd->user, cmd->scale, cmd->flags);
    stream->readPosition += sizeof(*cmd);
}

// @decomp va=0x140458c70 symbol=ExecuteObjectCommand_140458C70 status=cleaned name=ExecuteObjectCommand subsys=engine_core
extern "C" NOINLINE void ExecuteObjectCommand_140458C70(CommandStream *stream)
{
    ObjectCommand *cmd = reinterpret_cast<ObjectCommand *>(stream->data + stream->readPosition);
    cmd->execute(cmd->context, cmd->index, cmd->a, cmd->b, cmd->c, cmd->first, cmd->count);
    stream->readPosition += sizeof(*cmd);
}

// @decomp va=0x140458b10 symbol=ExecuteAlignedCommand_140458B10 status=cleaned name=ExecuteAlignedCommand subsys=engine_core
extern "C" NOINLINE void ExecuteAlignedCommand_140458B10(CommandStream *stream)
{
    byte *data = stream->data + stream->readPosition;
    size_t padding = -reinterpret_cast<uintp>(data) & 15;
    AlignedCommand *cmd = reinterpret_cast<AlignedCommand *>(data + padding);
    cmd->execute(cmd->context, cmd->data, cmd->params, cmd->object, cmd->flags);
    stream->readPosition += padding + sizeof(*cmd);
}
} // namespace src_m4

// --- Merged from zqec_complete30.cpp ---
namespace src_m5 {
// Collects ConVar names matching the command argument prefix for console autocomplete.

namespace
{
struct ConVar
{
    struct Methods
    {
        void* pad;
        bool (*isCommand)(ConVar*);
        bool (*hasFlag)(ConVar*, int);
        void* reserved[3];
        const char* (*name)(ConVar*);
    }* methods;
};
struct Iterator
{
    struct Methods
    {
        void (*first)(Iterator*);
        void (*next)(Iterator*);
        bool (*valid)(Iterator*);
        ConVar* (*get)(Iterator*);
        void (*destroy)(Iterator*, int);
    }* methods;
};
struct ScopedIterator
{
    Iterator* it;
    ScopedIterator(Iterator* p) : it(p) {}
    ~ScopedIterator() { it->methods->destroy(it, 1); }
    Iterator* operator->() const { return it; }
    operator Iterator*() const { return it; }
};
struct CvarSystem
{
    struct Methods
    {
        void* pad[41];
        Iterator* (*createIterator)(CvarSystem*);
    }* methods;
};
}

extern "C" CvarSystem* g_cvars_14D40B348;
extern "C" int CopyUTF8String_1401F9C10(char*, const char*, size_t);

static FORCEINLINE size_t MatchPrefix(const char* name, const char* prefix)
{
    size_t length = 0;
    while (prefix[length])
    {
        u8 a = name[length];
        u8 b = prefix[length];
        if (a != b && ((a ^ b) != 0x20 || (a | 0x20) > 'z'))
            return 0;
        ++length;
    }
    return length;
}

// @decomp va=0x140213e00 symbol=CompleteConVar_140213E00 status=cleaned name=Cmd_CompleteConVar subsys=engine_core
extern "C" int CompleteConVar_140213E00(const char* input, char out[128][128])
{
    const char* prefix = input;
    while (*prefix && *prefix != ' ')
        ++prefix;
    while (*prefix == ' ')
        ++prefix;
    if (!*prefix)
        return 0;
    size_t offset = prefix - input;
    ScopedIterator it(g_cvars_14D40B348->methods->createIterator(g_cvars_14D40B348));
    int count = 0;
    for (it->methods->first(it); it->methods->valid(it); it->methods->next(it))
    {
        ConVar* var = it->methods->get(it);
        if (var->methods->isCommand(var))
            continue;
        const char* name = var->methods->name(var);
        if (!MatchPrefix(name, prefix))
            continue;
        memcpy(out[count], input, offset);
        CopyUTF8String_1401F9C10(out[count] + offset, name, 128 - offset);
        if (++count == 128)
            break;
    }
    return count;
}
} // namespace src_m5
