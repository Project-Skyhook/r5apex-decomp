// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

// --- Merged from zqec_port60.cpp ---
namespace src_m0 {
namespace
{
struct Cmd
{
    struct Methods
    {
        void* pad[11];
        int (*Find)(Cmd*, const char*);
        const char* (*Get)(Cmd*, int);
    }* methods;
};
struct Address
{
    int type;
    byte ip[16];
    unsigned short port;
    byte extra, flags;
    FORCEINLINE void Clear()
    {
        memset(ip, 0, sizeof(ip));
        port = 0;
        flags = 0;
        type = 2;
    }
};
template<class T> struct Vector
{
    T* data;
    s64 capacity, grow;
    int count;
};
struct Parsed
{
    char* data;
    s64 capacity, grow, size;
    Vector<void> a,b;
    Vector<float> values;
    void* next;
    bool error;
};
struct Console
{
    void* vtable;
    Console* self;
    Vector<void> clients;
    s64 socket;
    Address local;
    char password[256];
    Address listen;
    bool enabled, secure;
};
extern "C"
{
extern Cmd g_Command_141F07600;
extern bool g_Ready_167208B0D;
extern byte g_Default_160676D78[];
extern void* g_Methods_14132C008[];
void Copy_1411BD6D0(char*, const char*, size_t);
void Set_14047FA30(Parsed*, const char*, size_t);
void Grow_1401C8320(Parsed*, s64);
bool Parse_140427510(Parsed*, char**);
void Free_1404298B0(Parsed*);
void Start_1402DA920(Console**, Address*);
}
static FORCEINLINE Cmd* Command()
{
    Cmd* cmd = &g_Command_141F07600;
    if (!g_Ready_167208B0D)
        cmd = nullptr;
    return cmd;
}
static FORCEINLINE int ReadPort(const char* value)
{
    alignas(16) Parsed p;
    p.data = nullptr;
    p.capacity = 0;
    p.grow = 0;
    p.size = 0;
    Set_14047FA30(&p, value, value ? strlen(value) + 1 : 0);
    p.a.data = nullptr;
    p.a.capacity = 0;
    p.a.grow = 0;
    p.a.count = 0;
    p.b.data = nullptr;
    p.b.capacity = 0;
    p.b.grow = 0;
    p.b.count = 0;
    p.values.data = nullptr;
    p.values.capacity = 0;
    p.values.grow = 0;
    p.next = nullptr;
    p.error = false;
    p.values.count = 0;
    if (!p.size)
    {
        p.size = 1;
        if (p.capacity < 1)
        {
            Grow_1401C8320(&p, 1 - p.capacity);
            p.size = p.capacity < 1 ? p.capacity : p.size;
        }
        *p.data = 0;
    }
    char* cursor = p.data;
    float result = cursor && Parse_140427510(&p, &cursor) && p.values.count == 1 ? *p.values.data : -1.0f;
    Free_1404298B0(&p);
    return int(result);
}
}

// @decomp va=0x14025a760 symbol=NetConsole_14025A760 status=cleaned name=sub_14025a760 subsys=engine_core
extern "C" DECOMP_NOINLINE Console* NetConsole_14025A760(Console* c)
{
    c->vtable = g_Methods_14132C008;
    Vector<void>* clients = &c->clients;
    clients->data = nullptr;
    clients->capacity = 0;
    clients->grow = 0;
    clients->count = 0;
    c->local.Clear();
    c->socket = -1;
    c->self = c;
    c->listen.Clear();
    c->enabled = c->secure = false;
    Cmd* cmd = Command();
    if (int i = cmd->methods->Find(cmd, "-netconpassword"))
    {
        char* password = c->password;
        cmd = Command();
        Copy_1411BD6D0(password, cmd->methods->Get(cmd, i+1), sizeof(c->password));
        password[255] = 0;
        c->secure = true;
    }
    cmd = Command();
    if (int i = cmd->methods->Find(cmd, "-netconport"))
    {
        cmd = Command();
        const char* value = cmd->methods->Get(cmd, i+1);
        memcpy(&c->listen, g_Default_160676D78, sizeof(Address));
        int port = ReadPort(value);
        if (port > 0)
        {
            c->listen.port = _rotl16(port, 8);
            c->enabled = true;
            Start_1402DA920(&c->self, &c->listen);
        }
    }
    return c;
}
} // namespace src_m0

