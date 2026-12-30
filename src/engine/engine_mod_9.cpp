// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>
#include <stdlib.h>

// --- Merged from zqec_read.cpp ---
namespace src_m0 {
// Engine core: reads a table index entry.

struct IndexTable
{
    u16 *items;
    byte pad[0x78];
    volatile long state;
};

extern "C" void LockRead_1404631F0(volatile long *);

// @decomp va=0x1402b2de0 symbol=ReadTableIndex_1402B2DE0 status=cleaned name=ReadTableIndex subsys=engine_core
extern "C" NOINLINE u16 ReadTableIndex_1402B2DE0(IndexTable *table, u16 index)
{
    long current;
    if ((table->state & 0x10000) ||
        ((current = table->state & 0xffff), _InterlockedCompareExchange(&table->state, current + 1, current) != current))
        LockRead_1404631F0(&table->state);
    u16 result = table->items[index];
    _InterlockedDecrement(&table->state);
    return result;
}
} // namespace src_m0

// --- Merged from zqec_read18.cpp ---
namespace src_m1 {
// Engine networking: reads historical snapshot entries from a message reader.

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


extern "C" u64 ReadLong_14047A230(MessageReader*);
extern "C" byte g_MessageReaderTable_141332628[];
struct Entry
{
    u64 key;
    int tick;
};

struct History
{
    byte pad[28];
    int tick, baseTick, reserved, count;
    Entry* entries;
    int active;
    byte pad2[12];
    int* buckets;
    u64 first, last;
    unsigned mask;
};

// @decomp va=0x14025ba40 symbol=ReadHistory_14025BA40 status=cleaned name=ReadHistory subsys=engine_core
extern "C" bool ReadHistory_14025BA40(History* history, MessageReader* reader)
{
    history->count = 0;
    history->baseTick = history->tick;
    if (history->active)
    {
        history->active = 0;
        memset(history->buckets, -1, (history->mask + 1) * sizeof(int));
        history->first = 0;
        history->last = 0;
    }
    reader->vtable = g_MessageReaderTable_141332628;
    int count = reader->Read(16);
    for (int i = 0; i < count; ++i)
    {
        history->entries[i].key = ReadLong_14047A230(reader);
        history->entries[i].tick = history->tick;
    }
    return true;
}
} // namespace src_m1

// --- Merged from zqec_read18b.cpp ---
namespace src_m2 {
// Engine networking: updates historical snapshot entries from a message reader.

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

    FORCEINLINE u32 ReadBit()
    {
        u32 result = word & 1;
        if (--available == 0)
        {
            available = 32;
            Grab(false);
        }
        else
            word >>= 1;
        return result;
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


extern "C" u64 ReadLong_14047A230(MessageReader*);
extern "C" byte g_MessageReaderTable_141332668[];
struct Entry
{
    u64 key;
    int tick;
};

struct History
{
    byte pad[16];
    const char* name;
    int limit;
    int tick, baseTick, bits, count;
    Entry* entries;
    int active;
    byte pad2[12];
    int* buckets;
    u64 first, last;
    unsigned mask;
};

extern "C" void Host_Error_14022FAB0(const char* fmt, ...);

// @decomp va=0x14025b790 symbol=UpdateHistory_14025B790 status=cleaned name=UpdateHistory subsys=engine_core
extern "C" void UpdateHistory_14025B790(History* history, MessageReader* reader, int count)
{
    reader->vtable = g_MessageReaderTable_141332668;
    int index = -1;
    for (int i = 0; i < count; ++i)
    {
        ++index;
        if (!reader->ReadBit())
            index = reader->Read(history->bits);
        if (index < 0 || index >= history->limit)
            Host_Error_14022FAB0("Server sent bogus index %i for table %s\n", index, history->name);
        u64 key = ReadLong_14047A230(reader);
        history->entries[index].key = key;
        history->entries[index].tick = history->tick;
        history->count = history->count > index + 1 ? history->count : index + 1;
    }
}
} // namespace src_m2

// --- Merged from zqec_remove.cpp ---
namespace src_m3 {
// Engine core: removes an element from an integer CUtlVector.

namespace
{
struct IntVector
{
    int* items;
    size_t capacity;
    ptrdiff_t growth;
    int count;
};

extern "C" void MoveMemory_14119E100(void*, const void*, size_t);
}

// @decomp va=0x140222970 symbol=IntVector_Remove_140222970 status=cleaned name=IntVector_Remove subsys=engine_core
extern "C" DECOMP_NOINLINE void IntVector_Remove_140222970(IntVector* vector, int index)
{
    const ptrdiff_t item = index;
    const int count = vector->count;
    const ptrdiff_t remaining = count - index - 1;
    if (remaining > 0)
    {
        int* items = vector->items;
        MoveMemory_14119E100(items + item, items + (index + 1), remaining * sizeof(*items));
        --vector->count;
    }
    else
        vector->count = count - 1;
}
} // namespace src_m3

// --- Merged from zqec_resize.cpp ---
namespace src_m4 {
// Engine viewport: handles viewport resize updates across surface and materials.

struct ViewportContext
{
    struct VTable
    {
        void *pad;
        void (*Release)(ViewportContext *);
        void *pad2[60];
        void (*Viewport)(ViewportContext *, int, int, int, int);
    } *vt;
};

struct WindowConfig
{
    byte pad[20];
    byte flags;
};

struct ViewportMaterials
{
    struct VTable
    {
        void *pad[48];
        WindowConfig *(*GetConfig)(ViewportMaterials *);
        void *pad2[77];
        ViewportContext *(*GetRenderContext)(ViewportMaterials *);
    } *vt;
};

struct ViewportSurface
{
    struct VTable
    {
        void *pad[138];
        void (*OnScreenSizeChanged)(ViewportSurface *, int, int);
    } *vt;
};

struct ViewportClient
{
    struct VTable
    {
        void *pad[78];
        void (*OnScreenSizeChanged)(ViewportClient *, int, int);
    } *vt;
};

struct ViewportState
{
    byte pad[32];
    bool dirty;
};

extern "C" ViewportState *g_pViewportState_14B383388;
extern "C" ViewportMaterials *g_pViewportMaterials_14D40B378;
extern "C" ViewportSurface *g_pViewportSurface_14D40B3B0;
extern "C" ViewportClient *g_pViewportClient_14B37C3C0;
extern "C" void AdjustGameWindow_140299FB0(int, int, bool, bool);

// @decomp va=0x1402803a0 symbol=OnViewportSizeChanged_1402803A0 status=cleaned name=OnViewportSizeChanged subsys=engine_core
extern "C" DECOMP_NOINLINE void OnViewportSizeChanged_1402803A0(int oldWidth, int oldHeight, int width, int height, int windowWidth, int windowHeight)
{
    auto *state = g_pViewportState_14B383388;
    if (oldWidth == width && oldHeight == height)
        return;

    auto *context = reinterpret_cast<ViewportContext*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(g_pViewportMaterials_14D40B378->vt->GetRenderContext(g_pViewportMaterials_14D40B378)))));
    byte flags = g_pViewportMaterials_14D40B378->vt->GetConfig(g_pViewportMaterials_14D40B378)->flags;
    if (flags & 1)
        AdjustGameWindow_140299FB0(windowWidth, windowHeight, flags & 1, (flags & 2) != 0);
    state->dirty = true;
    context->vt->Viewport(context, 0, 0, width, height);
    g_pViewportSurface_14D40B3B0->vt->OnScreenSizeChanged(g_pViewportSurface_14D40B3B0, oldWidth, oldHeight);
    if (g_pViewportClient_14B37C3C0)
        g_pViewportClient_14B37C3C0->vt->OnScreenSizeChanged(g_pViewportClient_14B37C3C0, oldWidth, oldHeight);
    context->vt->Release(context);
}
} // namespace src_m4

