// @decomp-flags /fp:precise
// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"
#include <cstring>
#include <cstddef>

// --- Merged from zqec_packet22.cpp ---
namespace src_m0 {
// Engine networking: validates and processes an incoming network packet against timing thresholds.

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

    FORCEINLINE s64 Position() const
    {
        if (!start) return 0;
        s64 bits = 8 * ((byteCount & 3) + (next - start) * 4 - 4) + (32 - available);
        return bits < bitCount ? bits : bitCount;
    }

};
struct Address
{
    int type;
    byte ip[16];
    u16 port;
    byte flags, channel;
};
struct Packet
{
    Address source;
    byte pad[24];
    MessageReader reader;
    int size, wireSize;
};
struct Handler
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void PacketStart(int, int) = 0;
    virtual void PacketEnd() = 0;
};
struct Channel
{
    byte pad0[8];
    int sequence, acknowledged;
    byte pad1[0xc8];
    double last;
    byte pad2[8];
    int rate;
    byte pad3[0x84];
    Handler* handler;
    byte pad4[0x1938];
    Address remote;
};
struct Variable
{
    byte pad[104];
    float value;
};
extern "C" byte g_ZeroIP_14D40E728[16];
extern "C" double g_NetTime_14B37C838;
extern "C" Variable* g_Threshold_14173DF38;
extern "C" unsigned g_Slot_1666ED2D8;
extern "C" double g_Times_1666ECED0[10];
extern "C" bool Seek_140479E60(MessageReader*, s64);
extern "C" void UpdateStats_140260320(Channel*, int, int);
extern "C" int ProcessHeader_140262540(Channel*, Packet*);
extern "C" bool ProcessReliable_140261090(Channel*, MessageReader*);
extern "C" bool ProcessMessages_1402623A0(Channel*, MessageReader*);

static FORCEINLINE bool IsSet(const Address& addr)
{
    const u64* empty = reinterpret_cast<const u64*>(g_ZeroIP_14D40E728);
    const u64* ip = reinterpret_cast<const u64*>(addr.ip);
    u64 diff = empty[0] - ip[0];
    if (!diff)
        diff = empty[1] - ip[1];
    return _mm_cvtsi128_si64(_mm_cvtsi64_si128(diff)) != 0;
}

// @decomp va=0x1402630c0 symbol=ProcessPacket_1402630C0 status=cleaned name=ProcessPacket subsys=engine_core
extern "C" void ProcessPacket_1402630C0(Channel* channel, Packet* packet)
{
    MessageReader& reader = packet->reader;
    Seek_140479E60(&reader, 0);
    Address& remote = channel->remote;
    Address& source = packet->source;
    if (remote.port && remote.type && IsSet(remote))
    {
        if (remote.type != source.type || source.channel != remote.channel)
            return;
        if (source.type != 1 && (source.type != 2 || source.port != remote.port || memcmp(source.ip, remote.ip, 16)))
            return;
    }
    UpdateStats_140260320(channel, 1, packet->wireSize + 28);
    int flags = ProcessHeader_140262540(channel, packet);
    if (flags == -1)
        return;
    double now = g_NetTime_14B37C838;
    if (channel->last != 0.0 && now - float(packet->wireSize) / channel->rate - channel->last > g_Threshold_14173DF38->value)
    {
        g_Times_1666ECED0[g_Slot_1666ED2D8] = now;
        g_Slot_1666ED2D8 = (g_Slot_1666ED2D8 + 1) % 10;
    }
    channel->last = now;
    channel->handler->PacketStart(channel->sequence, channel->acknowledged);
    if ((flags & 1) && !ProcessReliable_140261090(channel, &reader))
        return;
    if (reader.bitCount - reader.Position() > 0 && !ProcessMessages_1402623A0(channel, &reader))
        return;
    channel->handler->PacketEnd();
}
} // namespace src_m0