// --- Merged from zqec_process32.cpp ---
namespace src_m1 {
// Reads and dispatches incoming bit-stream network messages until exhausted or overflowed.

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct BitReaderEC3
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
        if (!start)
            return 0;
        s64 bits = 8 * ((byteCount & 3) + (next - start) * 4 - 4) + (32 - available);
        return bits < bitCount ? bits : bitCount;
    }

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
                word >>= bits;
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

extern "C"
{
static DECOMP_NOINLINE bool BitRead_ReadString(BitReaderEC3* reader, char* output, int capacity, bool, int* length)
{
    bool truncated = false;
    int count = 0;
    while (char c = char(reader->Read(8)))
    {
        if (count < capacity - 1)
            output[count++] = c;
        else
            truncated = true;
    }
    output[count] = 0;
    if (length)
        *length = count;
    return !reader->overflow && !truncated;
}
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE bool ReadNetString(BitReaderEC3* reader, char* output, int capacity, int* length)
{
    return BitRead_ReadString(reader, output, capacity, false, length);
}

namespace
{
struct Handler
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Closing(const char*, bool) = 0;
    virtual void Crashed(const char*) = 0;
};
struct Channel
{
    bool processing, shouldDelete, stopped;
    byte pad[0x39];
    bool failed;
    byte reserved[0x133];
    Handler* handler;
};
struct Message
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual bool Process() = 0;
    virtual bool Read(BitReaderEC3*) = 0;
};
extern "C" bool ReadIndex_140350FB0_Read(int*, BitReaderEC3*);
extern "C" Message* IdLookup_FindById(Channel*, int);
extern "C" void CNetChan_Dtor(Channel*);
extern "C" void Delete_14117FCF0(void*, size_t);

static FORCEINLINE bool ProcessControl(Channel* self, int type, BitReaderEC3* reader)
{
    switch (type)
    {
    case 0:
        return true;
    case 1:
        char reason[1024];
        BitRead_ReadString(reader, reason, sizeof(reason), false, nullptr);
        self->handler->Closing(reason, true);
        return false;
    default:
        return false;
    }
}
}

// @decomp va=0x1402623a0 symbol=ProcessMessages_1402623A0 status=cleaned name=CNetChan::ProcessMessages subsys=engine_core
extern "C" bool ProcessMessages_1402623A0(Channel* self, BitReaderEC3* reader)
{
    self->stopped = false;
    while (reader->bitCount - reader->Position() >= 7)
    {
        int type = 0;
        if (!ReadIndex_140350FB0_Read(&type, reader) && reader->overflow)
        {
            self->handler->Crashed("Buffer overflow in net message");
            return false;
        }
        if (type <= 1)
        {
            self->processing = true;
            bool ok = ProcessControl(self, type, reader);
            self->processing = false;
            if (!ok)
            {
                if (self->shouldDelete)
                    goto destroy;
                return false;
            }
            continue;
        }
        Message* message = IdLookup_FindById(self, type);
        if (!message || !message->Read(reader))
            return false;
        self->processing = true;
        bool ok = message->Process();
        self->processing = false;
        if (self->shouldDelete)
            goto destroy;
        if (self->stopped || !ok || self->failed)
            return false;
    }
    return true;

destroy:
    CNetChan_Dtor(self);
    Delete_14117FCF0(self, 0x1ac8);
    return false;
}

// @decomp va=0x1405b9540 symbol=SkipByteAndReadString_1405B9540 status=cleaned name=SkipByteAndReadString subsys=physics
extern "C" DECOMP_NOINLINE void SkipByteAndReadString_1405B9540(BitReaderEC3* reader)
{
    char text[256];
    reader->Read(8);
    BitRead_ReadString(reader, text, sizeof(text), false, nullptr);
}
} // namespace src_m1