// --- Merged from zqec_select14.cpp ---
namespace src_m5 {
// Engine core: selects the best datacenter index based on latency and selection state.

namespace
{
struct DataCenter
{
    char display[64], name[64];
    byte reserved[28];
    int minimum;
    int index;
    int average;
    byte tail[12];
};
static_assert(sizeof(DataCenter) == 180, "Datacenter stride");
struct Directory
{
    int count;
    DataCenter entries[128];
};
struct Setting
{
    byte pad[108];
    int value;
};
extern "C" Directory g_Directory_16068CCC0;
extern "C" byte g_Selection_160692739;
extern "C" Setting* g_PingStep_14173ADF8;
extern "C" Setting* g_UseLoss_14173F708;
extern "C" float PacketLoss_1402461E0(int);
extern "C" void Append_140269CF0(char*, size_t*, const char*, ...);
}

// @decomp va=0x140246260 symbol=SelectBestDatacenter_140246260 status=cleaned name=SelectBestDatacenter subsys=engine_core
extern "C" DECOMP_NOINLINE int SelectBestDatacenter_140246260(int first, int second, int)
{
    if (first == second)
        return first;
    if (second <= -1)
    {
        g_Selection_160692739 = 1;
        return first;
    }

    char message[1024];
    size_t position = 0;
    DataCenter& a = g_Directory_16068CCC0.entries[first];
    DataCenter& b = g_Directory_16068CCC0.entries[second];
    Append_140269CF0(message, &position, "%s [%d] '%s' vs [%d] '%s'", "SelectBestDatacenter", first, a.name, second, b.name);
    unsigned avgA = unsigned(a.average > -1 ? unsigned(a.average) : ~0u) / g_PingStep_14173ADF8->value;
    unsigned avgB = unsigned(b.average > -1 ? unsigned(b.average) : ~0u) / g_PingStep_14173ADF8->value;
    Append_140269CF0(message, &position, " avg: %d (%lu) > %d (%lu)", a.average, avgA, b.average, avgB);
    if (avgA > avgB)
    {
        g_Selection_160692739 = 2;
        return second;
    }
    float lossA = PacketLoss_1402461E0(first);
    float lossB = PacketLoss_1402461E0(second);
    Append_140269CF0(message, &position, " loss: %f < %f", lossA, lossB);
    if (g_UseLoss_14173F708->value && lossA > lossB)
    {
        g_Selection_160692739 = 4;
        return second;
    }
    Append_140269CF0(message, &position, " min: %d < %d", a.minimum, b.minimum);
    if (a.minimum > -1 && a.minimum < b.minimum)
    {
        g_Selection_160692739 = 3;
        return first;
    }
    return second;
}
} // namespace src_m5

// --- Merged from zqec_server.cpp ---
namespace src_m6 {
// Engine client: returns the active server name and address strings.

extern "C" bool g_Dedicated_162C61208;
extern "C" int g_SignonState_14180A128;
extern "C" char g_ServerName_14180A200[];
extern "C" char g_ServerAddress_14180A240[];

// @decomp va=0x1402046e0 symbol=EngineServerName_1402046E0 status=cleaned name=CEngineClient::GetServerName subsys=engine_core
extern "C" NOINLINE const char *EngineServerName_1402046E0(void *)
{
    if (g_Dedicated_162C61208)
        return "Dedicated Server";
    if (g_SignonState_14180A128 < 2)
        return "";
    return g_ServerName_14180A200;
}

// @decomp va=0x140204710 symbol=EngineServerAddress_140204710 status=cleaned name=CEngineClient::GetServerAddress subsys=engine_core
extern "C" NOINLINE const char *EngineServerAddress_140204710(void *)
{
    if (g_Dedicated_162C61208)
        return "dedicated";
    if (g_SignonState_14180A128 < 2)
        return "";
    return g_ServerAddress_14180A240;
}
} // namespace src_m6

// --- Merged from zqec_servers13.cpp ---
namespace src_m7 {
// Engine core: populates the server list from KeyValues configuration.

namespace
{
struct KeyValues
{
    byte header[40];
    byte type;
    byte reserved[7];
    KeyValues* next;
    KeyValues* first;
};

#pragma pack(push, 4)
struct Address
{
    int type;
    u64 data[2];
    u16 port;
};

#pragma pack(pop)
struct Server
{
    bool enabled;
    byte pad[3];
    Address address;
    int s2sPort;
    char key[45];
};
struct List
{
    bool active, busy;
    byte pad[10];
    bool pending;
    float start;
    byte reserved[4];
    bool ready;
    byte pad2[0xecb0 - 25];
    bool updating;
    int status;
    byte pad3[0xf514 - 0xecb8];
    Server servers[10];
    int count;
    bool connecting;
};
static_assert(sizeof(Server) == 80, "Server stride");
struct Setting
{
    byte pad[108];
    int value;
};
extern "C" Setting* g_Connect_141735178;
extern "C" u64 g_EmptyAddress_14D40E728[2];
extern "C" void Connect_1402476E0(List*);
extern "C" double Time_140466C00();
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" int GetInt_1404748F0(KeyValues*, const char*, int);
extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" bool ParseAddress_140479BF0(Address*, const char*, bool);

static FORCEINLINE KeyValues* Section(KeyValues* key)
{
    while (key && key->type)
        key = key->next;
    return key;
}

}

// @decomp va=0x140247ec0 symbol=ReadServerList_140247EC0 status=cleaned name=ReadServerList subsys=engine_core
extern "C" DECOMP_NOINLINE void ReadServerList_140247EC0(List* self, KeyValues* root)
{
    if (self->busy)
        return;
    int count = 0;
    KeyValues* key = Section(root ? root->first : nullptr);
    while (key)
    {
        auto* host = FindKey_1404744E0(key, "ip", false);
        auto* port = FindKey_1404744E0(key, "port", false);
        auto* s2s = FindKey_1404744E0(key, "s2sPort", false);
        auto* token = FindKey_1404744E0(key, "key", false);
        if (!host || !port || !s2s || !token)
        {
            key = Section(key ? key->next : nullptr);
            continue;
        }
        Server& server = self->servers[count];
        int number = GetInt_1404748F0(port, nullptr, 0);
        server.enabled = true;
        const char* text = GetString_140474AE0(token, nullptr, "");
        CopyText_1411BD6D0(server.key, text, 45);
        server.key[44] = 0;
        server.s2sPort = GetInt_1404748F0(s2s, nullptr, 0);
        Address& address = server.address;
        ParseAddress_140479BF0(&address, GetString_140474AE0(host, nullptr, ""), false);
        address.port = _rotl16(u16(number), 8);
        const u64* data = address.data;
        const u64* empty = g_EmptyAddress_14D40E728;
        bool valid;
        if (address.port && address.type)
        {
            u64 delta = empty[0] - data[0];
            if (!delta)
                delta = empty[1] - data[1];
            valid = delta != 0;
        }
        else
            valid = false;
        if (u16(number) ? valid : false)
        {
            if (++count >= 10)
                break;
        }
        key = Section(key ? key->next : nullptr);
    }
    self->count = count;
    if (count && g_Connect_141735178->value)
    {
        self->connecting = true;
        Connect_1402476E0(self);
    }
    else
    {
        self->status = 1;
        if (self->active)
        {
            self->busy = false;
            self->updating = false;
            self->ready = true;
            self->connecting = false;
            self->start = float(Time_140466C00());
            self->pending = false;
        }
    }
}
} // namespace src_m7