// --- Merged from zqec_ping34.cpp ---
namespace src_m1 {
// Sends round-robin datacenter pings from a random start index and updates selection status.

namespace
{
struct Center
{
    byte reserved[168];
    int attempts;
    int samples;
    float last;
};
struct Directory
{
    int count;
    Center entries[128];
};
struct Setting
{
    struct Methods
    {
        void* slots[15];
        void (*SetFloat)(Setting*, float);
    }* methods;
    byte pad[96];
    float number;
    int value;
};
struct RandomStream;
extern "C" Directory g_Directory_16068CCC0;
extern "C" byte g_Lock_160692708[];
extern "C" bool g_PingPending_160692738;
extern "C" bool g_Ready_160692744;
extern "C" RandomStream g_Random_141731308;
extern "C" Setting* g_Attempts_14173AE98;
extern "C" Setting* g_Interval_141734298;
extern "C" Setting* g_BestLoss_141735CA8;
extern "C" double Plat_FloatTime();
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" int RandomInt_1405A0140(RandomStream*, int, int);
extern "C" float PacketLoss_1402461E0(int);
extern "C" void SendPing_140246590(int);
extern "C" void UpdateSelection_1402464A0(int);
extern "C" void Report_140234980(const char*);
extern "C" void Finish_140247520();
}

// @decomp va=0x140246eb0 symbol=PingCenters_140246EB0 status=cleaned name=Datacenter_PingCenters subsys=engine_core
extern "C" void PingCenters_140246EB0()
{
    Directory& dir = g_Directory_16068CCC0;
    if (!dir.count)
        return;
    float now = float(Plat_FloatTime());
    EnterCriticalSection(g_Lock_160692708);
    int sent = 0;
    float latest = 0;
    int start = RandomInt_1405A0140(&g_Random_141731308, 0, 0x7fffffff);
    start %= dir.count;
    for (int i = 0; i < dir.count; ++i)
    {
        int index = (i + start) % dir.count;
        Center& entry = dir.entries[index];
        if (entry.attempts >= g_Attempts_14173AE98->value)
            continue;
        float last = _mm_cvtss_f32(_mm_load_ss(&entry.last));
        if (!(latest > last))
            latest = _mm_cvtss_f32(_mm_load_ss(&entry.last));
        float elapsed = now - last;
        if (g_Interval_141734298->number > elapsed)
            continue;
        ++entry.attempts;
        entry.last = now;
        latest = now;
        SendPing_140246590(index);
        ++sent;
    }
    if (!sent && now > latest + 0.5f)
    {
        g_PingPending_160692738 = false;
        for (int i = 0; i < dir.count; ++i)
            UpdateSelection_1402464A0(i);
        for (int i = 0; i < dir.count; ++i)
        {
            if (dir.entries[i].samples >= 0)
            {
                g_Ready_160692744 = true;
                goto finish;
            }
        }
        Report_140234980("noValidDatacenters:1|c\n");
        Finish_140247520();
    finish:
        float best = 100;
        for (int i = 0; i < dir.count; ++i)
        {
            if (dir.entries[i].samples)
            {
                float loss = float(_mm_cvtss_si32(_mm_set_ss(PacketLoss_1402461E0(i) * 100.0f)));
                best = loss < best ? loss : best;
            }
        }
        g_BestLoss_141735CA8->methods->SetFloat(g_BestLoss_141735CA8, best);
    }
    LeaveCriticalSection(g_Lock_160692708);
}
} // namespace src_m1

// --- Merged from zqsl_maplist.cpp ---
namespace src_m2 {
namespace
{
static FORCEINLINE const unsigned char* Cursor(const unsigned char* p)
{
    return reinterpret_cast<const unsigned char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)p)));
}