// --- Merged from zqec_profile55.cpp ---
namespace src_m2 {
namespace
{
struct Job { byte data[64]; };
struct Profile
{
    char path[264];
    struct Buffer
    {
        u64 values[5];
        byte error, flags;
        u32 length;
        void* data;
        void* extra;
        void (*get)();
        void (*put)();
        u32 state;
    } buffer;
};
struct FileSystem
{
    struct Methods
    {
        void* pad[22];
        void (*CreateDir)(FileSystem*, char*, void*);
    }* methods;
};
struct Files
{
    struct Methods
    {
        void* pad[10];
        bool (*Exists)(Files*, char*, void*);
        bool (*Writable)(Files*, char*, void*);
    }* methods;
};
struct Manager { void* pad; Files files; };
struct Memory
{
    struct Methods
    {
        void* pad;
        Profile* (*Alloc)(Memory*, size_t);
    }* methods;
};
struct Unused {};
extern "C"
{
extern Job g_Jobs_167EE3E00[];
extern byte g_Queue_14D40B3FE;
extern u32 g_Handle_141716E5C;
extern FileSystem* g_FS_14D40B390;
extern Manager* g_Manager_14171A598;
extern Memory* g_Memory_14D40B538;
Memory* Init_140462930();
bool Path_140C93ED0(char*, size_t, int);
bool ProfileDirectory(char*, int);
static DECOMP_NOINLINE bool Directory_140C93DD0(char* path, Unused, int mode)
{
    return ProfileDirectory(path, mode);
}
void Read_1401F9930();
void Write_14047F000();
void InitBuffer_140241030(Profile::Buffer*);
void FillProfile(Profile::Buffer*, int);
static DECOMP_NOINLINE void Fill_140212260(Unused, Profile::Buffer* buffer, int count)
{
    FillProfile(buffer, count);
}
void Free_14022FC30(Profile*);
void Save_14022FBF0();
u32 Allocate_14045CDF0();

u32 SubmitJob(byte, u32, void (*)(), Profile*, int, u32*, u32, Job*, bool);
static DECOMP_NOINLINE u32 Submit_14045AB90(byte queue, u32 parent, void (*data)(), Profile* done, Unused,
    int count, u32* handle, u32 index, Job* job, bool flag)
{
    return SubmitJob(queue, parent, data, done, count, handle, index, job, flag);
}
__declspec(dllexport) u32 Profile_SubmitJob(byte queue, u32 parent, void (*data)(), Profile* done,
    int count, u32* handle, u32 index, Job* job, bool flag)
{
    return Submit_14045AB90(queue, parent, data, done, {}, count, handle, index, job, flag);
}
}
}

// @decomp va=0x14022fcb0 symbol=SaveProfile_14022FCB0 status=cleaned name=sub_14022fcb0 subsys=engine_core
extern "C" DECOMP_NOINLINE void SaveProfile_14022FCB0(int mode)
{
    char path[1024], directory[512];
    if (!Path_140C93ED0(path, sizeof(path), mode))
        return;
    if (Directory_140C93DD0(directory, {}, mode))
        g_FS_14D40B390->methods->CreateDir(g_FS_14D40B390, directory, nullptr);
    if (g_Manager_14171A598->files.methods->Exists(&g_Manager_14171A598->files, path, nullptr)
        && !g_Manager_14171A598->files.methods->Writable(&g_Manager_14171A598->files, path, nullptr))
        return;
    if (!g_Memory_14D40B538)
        g_Memory_14D40B538 = Init_140462930();
    Profile* profile = g_Memory_14D40B538->methods->Alloc(g_Memory_14D40B538, sizeof(Profile));
    if (!profile)
        return;
    Profile::Buffer* buffer = &profile->buffer;
    buffer->values[0] = 0;
    buffer->values[1] = 0;
    buffer->values[2] = 0;
    _WriteBarrier();
    buffer->error = 0;
    buffer->flags = 1;
    _WriteBarrier();
    buffer->state &= ~3;
    buffer->values[3] = 0;
    buffer->values[4] = 0;
    buffer->length = 0;
    buffer->extra = nullptr;
    buffer->data = nullptr;
    buffer->get = Read_1401F9930;
    buffer->put = Write_14047F000;
    if (!mode)
    {
        InitBuffer_140241030(buffer);
        Fill_140212260({}, buffer, 128);
    }
    else if (mode == 1)
        Fill_140212260({}, buffer, 0x1000000);
    if (!profile->buffer.data)
    {
        Free_14022FC30(profile);
        return;
    }
    strcpy(profile->path, path);
    byte queue = g_Queue_14D40B3FE;
    u32 index = Allocate_14045CDF0();
    g_Handle_141716E5C = Submit_14045AB90(queue, 0, Save_14022FBF0, profile, {}, 1, &g_Handle_141716E5C, index, &g_Jobs_167EE3E00[index], false);
}
} // namespace src_m2