// --- Merged from zqec_skin84.cpp ---
namespace src_m8 {
namespace
{
struct Weights { unsigned v[4]; };
struct SkinnedVertex { Weights weights; unsigned position[3], normal; };

extern "C" const __m128 g_mask_1672151E0;
extern "C" const __m128i g_bias_16073ADB0;
extern "C" const __m128 g_hi_141312BB0;
extern "C" const __m128 g_lo_141312B40;
extern "C" const __m128 g_scale_1413009E0;

static FORCEINLINE unsigned DecodeNormal(unsigned packed)
{
    unsigned i = (packed >> 29) & 3;
    unsigned u = (packed >> 19) & 511;
    unsigned w = (packed >> 10) & 511;
    unsigned j = (0x124u >> (2 * i + 2)) & 3;
    unsigned k = (0x124u >> (2 * i + 4)) & 3;
    float a = packed & 0x10000000 ? -255.f : 255.f;
    float b = float(u) - 256.f;
    float c = float(w) - 256.f;
    float inv = _mm_cvtss_f32(_mm_rsqrt_ps(_mm_set1_ps(b * b + 65025.f + c * c)));
    // The fourth lane is discarded when packing the three normal components.
    float v[4];
    v[i] = inv * a;
    v[j] = inv * b;
    v[k] = inv * c;
    __m128 n = _mm_andnot_ps(g_mask_1672151E0, _mm_loadu_ps(v));
    __m128 hi = g_hi_141312BB0;
    __m128 lo = g_lo_141312B40;
    n = _mm_min_ps(_mm_max_ps(n, lo), hi);
    __m128i bias = g_bias_16073ADB0;
    n = _mm_mul_ps(n, g_scale_1413009E0);
    __m128i q = _mm_add_epi32(_mm_cvtps_epi32(n), bias);
    unsigned z = _mm_cvtsi128_si32(_mm_shuffle_epi32(q, 0xfa)) & 1023;
    unsigned y = _mm_cvtsi128_si32(_mm_shuffle_epi32(q, 0x55)) & 1023;
    unsigned x = _mm_cvtsi128_si32(q) & 1023;
    return (((z << 10) | y) << 10) | x;
}
}

// @decomp va=0x140456160 symbol=Unpack_140456160 status=cleaned name=Unpack_140456160 subsys=engine_core
extern "C" void Unpack_140456160(SkinnedVertex* __restrict dst, size_t count, size_t stride,
                                    const byte* positions, const Weights* weights, const byte* normals)
{
    for (size_t i = 0; i < count; ++i, ++dst, positions += stride, normals += stride)
    {
        unsigned* out = dst->position;
        const unsigned* p = reinterpret_cast<const unsigned*>(positions);
        out[0] = p[0];
        out[1] = p[1];
        out[2] = p[2];
        dst->normal = DecodeNormal(*reinterpret_cast<const unsigned*>(normals));
        dst->weights = *weights++;
    }
}
} // namespace src_m8

// --- Merged from zqec_skip18.cpp ---
namespace src_m9 {
// Engine networking: advances a message reader past an encoded float value.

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