struct Buffer
{
    ~Buffer();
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

FORCEINLINE Buffer::~Buffer()
{
    if (grow >= 0 && data)
        Memory()->Free(data);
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

static FORCEINLINE bool CheckLine(Buffer* b, ptrdiff_t size)
{
    if (b->error & 2)
        return false;
    ptrdiff_t pos = b->get;
    u64 end;
    _addcarry_u64(0, size, pos, &end);
    if (b->maxPut < (s64)end)
    {
        b->error |= 2;
        return false;
    }
    u64 offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(pos - b->offset)) + size;
    if (pos < b->offset || b->capacity < (s64)offset)
    {
        if (!b->getOverflow(b, size))
        {
            b->error |= 2;
            return false;
        }
    }
    return true;
}

static FORCEINLINE void Skip(Buffer* b, ptrdiff_t n, ptrdiff_t capacity)
{
    u64 base;
    _subborrow_u64(0, b->get, capacity, &base);
    b->get = base + n - 1;
    ptrdiff_t pos = b->get;
    if (pos > b->maxPut)
    {
        b->error |= 2;
        return;
    }
    b->error &= ~2;
    if (pos < b->offset || pos + 1 > b->offset + b->capacity)
        b->getOverflow(b, -1);
}

extern "C" ptrdiff_t PeekLineLength_14047E0E0(Buffer*);

static FORCEINLINE void ReadLineBytes(Buffer* b, void* output, ptrdiff_t size)
{
    if (size > 0 && CheckLine(b, size))
    {
        memcpy(output, Cursor(b->data - b->offset) + b->get, size);
        b->get += size;
    }
}

static FORCEINLINE void GetLine(Buffer* b, char* output, ptrdiff_t capacity)
{
    if (b->error)
    {
        *output = 0;
        return;
    }
    ptrdiff_t n = PeekLineLength_14047E0E0(b);
    if (!n)
    {
        *output = 0;
        b->error |= 2;
    }
    else if (n <= capacity)
    {
        ReadLineBytes(b, output, n - 1);
        output[n - 1] = 0;
    }
    else
    {
        ReadLineBytes(b, output, capacity - 1);
        output[capacity - 1] = 0;
        Skip(b, n, capacity);
    }
}

struct String
{
    char* data;
    ptrdiff_t capacity, grow, length;
};

struct StringList
{
    String* data;
    ptrdiff_t capacity, grow;
    int count;
};

extern "C" FileSystem* g_FS_14D40B390;
extern "C" void Error_140464C60(const char*, ...);
extern "C" void Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" void Assign_14047FA30(String*, const char*, size_t);
extern "C" void Grow_1401E2C00(StringList*);
}

// @decomp va=0x14044e750 symbol=ReadMapList_14044E750 status=cleaned name=ReadMapList subsys=engine_core
extern "C" DECOMP_NOINLINE void ReadMapList_14044E750(void*, const char* directory, StringList* list, const char* file)
{
    char filename[512];
    Format_14047CBE0(filename, sizeof(filename), "%s/%s", directory, file);
    alignas(16) Buffer buffer;
    buffer.grow = 0;
    buffer.data = nullptr;
    buffer.capacity = 0;
    buffer.flags = 1;
    buffer.get = 0;
    buffer.put = 0;
    buffer.error = 0;
    buffer.tabs = 0;
    buffer.offset = 0;
    buffer.maxPut = 0;
    buffer.getOverflow = GetOverflow_1401F9930;
    buffer.putOverflow = PutOverflow_14047F000;
    buffer.swap = buffer.bigEndian = 0;

    FileSystem* fs = g_FS_14D40B390 + 1;
    auto* methods = fs->table;
    char line[260];
    if (methods->Read(fs, filename, "GAME", &buffer, 0, 0, nullptr))
    {
        for (;;)
        {
            GetLine(&buffer, line, sizeof(line));
            if (!line[0])
                break;
            size_t len = strlen(line);
            for (;;)
            {
                char* last = (char*)Cursor(Cursor((byte*)line) - 1 + len);
                // The original length guard applies only to the LF test.
                if (!(len >= 1 && *last == '\n'))
                {
                    _ReadBarrier();
                    if (*last != '\r')
                        break;
                }
                *last = 0;
                len = strlen(line);
            }

            String name;
            name.data = nullptr;
            name.capacity = 0;
            name.grow = 0;
            name.length = 0;
            Assign_14047FA30(&name, line, strlen(line) + 1);
            int index = list->count;
            Grow_1401E2C00(list);
            String* slot = list->data + index;
            char* data = name.data;
            slot->data = nullptr;
            slot->capacity = 0;
            slot->grow = 0;
            slot->length = 0;
            const char* str;
            if (!name.length)
            {
                _ReadBarrier();
                str = "";
            }
            else
                str = data;
            Assign_14047FA30(slot, str, str ? strlen(str) + 1 : 0);
            if (name.grow >= 0 && data)
                Memory()->Free(data);
        }
    }
    else
    {
        Error_140464C60("Unable to maplist file %s\n", filename);
    }
}
} // namespace src_m2