// --- Merged from zqec_query67.cpp ---
namespace src_m3 {
namespace
{
struct BitWriter
{
    unsigned* data;
    int bytes;
    int bits;
    int position;
    bool overflow, assertOverflow;
    const char* name;

    FORCEINLINE void WriteBit(bool bit)
    {
        if (position + 1 > bits)
        {
            overflow = true;
            return;
        }
        if (overflow)
            return;
        auto* target = reinterpret_cast<byte*>(data) + (position >> 3);
        unsigned short mask = 1u << (position & 7);
        unsigned old = *target;
        if (bit)
            old |= mask;
        else
            old &= ~mask;
        *target = byte(old);
        ++position;
    }
};

extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];
static FORCEINLINE void WriteUnsigned(BitWriter* writer, unsigned value, int bits, bool = true, const char* = nullptr)
{
    if (writer->position + bits > writer->bits)
    {
        writer->position = writer->bits;
        writer->overflow = true;
        return;
    }
    unsigned word = writer->position >> 5;
    unsigned offset = writer->position & 31;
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
    writer->position += bits;
}
static FORCEINLINE void WritePart(BitWriter* writer, unsigned value, int bits, bool = true, const char* = nullptr)
{
    if (writer->position + bits > writer->bits)
    {
        writer->position = writer->bits;
        writer->overflow = true;
        return;
    }
    unsigned word = writer->position >> 5;
    unsigned offset = writer->position & 31;
    writer->position += bits;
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
}
extern "C" __declspec(noalias) void WriteBits_14046D130(BitWriter*, const void*, s64);
extern "C" __declspec(noalias) double Plat_FloatTime_140466C00();
extern "C" int g_Challenge_160692748;
struct Server
{
    byte data[180];
};
extern "C" Server g_Servers_16068CD48[];

static FORCEINLINE void WriteSigned(BitWriter* writer, int value, int bits)
{
    if (value < 0)
    {
        WriteUnsigned(writer, value + (1u << (bits - 1)), bits - 1);
        writer->WriteBit(true);
    }
    else
    {
        writer->position = _mm_cvtsi128_si32(_mm_cvtsi32_si128(writer->position));
        WritePart(writer, value, bits - 1);
        writer->WriteBit(false);
    }
}

extern "C" int SendRaw(void*, int, Server*, void*, int, bool, bool);
static DECOMP_NOINLINE int SendPacket_140266CE0(void* channel, int socket, Server* server,
    void* data, int size, void*, bool compress, int, bool encrypt)
{
    return SendRaw(channel, socket, server, data, size, compress, encrypt);
}
}
__declspec(dllexport) int SendQueryPacket(void* channel, int socket, Server* server,
    void* data, int size, bool compress, bool encrypt)
{
    return SendPacket_140266CE0(channel, socket, server, data, size, nullptr, compress, 0, encrypt);
}

// @decomp va=0x140246590 symbol=QueryServer_140246590 status=cleaned name=sub_140246590 subsys=engine_core
extern "C" void QueryServer_140246590(int index)
{
    BitWriter writer;
    unsigned storage[128];
    writer.data = storage;
    writer.position = 0;
    writer.overflow = false;
    writer.assertOverflow = true;
    writer.name = nullptr;
    writer.bytes = sizeof(storage);
    writer.bits = sizeof(storage) * 8;
    float time = float(Plat_FloatTime_140466C00());
    WriteUnsigned(&writer, 0x7fffffff, 31);
    writer.WriteBit(true);
    WriteUnsigned(&writer, 0x4c, 8);
    WriteUnsigned(&writer, index, 8);
    WriteBits_14046D130(&writer, &time, 32);
    WriteSigned(&writer, g_Challenge_160692748, 32);
    SendPacket_140266CE0(nullptr, 3, &g_Servers_16068CD48[index], writer.data,
        (writer.position + 7) >> 3, nullptr, false, 0, false);
}
} // namespace src_m3