    FORCEINLINE u32 ReadBit()
    {
        u32 result = word & 1;
        if (--available == 0)
        {
            available = 32;
            Grab(false);
        }
        else
            word >>= 1;
        return result;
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


extern "C" bool Seek_140479E60(MessageReader*, s64);
extern "C" float ReadCoordMP_14047AE60(MessageReader*);
extern "C" float ReadCellCoord_14047B0F0(MessageReader*, int, int);
static FORCEINLINE void Skip(MessageReader* reader, s64 bits)
{
    Seek_140479E60(reader, reader->Position() + bits);
}

struct Property
{
    int type;
    int bits;
    byte pad[80];
    unsigned flags;
};

// @decomp va=0x140218a40 symbol=SkipDeltaInt_140218A40 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void SkipDeltaInt_140218A40(const Property* property, MessageReader* reader)
{
    if (reader->ReadBit())
        Skip(reader, 3);
    else
        Skip(reader, property->bits);
}

// @decomp va=0x140216ca0 symbol=SkipFixedWidthProperty status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void SkipFixedWidthProperty(const Property* property, MessageReader* reader)
{
    Skip(reader, property->bits);
}

// @decomp va=0x140216d80 symbol=SkipFloat_140216D80 status=cleaned name=SkipFloat subsys=engine_core
extern "C" void SkipFloat_140216D80(Property* prop, MessageReader* reader)
{
    unsigned flags = prop->flags;
    if (flags & 512)
    {
        if (reader->ReadBit())
        {
            int bits = prop->bits / 4;
            s64 position = reader->Position();
            Seek_140479E60(reader, position + unsigned(bits + 1));
        }
        else
            Skip(reader, prop->bits);
    }
    else if (flags & 2)
    {
        int mode = reader->Read(2);
        if (mode)
        {
            int bits = 1;
            if (mode & 1) bits += 16;
            if (mode & 2) bits += 5;
            Skip(reader, bits);
        }
    }
    else if (flags & 4096)
        ReadCoordMP_14047AE60(reader);
    else if (flags & 4)
        Skip(reader, 32);
    else if (flags & 32)
        Skip(reader, 12);
    else if (flags & 8192)
        ReadCellCoord_14047B0F0(reader, prop->bits, 0);
    else if (flags & 16384)
        ReadCellCoord_14047B0F0(reader, prop->bits, 1);
    else if (flags & 32768)
        ReadCellCoord_14047B0F0(reader, prop->bits, 2);
    else
        Skip(reader, prop->bits);
}
} // namespace src_m9

// --- Merged from zqec_small72.cpp ---
namespace src_m10 {
struct Chunk
{
    size_t prevSize, head;
    Chunk *next, *prev, *child[2], *parent;
    unsigned index;
};

struct Heap
{
    unsigned smallMap, treeMap;
    size_t victimSize, topSize;
    void* least;
    Chunk* victim;
    char pad[0x48-40];
    Chunk* bins[66];
    Chunk* trees[32];
};
extern "C" const size_t g_Magic_167F4F510;
extern "C" __declspec(noreturn) void Fatal_1411BEAF0();
static FORCEINLINE Chunk* Offset(Chunk* p, size_t bytes)
{
    return reinterpret_cast<Chunk*>(reinterpret_cast<char*>(p) + bytes);
}

// @decomp va=0x14046afb0 symbol=TreeSmall_14046AFB0 status=cleaned name=sub_14046afb0 subsys=engine_core
extern "C" void* TreeSmall_14046AFB0(Heap* heap, size_t size)
{
    unsigned long index;
    _BitScanForward(&index, -heap->treeMap & heap->treeMap);
    Chunk* node = heap->trees[index];
    Chunk* best = node;
    size_t remainder = (node->head & ~size_t(7)) - size;
    while ((node = node->child[0] ? node->child[0] : node->child[1]))
    {
        size_t diff = (node->head & ~size_t(7)) - size;
        if (diff < remainder)
        {
            best = node;
            remainder = diff;
        }
    }

    Chunk* rest;
    if (best >= heap->least && best < (rest = Offset(best, size)))
    {
        // Unlink the best fit from its size class.
        Chunk* parent = best->parent;
        Chunk* replacement = best->prev;
        if (replacement != best)
        {
            Chunk* next = best->next;
            if (next < heap->least)
                Fatal_1411BEAF0();
            next->prev = replacement;
            replacement->next = next;
        }
        else
        {
            Chunk** link;
            if ((replacement = *(link = &best->child[1])) || (replacement = *(link = &best->child[0])))
            {
                Chunk** sub;
                Chunk* leaf;
                while ((leaf = *(sub = &replacement->child[1])) || (leaf = *(sub = &replacement->child[0])))
                {
                    link = sub;
                    replacement = leaf;
                }
                if (link >= heap->least)
                    *link = nullptr;
                else
                    Fatal_1411BEAF0();
            }
        }
        if (parent)
        {
            Chunk** root = &heap->trees[best->index];
            if (best == *root)
            {
                *root = replacement;
                if (!replacement)
                    heap->treeMap &= ~(1u << best->index);
            }
            else if (parent >= heap->least)
            {
                if (parent->child[0] == best)
                    parent->child[0] = replacement;
                else
                    parent->child[1] = replacement;
            }
            else
                Fatal_1411BEAF0();
            if (replacement)
            {
                if (replacement >= heap->least)
                {
                    replacement->parent = parent;
                    if (Chunk* left = best->child[0])
                    {
                        if (left < heap->least)
                            Fatal_1411BEAF0();
                        replacement->child[0] = left;
                        left->parent = replacement;
                    }
                    if (Chunk* right = best->child[1])
                    {
                        if (right < heap->least)
                            Fatal_1411BEAF0();
                        replacement->child[1] = right;
                        right->parent = replacement;
                    }
                }
                else
                    Fatal_1411BEAF0();
            }
        }

        // Keep the split remainder as the next allocation candidate.
        if (remainder < 32)
        {
            best->head = (size + remainder) | 3;
            Offset(best, size + remainder)->head |= 1;
            Offset(best, size + remainder)->prevSize = g_Magic_167F4F510 ^ size_t(heap);
        }
        else
        {
            size_t cookie = g_Magic_167F4F510 ^ size_t(heap);
            best->head = size | 3;
            rest->prevSize = cookie;
            rest->head = remainder | 1;
            Offset(rest, remainder)->prevSize = remainder;
            size_t oldSize = heap->victimSize;
            if (oldSize)
            {
                Chunk* victim = heap->victim;
                unsigned bin = unsigned(oldSize >> 3);
                Chunk* header = reinterpret_cast<Chunk*>(&heap->bins[bin << 1]);
                Chunk* first = header;
                if (!(heap->smallMap & (1u << bin)))
                    heap->smallMap |= 1u << bin;
                else
                {
                    first = header->next;
                    if (first >= heap->least)
                        goto insert;
                    Fatal_1411BEAF0();
                }
        insert:
                header->next = victim;
                first->prev = victim;
                victim->next = first;
                victim->prev = header;
            }
            heap->victimSize = remainder;
            heap->victim = rest;
        }
        return &best->next;
    }
    Fatal_1411BEAF0();
}
} // namespace src_m10

// --- Merged from zqec_state51.cpp ---
namespace src_m11 {
namespace
{
struct Search
{
    bool active, cancelled;
    float started, lastPing;
    bool ping;
    u64 token;
    bool retry;
    int attempts, type;
    byte pad[4];
    char name[32];
    byte pad2[24];
    int count;
    byte pad3[0xecb0 - 0x64];
    bool submit;
    int status;
    byte payload[0x58];
    u32 handle;
    byte pad4[0xf514 - 0xed14];
    byte buffer[0x320];
    int total;
    bool connecting;
};
static_assert(sizeof(Search) == 0xf840, "Search stride");
struct Slot { int id; u32 handle; byte pad[0x570]; };
struct Request { byte pad[0x494]; int count; };
struct Entry { Request* object; int* state; };
extern "C" Search g_Searches_162C612E8[130];
extern "C" Slot g_Slots_14C064490[];
extern "C" Entry g_Entries_14C113490[];
static FORCEINLINE Entry* Find(u32 handle)
{
    u32 index = handle & 0xffff;
    if (index <= 512 && g_Slots_14C064490[index].handle == handle)
        return &g_Entries_14C113490[index];
    return nullptr;
}
static FORCEINLINE int Status(u32 handle)
{
    Entry* entry = Find(handle);
    return entry ? entry->state[2] : -1;
}
}

// @decomp va=0x1402498f0 symbol=SearchState_1402498F0 status=cleaned name=sub_1402498f0 subsys=engine_core
extern "C" int SearchState_1402498F0(int* position, int* total, int* error)
{
    *position = 0;
    *total = 0;
    *error = 0;
    Search* current = nullptr;
    int* type = &g_Searches_162C612E8[0].type;
    for (unsigned i = 0; i < 130; ++i, type += sizeof(Search) / sizeof(*type))
    {
        Search& s = *(Search*)((byte*)type - offsetof(Search, type));
        if (!s.active)
            continue;
        switch (*type)
        {
        case 2:
        case 3:
            current = &g_Searches_162C612E8[i];
            goto found;
        default: continue;
        }
    }
found:
    if (!current)
        return 0;
    int status = current->status;
    if (!status && !current->connecting)
    {
        Entry* entry = Find(current->handle);
        if (entry && entry->object->count > 0 && Status(current->handle))
            status = 2;
    }
    switch (status)
    {
    case 0:
    {
        if (!current->connecting)
            return 4;
        *total = current->total;
        int index;
        for (int i = 0; i < current->total; ++i)
        {
            if (current->buffer[i*80])
            {
                index = i;
                goto done;
            }
        }
        index = -1;
    done:
        *position = index;
        return 5;
    }
    case 1: return 1;
    case 2:
    {
        Entry* slot = Find(current->handle);
        if (!slot)
            *error = -1;
        else
            *error = slot->state[2];
        if (*error < 0) return 3;
        return 2;
    }
    default:
        *error = current->status;
    }
    return 2;
}
} // namespace src_m11

// --- Merged from zqec_status.cpp ---
namespace src_m12 {
// Engine client: reports whether the Origin client interface is ready.

namespace
{
struct CommandLine
{
    struct Methods
    {
        void *pad[4];
        const char *(*ParmValue)(CommandLine *, const char *, const char *);
    } *methods;
};
extern "C" bool g_OriginInitDone_1696A9B98;
extern "C" bool g_OriginEnabled_1696A9BEB;
extern "C" bool g_CommandLineReady_167208B0D;
extern "C" CommandLine g_CommandLine_141F07600;
extern "C" int g_OriginDisabled_1634F16A8;
extern "C" bool g_OriginReady_1634F1690;
extern "C" void *g_OriginClient_1634F16B0;
extern "C" bool g_OriginOnline_1634F1695;
extern "C" int g_OriginMode_141809DDC;
extern "C" bool g_FriendReady_1634F30D8;
extern "C" bool g_OverlayReady_1634F31D8;
extern "C" int g_SignonState_14180A128;

static FORCEINLINE bool OriginEnabled()
{
    if (!g_OriginInitDone_1696A9B98)
    {
        g_OriginInitDone_1696A9B98 = true;
        CommandLine *line = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
        g_OriginEnabled_1696A9BEB = !line->methods->ParmValue(line, "-noorigin", nullptr);
    }
    return g_OriginEnabled_1696A9BEB;
}
}

// @decomp va=0x1401fedd0 symbol=OriginClientReady_1401FEDD0 status=cleaned name=CEngineClient::OriginClientReady subsys=engine_core
extern "C" NOINLINE bool OriginClientReady_1401FEDD0(void *)
{
    return OriginEnabled() && !g_OriginDisabled_1634F16A8 && g_OriginReady_1634F1690 &&
        g_OriginClient_1634F16B0 && g_OriginOnline_1634F1695 &&
        (g_OriginMode_141809DDC != 1 || (g_FriendReady_1634F30D8 && g_OverlayReady_1634F31D8)) &&
        g_SignonState_14180A128 == 8 && (g_OriginMode_141809DDC == 1 || g_OriginMode_141809DDC == 2);
}
} // namespace src_m12

// --- Merged from zqec_stop24.cpp ---
namespace src_m13 {
// Engine core: stops a worker thread and releases its associated resources.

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
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

struct CUtlMemoryRaw
{
    void* m_pMemory;          // +0x00
    s64   m_nAllocationCount; // +0x08
    s64   m_nGrowSize;        // +0x10