// --- Merged from zqsl_screen.cpp ---
namespace src_m3 {
namespace
{
struct Vector
{
    float x, y, z;
    Vector(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct View
{
    float basis[3][4];
    Vector angles, origin;
    float width, height;
    float projection[4][4];
    byte reserved[0x70];
};
struct Context
{
    struct Methods
    {
        void* unused;
        void (*Release)(Context*);
        void* pad[133];
        void (*GetSize)(Context*, int*, int*);
    }* methods;
};
struct Materials
{
    struct Methods
    {
        void* pad[126];
        Context* (*Acquire)(Materials*);
    }* methods;
};
struct Viewport
{
    View* view;
    byte pad[0x14];
    float scale, width, height, invWidth, invHeight;
    u64 offset;
    byte reserved[16];
    int mode;
    byte unused[12];
};
extern "C" {
extern int g_Pending_16705BA70;
extern Viewport g_Viewport_16705BA68;
extern __m128 g_Basis_16705BAC0[3];
extern __m128i g_Previous_16705BAF0[3];
extern View g_DefaultView_14C05F400;
extern Materials* g_Materials_14D40B378;
extern View* (*g_Allocate_14C1DF350)(int, byte);
extern const __m128 g_AxisX_141312B00, g_AxisY_141312B10, g_AxisZ_141312B20;
extern const __m128 g_UnitW_1415BD720;
void ReleasePending_14045BF20(int, int, s64);
}

static FORCEINLINE void Clear(Vector& v)
{
    v = Vector(0, 0, 0);
}

static FORCEINLINE void Project(View* v, float width, float height)
{
    v->width = width;
    v->height = height;
    float x = 1.0f / (0.0f - width);
    auto& p = v->projection;
    p[0][0] = -2.0f*x; p[0][1] = 0; p[0][2] = 0; p[0][3] = (width+0.0f)*x;
    float y = 1.0f / (height - 0.0f);
    p[1][0] = 0; p[1][1] = -2.0f*y; p[1][2] = 0; p[1][3] = (height+0.0f)*y;
    p[2][0] = 0; p[2][1] = 0; p[2][2] = 0.5f; p[2][3] = 0.5f;
    p[3][0] = 0; p[3][1] = 0; p[3][2] = 0; p[3][3] = 1;
}
}

// @decomp va=0x14027ac00 symbol=InitScreenView_14027AC00 status=cleaned name=InitScreenView subsys=engine_core
extern "C" DECOMP_NOINLINE void InitScreenView_14027AC00()
{
    ReleasePending_14045BF20(g_Pending_16705BA70, 0, -1);
    View* view = g_Allocate_14C1DF350(256, 0x82);
    *view = g_DefaultView_14C05F400;
    Materials* materials = g_Materials_14D40B378;
    Clear(view->angles);
    Clear(view->origin);
    *reinterpret_cast<__m128 __unaligned*>(view->basis[0]) = g_AxisX_141312B00;
    *reinterpret_cast<__m128 __unaligned*>(view->basis[1]) = g_AxisY_141312B10;
    *reinterpret_cast<__m128 __unaligned*>(view->basis[2]) = g_AxisZ_141312B20;
    Context* context = (Context*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)materials->methods->Acquire(materials)));
    int w, h;
    context->methods->GetSize(context, &w, &h);
    float width = float(w);
    float height = float(h);
    Project(view, width, height);
    Viewport& vp = g_Viewport_16705BA68;
    vp.view = view;
    vp.width = width;
    vp.height = height;
    vp.scale = 1.0f;
    vp.offset = 0;
    vp.mode = 0;
    vp.invWidth = 1.0f / width;
    vp.invHeight = 1.0f / height;
    g_Basis_16705BAC0[1] = _mm_set_ps(1, 0, 0, width);
    g_Basis_16705BAC0[2] = _mm_set_ps(1, 0, height, 0);
    g_Basis_16705BAC0[0] = g_UnitW_1415BD720;
    g_Previous_16705BAF0[1] = _mm_castps_si128(g_Basis_16705BAC0[1]);
    g_Previous_16705BAF0[0] = _mm_castps_si128(g_Basis_16705BAC0[0]);
    g_Previous_16705BAF0[2] = _mm_castps_si128(g_Basis_16705BAC0[2]);
    context->methods->Release(context);
}
} // namespace src_m3