    FORCEINLINE void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                GetMemAlloc()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct CUtlVectorRaw
{
    CUtlMemoryRaw m_Memory; // +0x00
    s32           m_Size;   // +0x18
    u32           m_pad1C;  // +0x1C

    FORCEINLINE void ClearAndPurge()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }
};

struct Request
{
    byte pad[48];
    CUtlVectorRaw data;
};

struct Worker
{
    byte pad[0x48];
    void* thread;
    byte reserved[0x48];
    CUtlVectorRaw queue;
    byte other[0x38];
    void* wake;
    byte tail[8];
    bool stopping;
};

extern "C" __declspec(dllimport) int GetExitCodeThread(void*, unsigned*);
extern "C" __declspec(dllimport) int SetEvent(void*);
extern "C" __declspec(dllimport) unsigned WaitForSingleObject(void*, unsigned);
extern "C" __declspec(dllimport) unsigned GetLastError();
extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" void Pop_14026A220(CUtlVectorRaw*);

// @decomp va=0x140268650 symbol=StopWorker_140268650 status=cleaned name=StopWorker subsys=engine_core
extern "C" void StopWorker_140268650(Worker* worker)
{
    unsigned status;
    if (!worker->thread || !GetExitCodeThread(worker->thread, &status) || status != 259)
        return;
    worker->stopping = true;
    SetEvent(worker->wake);
    if (worker->thread)
    {
        unsigned result = WaitForSingleObject(worker->thread, ~0u);
        if (result != 258 && result != 0 && result != ~0u)
            GetLastError();
    }
    while (worker->queue.m_Size > 0)
    {
        Request* request = *static_cast<Request**>(worker->queue.m_Memory.m_pMemory);
        if (request)
        {
            request->data.ClearAndPurge();
            Delete_14117FCF0(request, sizeof(Request));
        }
        Pop_14026A220(&worker->queue);
    }
    worker->queue.m_Size = 0;
    worker->queue.m_Memory.Purge();
}
} // namespace src_m13

// --- Merged from zqec_storage.cpp ---
namespace src_m14 {
// Engine core: entry, owner, and table teardown helpers.

namespace EngineTreeStorage
{


struct Allocator
{
    void (**vtable)(Allocator*, void*);
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

struct Storage
{
    void* data;
    size_t capacity;
    s64 growSize;

    FORCEINLINE void Purge()
    {
        if (growSize < 0)
            return;
        if (data)
        {
            auto* allocator = g_Allocator_14D40B538;
            void* ptr = data;
            if (!allocator)
            {
                allocator = GetAllocator_140462930();
                ptr = data;
                g_Allocator_14D40B538 = allocator;
            }
            allocator->vtable[5](allocator, ptr);
            data = nullptr;
        }
        capacity = 0;
    }
};


struct Entry
{
    Storage storage;
    int count;
    int reserved;
    byte data[1];
};
struct Table
{
    void *pad;
    Storage storage;
    u64 count;
    void *reserved;
    void *extra;
};
struct Owner
{
    byte pad[0x108];
    Storage storage;
};
extern "C" void ReleaseData_1404800A0(void *);
extern "C" void OpDelete_14117FCF0(void *, size_t);
}
using namespace EngineTreeStorage;

// @decomp va=0x1402b00d0 symbol=DestroyEntry_1402B00D0 status=cleaned name=DestroyEntry subsys=engine_core
extern "C" NOINLINE void DestroyEntry_1402B00D0(Entry *entry)
{
    ReleaseData_1404800A0(entry->data);
    entry->count = 0;
    entry->storage.Purge();
    entry->storage.Purge();
}

// @decomp va=0x14022fc30 symbol=DeleteOwner_14022FC30 status=cleaned name=DeleteOwner subsys=engine_core
extern "C" NOINLINE Owner *DeleteOwner_14022FC30(Owner *owner)
{
    owner->storage.Purge();
    OpDelete_14117FCF0(owner, 0x160);
    return owner;
}

// @decomp va=0x140269150 symbol=DestroyTable_140269150 status=cleaned name=DestroyTable subsys=engine_core
extern "C" NOINLINE void DestroyTable_140269150(Table *table)
{
    if (void *extra = table->extra)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = GetAllocator_140462930();
        g_Allocator_14D40B538->vtable[5](g_Allocator_14D40B538, extra);
    }
    table->count = 0;
    table->storage.Purge();
}
} // namespace src_m14

// --- Merged from zqec_stream.cpp ---
namespace src_m15 {
// Engine movie playback: initializes stream metadata fields.

struct StreamInfo
{
    void *vtable;
    u64 values[4];
    byte flags, enabled;
    u64 data;
    int size, type;
    u64 reserved[3];
    int count;
};

// @decomp va=0x1402b34d0 symbol=InitStreamInfo_1402B34D0 status=cleaned name=InitStreamInfo subsys=engine_core
extern "C" NOINLINE StreamInfo *InitStreamInfo_1402B34D0(StreamInfo *info)
{
    info->reserved[0] = 0;
    info->reserved[1] = 0;
    info->reserved[2] = 0;
    info->count = 0;
    info->values[0] = 0;
    info->values[1] = 0;
    info->values[2] = 0;
    info->values[3] = 0;
    info->data = 0;
    info->size = 0;
    info->flags = 1;
    info->enabled = 0;
    info->type = 0x21;
    return info;
}
} // namespace src_m15

// --- Merged from zqec_streams62.cpp ---
namespace src_m16 {
namespace
{
struct Vertex
{
    byte data[24];
    void* handle;
    byte tail[16];
};
struct Index { byte data[8]; void* handle; };
struct Context
{
    struct Methods
    {
        void* pad;
        void (*Release)(Context*);
        void* pad2[75];
        bool (*Create)(Context*, int, int, int, u64, const void*, int, Vertex*);
        void* unused;
        bool (*CreateIndex)(Context*, int, const void*, int, Index*);
    }* methods;
};
struct Scope
{
    Context* ctx;
    Scope(Context* c) : ctx(c) {}
    ~Scope() { if (ctx) ctx->methods->Release(ctx); }
    Context* operator->() const { return ctx; }
    operator Context*() const { return ctx; }
};
struct Device
{
    struct Methods { void* pad[126]; Context* (*Get)(Device*); }* methods;
};
struct Mesh
{
    int counts[4];
    byte pad[0x48];
    const void* data[4];
    Vertex streams[4];
    unsigned flags;
};
struct World { byte pad[0x90]; Mesh* mesh; };
extern "C"
{
extern Device* g_Device_14D40B378;
extern World* g_World_141740D58;
extern int g_State_141717BBC;
extern Vertex g_Vertex_14B37BD28;
extern byte __ImageBase[];
extern Index g_Index_14B37BD60;
extern int g_VertexCount_14B37DA44, g_IndexCount_14B37DA48;
extern const void* g_Vertices_14B37D9D8;
extern const void* g_Indices_14B37D9E0;
extern const u64 g_Formats_1412FF440[4];
void Clear_14024B750();
void Error_140464C60(const char*, ...);
}
}

// @decomp va=0x14024b4b0 symbol=CreateStreams_14024B4B0 status=cleaned name=sub_14024b4b0 subsys=engine_core
extern "C" DECOMP_NOINLINE void CreateStreams_14024B4B0()
{
    g_State_141717BBC = 1;
    Clear_14024B750();
    Scope ctx = g_Device_14D40B378->methods->Get(g_Device_14D40B378);
    unsigned flags = g_World_141740D58->mesh->flags;
    bool cache = (flags & 1) != 0;
    bool cached = (flags & 2) != 0;
    auto* streams = reinterpret_cast<Vertex*>(__ImageBase + 0x0b37bd80);
    const auto* strides = reinterpret_cast<const int*>(__ImageBase + 0x12ff3d0);
    s64 remaining = 4;
    for (int i = 0; remaining; ++i, --remaining)
    {
        Mesh* mesh = g_World_141740D58->mesh;
        int count = mesh->counts[i];
        if (!count)
            continue;
        if (cached)
            streams[i] = mesh->streams[i];
        else
        {
            Vertex* stream = &streams[i];
            if (!ctx->methods->Create(ctx, 0, count, strides[i], g_Formats_1412FF440[i], mesh->data[i], 17, stream))
                Error_140464C60("Couldn't create a world static vertex buffer\n");
            if (cache)
                g_World_141740D58->mesh->streams[i] = *stream;
        }
    }
    if (cache)
        g_World_141740D58->mesh->flags |= 2;
    if (g_VertexCount_14B37DA44)
    {
        if (!ctx->methods->Create(ctx, 0, g_VertexCount_14B37DA44, 12, 1, g_Vertices_14B37D9D8, 17, &g_Vertex_14B37BD28))
            Error_140464C60("Couldn't create occluder vertex buffer\n");
        if (!ctx->methods->CreateIndex(ctx, g_IndexCount_14B37DA48, g_Indices_14B37D9E0, 17, &g_Index_14B37BD60))
            Error_140464C60("Couldn't create occluder index buffer\n");
    }
    else
    {
        g_Vertex_14B37BD28.handle = nullptr;
        g_Index_14B37BD60.handle = nullptr;
    }
}
} // namespace src_m16

// --- Merged from zqec_studio8.cpp ---
namespace src_m17 {
// Engine studio render context: queues commands onto the render command buffer.

struct CommandBuffer
{
    void *pad;
    byte *data;
    u32 writePosition;
};

extern "C" int (*IsQueued_14C1DF2F8)();
extern "C" CommandBuffer *(*BeginCommand_14C1DF318)(void (*)(CommandBuffer *), u32, u32);
extern "C" void (*EndCommand_14C1DF328)(u32);
extern "C" byte g_Context_1641E4330[];
extern "C" void ReadCommand_140458C00(CommandBuffer *);

struct StudioVector
{
    float x, y, z;

    FORCEINLINE void Set(const StudioVector& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};

extern "C" void Execute_1404505F0(void *, int, u16, void *, const StudioVector&, const StudioVector&, const StudioVector&, void *, float, int);

// @decomp va=0x140458590 symbol=QueueStudioCommand_140458590 status=cleaned name=CStudioRenderContext::vfunc_33 subsys=engine_core
extern "C" NOINLINE void QueueStudioCommand_140458590(void *, int index, u16 handle, void *object,
    const StudioVector& a, const StudioVector& b, const StudioVector& c, void *data, float scale, int flags)
{
    if (!IsQueued_14C1DF2F8())
    {
        Execute_1404505F0(g_Context_1641E4330, index, handle, object, a, b, c, data, scale, flags);
        return;
    }

    struct Command
    {
        decltype(&Execute_1404505F0) execute;
        void *context;
        int index;
        u16 handle;
        void *object;
        StudioVector a, b, c;
        void *data;
        float scale;
        int flags;
    };
    StudioVector vc = c;
    StudioVector vb = b;
    StudioVector va = a;
    CommandBuffer *buffer = BeginCommand_14C1DF318(ReadCommand_140458C00, sizeof(Command), 7);
    Command *cmd = reinterpret_cast<Command *>(buffer->data + buffer->writePosition);
    memset(cmd, 0, sizeof(*cmd));
    cmd->execute = Execute_1404505F0;
    cmd->context = g_Context_1641E4330;
    cmd->index = index;
    cmd->handle = handle;
    cmd->object = object;
    cmd->a.Set(va);
    cmd->b.Set(vb);
    cmd->c.Set(vc);
    cmd->data = data;
    cmd->scale = scale;
    cmd->flags = flags;
    EndCommand_14C1DF328(sizeof(Command));
}
} // namespace src_m17

// --- Merged from zqec_team12.cpp ---
namespace src_m18 {
// Engine core: computes the maximum allowed team size from playlist settings.

namespace { struct KeyValues; }
extern "C" bool g_FixedSize_14B37C52E;
extern "C" bool g_SingleTeam_14B37C844;
extern "C" KeyValues* g_current_16705B9F0;
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" KeyValues* g_currentMode_1666EDE98;
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);

static FORCEINLINE const char* FindVariable(KeyValues* playlist, KeyValues* mode, const char* name)
{
    KeyValues* vars = FindKey_1404744E0(playlist, "vars", false);
    KeyValues* value = vars;
    if (value)
        value = FindKey_1404744E0(value, name, false);
    if (!value)
    {
        if (mode)
        {
            vars = FindKey_1404744E0(mode, "vars", false);
            if (!vars)
                return nullptr;
            value = FindKey_1404744E0(vars, name, false);
        }
        if (!value)
            return nullptr;
    }
    return GetString_140474AE0(value, nullptr, "");
}

template<typename T>
static FORCEINLINE T PlaylistInt(const char* key, T fallback)
{
    if (!g_current_16705B9F0)
        return fallback;
    const char* value = FindVariable(g_current_16705B9F0, g_currentMode_1666EDE98, key);
    return value ? T(atoi(value)) : fallback;
}

// @decomp va=0x140249d40 symbol=MaxTeamSize_140249D40 status=cleaned name=MaxTeamSize subsys=engine_core
extern "C" DECOMP_NOINLINE s64 MaxTeamSize_140249D40()
{
    if (g_FixedSize_14B37C52E)
        return PlaylistInt<s64>("max_team_size", 3);
    int players;
    const char* text;
    if (g_current_16705B9F0 && (text = FindVariable(g_current_16705B9F0, g_currentMode_1666EDE98, "max_players")))
        players = u8(atoi(text));
    else
        players = 2;
    u8 teams = g_SingleTeam_14B37C844 ? 1 : PlaylistInt<int>("max_teams", 2);
    int count = unsigned(u8(players)) / teams;
    return count < 1 ? 1 : count;
}
} // namespace src_m18

// --- Merged from zqec_temp81.cpp ---
namespace src_m19 {
namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    } *methods;
};