// --- Merged from zqsl_trace.cpp ---
namespace src_m4 {
namespace
{
struct Vec3 { float x, y, z; };
struct Hit
{
    byte reserved;
    bool valid;
    byte pad[2];
    float distance;
    Vec3 normal;
    byte data[36];
};
struct Query
{
    byte pad[0x50];
    Vec3 direction;
    byte pad2[8];
    float distance;
    byte pad3[0x38];
    Hit enter, exit;
};
struct Trace
{
    byte pad[0x30];
    float fraction;
    int contents;
    bool allSolid, startSolid;
    byte reserved[6];
    u64 surface[2];
    float leftSolid;
    byte tail[0x12c];
};
struct Context
{
    byte pad[0x2d8];
    Query* cached;
};
struct Model
{
    struct Methods
    {
        void* slots[18];
        int (*Type)(Model*);
    }* methods;
};
struct Filter
{
    struct Methods
    {
        void* slots[3];
        bool (*Reject)(Filter*, Trace*);
    }* methods;
};

extern "C" const u64 g_surface_141300AA8[2];
extern "C" void TraceModel_140220070(Context*, Model*);
extern "C" void ModelBind_Refresh(Hit*);
extern "C" void PopulateTrace_1403180C0(Query*, Trace*);
}

// @decomp va=0x140220830 symbol=TraceModelHits_140220830 status=cleaned name=TraceModelHits subsys=engine_core
extern "C" DECOMP_NOINLINE void TraceModelHits_140220830(Context* ctx, Model* model, Query* result, Query* work, Filter* filter)
{
    if (ctx->cached != work)
    {
        *work = *result;
        ctx->cached = work;
    }
    work->exit.distance = work->distance;
    work->exit.valid = false;
    work->enter.valid = false;
    work->enter.distance = result->enter.distance;
    TraceModel_140220070(ctx, model);
    if (work->exit.valid)
    {
        if (model->methods->Type(model) != 1)
        {
            const Vec3& v = work->direction;
            const Vec3& n = work->exit.normal;
            const float dx = *reinterpret_cast<const float*>(reinterpret_cast<const byte*>(work) + offsetof(Query, direction));
            if (n.x * dx + v.y * n.y + v.z * n.z > 0.0f ||
                work->exit.distance > result->distance * 100.0f)
                work->enter.valid = false;
        }
    }
    else if (!work->enter.valid)
        return;

    if (filter)
    {
        Trace trace;
        memset(&trace, 0, sizeof(trace));
        trace.fraction = 1.0f;
        trace.leftSolid = 0.0f;
        memcpy(trace.surface, g_surface_141300AA8, sizeof(trace.surface));
        if (work->enter.valid)
            ModelBind_Refresh(&work->enter);
        if (work->exit.valid && work->exit.distance > result->exit.distance)
            ModelBind_Refresh(&work->exit);
        PopulateTrace_1403180C0(work, &trace);
        if (filter->methods->Reject(filter, &trace))
            return;
    }

    if (work->enter.valid)
    {
        result->enter = work->enter;
        ModelBind_Refresh(&result->enter);
    }
    if (work->exit.valid && work->exit.distance > result->exit.distance)
    {
        result->exit = work->exit;
        ModelBind_Refresh(&result->exit);
    }
}
} // namespace src_m4