template<class T>
struct Memory
{
    T* data;
    size_t capacity;
    s64 growth;
};
struct Entry : Memory<char>
{
    size_t length;
    int flags;
};
struct Results : Memory<Entry>
{
    int count;
};
struct Finder
{
    struct Methods
    {
        void* reserved[2];
        void (*Find)(Finder*, const char*, const char*, Results*);
    } *methods;
};
extern "C" {
extern Allocator* g_Allocator_14D40B538;
Allocator* Create_140462930();
const char* GetEnvironment_1411BB8F0(const char*);
void Error_140464C60(const char*, ...);
int Remove_1411BB190(const char*);
}
template<class T>
static FORCEINLINE void Purge(Memory<T>& memory)
{
    if (memory.growth >= 0)
    {
        if (memory.data)
        {
            Allocator* heap = g_Allocator_14D40B538;
            T* data = memory.data;
            if (!heap)
            {
                heap = Create_140462930();
                data = memory.data;
                g_Allocator_14D40B538 = heap;
            }
            heap->methods->Free(heap, data);
            memory.data = nullptr;
        }
        memory.capacity = 0;
    }
}
}

// @decomp va=0x1401e19d0 symbol=RemoveTempFiles_1401E19D0 status=cleaned name=RemoveTempFiles_1401E19D0 subsys=engine_core
extern "C" DECOMP_NOINLINE void RemoveTempFiles_1401E19D0(Finder* self, const char* pattern)
{
    const char* folder = GetEnvironment_1411BB8F0("temp");
    if (!folder)
    {
        folder = GetEnvironment_1411BB8F0("tmp");
        if (!folder) return;
    }
    char path[260];
    char* p = path;
    while ((*p++ = *folder++) != 0) {}
    s64 length = strlen(path);
    if (length > 0 && path[length - 1] != '\\' && path[length - 1] != '/')
    {
        if (length + 1 >= 260)
            Error_140464C60("V_AppendSlash: ran out of space on %s.", path);
        path[length] = '\\';
        path[length + 1] = 0;
    }
    strcat(path, pattern);
    Results results;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&results), _mm_setzero_si128());
    results.growth = 0;
    results.count = 0;
    self->methods->Find(self, path, nullptr, &results);
    for (int i = 0; i < results.count; ++i)
    {
        Entry& entry = results.data[i];
        const char* name = "";
        if (entry.length) name = entry.data;
        Remove_1411BB190(name);
    }
    for (int i = results.count - 1; i >= 0; --i)
    {
        Entry& entry = results.data[i];
        entry.length = 0;
        Purge(entry);
    }
    results.count = 0;
    Purge(results);
    Purge(results);
}
} // namespace src_m19

// --- Merged from zqec_time8.cpp ---
namespace src_m20 {
// Engine core: resets timed accumulator state fields to defaults.

namespace
{
#pragma pack(push, 4)
struct State
{
    byte reserved[16];
    int flags;
    float weights[24];
    int count;
    int pad;
    int mode;
    int pad2;
    int timestamp;
    int elapsed;
    s64 ticks;
};
#pragma pack(pop)

extern "C"
{
    __declspec(dllimport) int QueryPerformanceCounter(s64*);
    __declspec(dllimport) int QueryPerformanceFrequency(s64*);
    extern bool g_TimeReady_16721506D;
    extern s64 g_Frequency_167EDD938;
    extern s64 g_TicksPerMs_167EDD930;
    extern s64 g_BaseCounter_167F4F4C0;
    extern bool g_FixedStep_14D40BAD6;
    extern double g_Time_14D40BAE8;
}

FORCEINLINE s64 Milliseconds()
{
    if (!g_TimeReady_16721506D)
    {
        g_TimeReady_16721506D = true;
        QueryPerformanceFrequency(&g_Frequency_167EDD938);
        g_TicksPerMs_167EDD930 = g_Frequency_167EDD938 / 1000;
        QueryPerformanceCounter(&g_BaseCounter_167F4F4C0);
    }
    if (g_FixedStep_14D40BAD6)
    {
        g_Time_14D40BAE8 += 1.0 / 66.0;
        return s64(g_Time_14D40BAE8 * 1000.0);
    }
    s64 counter;
    QueryPerformanceCounter(&counter);
    return (counter - g_BaseCounter_167F4F4C0) / g_TicksPerMs_167EDD930;
}
}

// @decomp va=0x14020cea0 symbol=ResetTimedState_14020CEA0 status=cleaned name=ResetTimedState subsys=engine_core
extern "C" DECOMP_NOINLINE void ResetTimedState_14020CEA0(State* __restrict state)
{
    state->ticks = 0;
    state->flags = 0;
    memset(state->reserved, 0, sizeof(state->reserved));
    state->mode = 0;
    for (int i = 0; i < 24; ++i)
        state->weights[i] = 1.0f;
    state->count = 0;
    state->timestamp = int(Milliseconds());
    state->elapsed = 0;
}
} // namespace src_m20

// --- Merged from zqec_titles33.cpp ---
namespace src_m21 {
// Frees previous title data, reads scripts/titles.txt via the filesystem, and parses title entries.

extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE void CopyText(char* out, const char* text, ptrdiff_t size)
{
    CopyText_1411BD6D0(out, text, size);
    if (size > 0)
        out[size - 1] = 0;
}

static FORCEINLINE void FileBase(const char* path, char* out, ptrdiff_t capacity)
{
    if (*path)
    {
        ptrdiff_t length = strlen(path);
        ptrdiff_t last = length - 1;
        while (last && path[last] != '.' && (path[last] != '\\' && path[last] != '/'))
            --last;
        if (path[last] != '.')
            last = length - 1;
        else
            --last;

        ptrdiff_t first = length - 1;
        while (first >= 0 && (path[first] != '\\' && path[first] != '/'))
            --first;
        if (first < 0 || (path[first] != '\\' && path[first] != '/'))
            first = 0;
        else
            ++first;
        ptrdiff_t size = _mm_cvtsi128_si64(_mm_cvtsi64_si128(last - first)) + 2;

        CopyText(out, path + first, size < capacity ? size : capacity);
    }
    else
        *out = 0;
}

namespace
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

static VectorAllocator* g_pMemAlloc_14D40B538;
extern "C" VectorAllocator* CreateGlobalMemAlloc();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
    return g_pMemAlloc_14D40B538;
}

struct FileSystem
{
    struct Methods
    {
        void* slots[60];
        s64 (*ReadEx)(FileSystem*, void*, s64, s64, void*);
    }* methods;

    struct File
    {
        struct Methods
        {
            void* slots[2];
            void* (*Open)(File*, const char*, const char*, const char*, int);
            void (*Close)(File*, void*);
            void* reserved[3];
            s64 (*Size)(File*, void*);
        }* methods;
    } file;
};

struct Message
{
    char* text;
    byte reserved[80];
};
extern "C" FileSystem* g_FS_14171A598;
extern "C" void* g_Titles_14B383418;
extern "C" char g_Text_14B37DEB0[16][512];
extern "C" Message g_Messages_1417185B8[16];
extern "C" void ParseTitles_140280F30(char*, int);
extern "C" void Sys_Error(const char*, ...);
}

// @decomp va=0x140281490 symbol=LoadTitles_140281490 status=cleaned name=COM_LoadTitles subsys=engine_core
extern "C" void LoadTitles_140281490()
{
    if (g_Titles_14B383418)
    {
        VectorAllocatorInstance()->Free(g_Titles_14B383418);
        g_Titles_14B383418 = nullptr;
    }
    const char* path = "scripts/titles.txt";
    void* file = g_FS_14171A598->file.methods->Open(&g_FS_14171A598->file, path, "rb", nullptr, 0);
    if (file)
    {
        s64 size = g_FS_14171A598->file.methods->Size(&g_FS_14171A598->file, file);
        char base[128];
        FileBase(path, base, sizeof(base));
        char* data = static_cast<char*>(VectorAllocatorInstance()->Alloc(size + 1));
        if (!data)
        {
            Sys_Error("COM_LoadFile: not enough space for %s", path);
            g_FS_14171A598->file.methods->Close(&g_FS_14171A598->file, file);
        }
        else
        {
            s64 n = g_FS_14171A598->methods->ReadEx(g_FS_14171A598, data, size + 1, size, file);
            g_FS_14171A598->file.methods->Close(&g_FS_14171A598->file, file);
            data[n] = 0;
            ParseTitles_140280F30(data, int(n));
            VectorAllocatorInstance()->Free(data);
        }
    }
    for (int i = 0; i < 16; ++i)
        g_Messages_1417185B8[i].text = g_Text_14B37DEB0[i];
}
} // namespace src_m21

// --- Merged from zqec_token35.cpp ---
namespace src_m22 {
// KeyValues token reader.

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
};
}
static FORCEINLINE bool CheckGet(Buffer* b, ptrdiff_t size)
{
    if (b->error & 2)
        return false;
    if (b->maxPut < b->get + size)
    {
        b->error |= 2;
        return false;
    }
    if (b->get < b->offset || b->capacity < b->get - b->offset + size)
    {
        if (!b->getOverflow(b, size))
        {
            b->error |= 2;
            return false;
        }
    }
    return true;
}

extern "C" bool CheckGet_14047E850(Buffer*, ptrdiff_t);

extern "C" bool EatComment_14047DD40(Buffer*);
extern "C" void GetQuoted_14047E6C0(Buffer*, void*);
extern "C" void ReportError_140472C70(byte, const char*);
extern "C" byte g_Escapes_141F08020, g_Literal_141F09240;
extern "C" char g_Token_167F4F640[1024];

static FORCEINLINE const byte* Peek(Buffer* b)
{
    if (b->error & 2)
        return nullptr;
    bool valid = CheckGet_14047E850(b, 1);
    b->error &= ~2;
    if (!valid)
        return nullptr;
    return b->data + (b->get - b->offset);
}

static FORCEINLINE void Advance(Buffer* b)
{
    ++b->get;
    if (b->get > b->maxPut)
        b->error |= 2;
    else
    {
        b->error &= ~2;
        if (b->get < b->offset || b->get >= b->offset + b->capacity)
            b->getOverflow(b, -1);
    }
}

static FORCEINLINE bool IsSpace(byte c)
{
    return (c >= 9 && c <= 13) || c == 32;
}

// @decomp va=0x140473350 symbol=ReadToken_140473350 status=cleaned name=KeyValues_ReadToken subsys=engine_core
extern "C" const char* ReadToken_140473350(byte* kv, Buffer* b, bool* __restrict quoted, bool* __restrict conditional)
{
    *quoted = false;
    *conditional = false;
    if (b->error)
        return nullptr;
    do
    {
        if (b->flags & 1)
        {
            if (b->error)
                return nullptr;
            while (CheckGet(b, 1))
            {
                ptrdiff_t pos = b->get;
                u64 start;
                _subborrow_u64(0, reinterpret_cast<u64>(b->data), b->offset, &start);
                byte c = reinterpret_cast<byte*>(start)[pos];
                if (c < 9)
                    break;
                _WriteBarrier();
                if (c > 13 && c != 32)
                    break;
                b->get = pos + 1;
            }
        }
        if (b->error)
            return nullptr;
    } while (EatComment_14047DD40(b));

    const byte* current = Peek(b);
    if (!current)
        return nullptr;
    if (*current == '"')
    {
        *quoted = true;
        GetQuoted_14047E6C0(b, !kv[41] ? &g_Literal_141F09240 : &g_Escapes_141F08020);
        return g_Token_167F4F640;
    }
    if (*current == '{' || *current == '}')
    {
        g_Token_167F4F640[0] = *current;
        g_Token_167F4F640[1] = 0;
        Advance(b);
        return g_Token_167F4F640;
    }

    bool bracket = false;
    bool overflow = false;
    int count = 0;
    while ((current = Peek(b)) != nullptr)
    {
        byte c = *current;
        if (!c || c == '"' || c == '{' || c == '}')
            break;
        if (c == '[')
            bracket = true;
        else if (c == ']')
        {
            if (bracket)
            {
                bracket = false;
                *conditional = true;
            }
        }
        else if (IsSpace(c) && !bracket)
            break;
        if (count < 1023)
            g_Token_167F4F640[count++] = c;
        else if (!overflow)
        {
            overflow = true;
            ReportError_140472C70(c, " ReadToken overflow");
        }
        Advance(b);
    }
    g_Token_167F4F640[count] = 0;
    return g_Token_167F4F640;
}
} // namespace src_m22

// --- Merged from zqec_trace.cpp ---
namespace src_m23 {
// Engine trace client: returns a debug label for a client entity.

namespace
{
struct ClientClass
{
    byte pad[16];
    const char *networkName;
};

struct ClientNetworkable
{
    struct Methods
    {
        void *pad[3];
        ClientClass *(*GetClientClass)(ClientNetworkable *);
    } *methods;
};

struct ClientEntity
{
    struct Methods
    {
        void *pad[3];
        ClientNetworkable *(*GetClientNetworkable)(ClientEntity *);
    } *methods;
};
}

// @decomp va=0x140220d40 symbol=TraceClientDebugName_140220D40 status=cleaned name=CEngineTraceClient::GetDebugName subsys=engine_core
extern "C" NOINLINE const char *TraceClientDebugName_140220D40(void *, ClientEntity *entity)
{
    if (!entity)
        return "<null>";

    ClientNetworkable *networkable = entity->methods->GetClientNetworkable(entity);
    if (networkable && networkable->methods->GetClientClass(networkable))
        return networkable->methods->GetClientClass(networkable)->networkName;
    return "client entity";
}
} // namespace src_m23
