// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"
#include <cstring>
#include <string.h>

// --- Merged from zqec_queue37.cpp ---
namespace src_m0 {
// Compacts if needed and appends a command text entry under 511 bytes to the command buffer.

namespace
{
struct Command
{
    int tick;
    s64 offset, size;
    int source;
    Command *prev, *next;
};
struct Block
{
    Block* next;
    s64 count;
    Command commands[1];
};
struct Cursor
{
    Block* block;
    s64 index;
};
struct List
{
    byte memory[24];
    Command *head, *tail, *free;
    s64 count;
    void* reserved;
    Cursor last;
    s64 pad;
};
struct Buffer
{
    char data[8192];
    s64 used;
    List list;
    int tick;
    byte pad[12];
    Command* current;
    s64 limit;
    bool processing;
};
}

extern "C" void Compact_14046F1D0(Buffer*);
extern "C" Command* Allocate_140481430(List*);
extern "C" void DLList_InsertAfter(List*, Command*, Command*);
extern "C" void* Copy_14119E100(void*, const void*, size_t);

static DECOMP_NOINLINE bool PastCursor_140482070(List*, Command* node, Cursor* cursor)
{
    Block* block = cursor->block;
    if (!block || cursor->index < 0 || cursor->index >= block->count)
        return false;
    if (node >= block->commands && node < block->commands + block->count)
        return (s64)node > (s64)&block->commands[cursor->index];
    while ((block = block->next) != nullptr)
        if (node >= block->commands && node < block->commands + block->count)
            return true;
    return false;
}

// @decomp va=0x14046ec30 symbol=QueueCommand_14046EC30 status=cleaned name=CCommandBuffer::AddText subsys=engine_core
extern "C" bool QueueCommand_14046EC30(Buffer* buffer, const char* text, s64 length, int tick, int source)
{
    if (length >= 511)
        return false;
    if (buffer->used + length + 1 > buffer->limit)
    {
        Compact_14046F1D0(buffer);
        if (buffer->used + length + 1 > buffer->limit)
            return false;
    }
    Copy_14119E100(buffer->data + buffer->used, text, length);
    u64 end;
    end = _mm_cvtsi128_si64(_mm_cvtsi64_si128(buffer->used + length));
    _WriteBarrier();
    buffer->data[end] = 0;
    ++length;
    Command* node = reinterpret_cast<Command*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((long long)Allocate_140481430(&buffer->list))));
    node->tick = tick;
    _ReadBarrier();
    node->offset = buffer->used;
    node->size = length;
    node->source = source;
    buffer->used += length;
    if (buffer->processing && tick <= buffer->tick)
        DLList_InsertAfter(&buffer->list, buffer->current, node);
    else
    {
        Command* before = buffer->list.head;
        while (before && before->tick <= node->tick)
            before = before->next;

        if (!PastCursor_140482070(&buffer->list, node, &buffer->list.last) && node->prev != node)
        {
            Command* next = node->next;
            if (node->prev)
                node->prev->next = next;
            else
                buffer->list.head = next;
            if (node->next)
                node->next->prev = node->prev;
            else
                buffer->list.tail = node->prev;
            node->prev = node->next = node;
            --buffer->list.count;
        }
        Command* prev;
        node->next = before;
        if (!before)
        {
            prev = node->prev = buffer->list.tail;
            buffer->list.tail = node;
        }
        else
        {
            prev = node->prev = before->prev;
            before->prev = node;
        }
        if (!prev)
            buffer->list.head = node;
        else
            prev->next = node;
        ++buffer->list.count;
    }
    return true;
}
} // namespace src_m0

// --- Merged from zqec_refresh.cpp ---
namespace src_m1 {
// Engine model loader: refreshes brush and model sources against the cache.

namespace
{
struct Sprite
{
    struct Methods
    {
        void* reserved[13];
        void (*Unload)(Sprite*);
    }* methods;
};
struct Model
{
    byte reserved[4];
    char name[0x104];
    unsigned flags;
    int checkedFrame;
    int type;
    byte data[0x2c];
    union
    {
        u16 handle;
        Sprite* sprite;
    };
};
struct ModelEntry
{
    byte reserved[0x10];
    Model* model;
};
struct ModelLoader
{
    byte reserved[0x10];
    ModelEntry* entries;
    byte padding[0x12];
    u16 count;
};
struct ModelCache
{
    struct Methods
    {
        void* reserved[41];
        void (*UnloadStudioModel)(ModelCache*, u16);
    }* methods;
};
struct ModelSourceEntry
{
    const void* data;
    byte reserved[8];
    volatile unsigned state;
};
struct ModelSourceResult
{
    byte reserved[0x10];
    const ModelSourceEntry* entry;
};
struct ModelSource
{
    struct Methods
    {
        void* reserved0[76];
        bool (*Find)(ModelSource*, const char*, ModelSourceResult*);
    }* methods;
};
struct MaterialSystem
{
    struct Methods
    {
        void* reserved[96];
        void (*Purge)(MaterialSystem*);
    }* methods;
};
extern "C" MaterialSystem* g_Materials_14D40B378;
extern "C" ModelCache* g_ModelCache_14D40B328;
extern "C" ModelSource* g_ModelSource_14D40B390;
extern "C" int g_ModelCheckFrame_141716E54;
extern "C" void UnloadBrushModel_140255FC0(ModelLoader*, Model*);
extern "C" void UnloadModel_140256480(ModelLoader*, Model*);
}

// @decomp va=0x1402544c0 symbol=RefreshModelSources_1402544C0 status=cleaned name=CModelLoader::RefreshModelSources subsys=engine_core
extern "C" DECOMP_NOINLINE void RefreshModelSources_1402544C0(ModelLoader* loader, bool force)
{
    u16 count = loader->count;
    size_t index = 0;
    int frame = g_ModelCheckFrame_141716E54;
    if (u16(index) < count)
    {
        size_t remaining = count;
        do
        {
            Model* model = loader->entries[index].model;
            if ((model->flags & 1) && (force || model->checkedFrame != frame))
            {
                ModelSourceResult result;
                if (g_ModelSource_14D40B390->methods->Find(g_ModelSource_14D40B390, model->name, &result) &&
                    result.entry->data && result.entry->state == 0)
                    model->checkedFrame = frame;
                else
                    model->flags &= ~2u;
            }
            ++index;
        } while (--remaining != 0);
    }
    count = loader->count;
    index = 0;
    if (u16(index) < count)
    {
        size_t remaining = count;
        do
        {
            Model* model = reinterpret_cast<ModelEntry*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(loader->entries))))[index].model;
            if (!(model->flags & 2) && (model->flags & 1))
                UnloadModel_140256480(loader, model);
            ++index;
        } while (--remaining != 0);
    }
    g_Materials_14D40B378->methods->Purge(g_Materials_14D40B378);
}
} // namespace src_m1

// --- Merged from zqec_refresh60.cpp ---
namespace src_m2 {
namespace
{
struct Address
{
    int type;
    byte ip[16];
    unsigned short port;
    byte extra, flags;
};
struct Var
{
    struct Methods
    {
        void* pad[14];
        void (*Text)(Var*, const char*);
        void* unused;
        void (*Int)(Var*, int);
    }* methods;
    byte pad[0x50];
    const char* text;
    byte gap[12];
    int value;
};
struct Host
{
    byte pad[32];
    int flags, unknown[3];
    Var* parent;
};
struct Socket { int port, spare, handle, flags, reserved; };

extern "C"
{
extern bool g_Enabled_14B37C52C, g_Offline_14B37BF87;
extern double g_Time_14B37C838;
extern Address g_Default_160676D78;
extern Host g_Host_14173C928;
extern Var *g_Address_141738488, *g_Server_141734E18, *g_Client_141739778;
extern Socket* g_Sockets_160695908;
void Reset_1402672A0();
void Close_140267A50();
int Compare_1411C3A50(const char*, const char*);
void Copy_1411BD6D0(char*, const char*, size_t);
extern int (*HostName_141296F50)(char*, int);
void Resolve_140264860(char*, Address*);
const char* Format_140479A80(Address*, bool);
struct Memory
{
    struct Methods { void* pad[5]; void (*Free)(Memory*, void*); }* methods;
};
extern Memory* g_Memory_14D40B538;
Memory* Init_140462930();
extern Var* g_Choice_14173F168;
extern bool g_Loaded_160697BF0;
struct String { char* data; s64 capacity, grow, size; };
struct Hosts { String* data; s64 capacity, grow; int count; };
struct Choices { byte* data; s64 capacity, grow; int count; };
extern Hosts g_Hosts_160697BF8;
extern Choices g_Choices_160697C18;
void Load_1402673D0(int, Hosts*, Choices*);
void Add_1401E2C00(Hosts*);
void Append_1401E1080(Choices*, int);
void Clear_1401E2E60(Hosts*);
void Set_14047FA30(String*, const char*, size_t);
int Bind_1402649E0(const char*, int*);
void Error_140464C60(const char*, ...);
static FORCEINLINE void Release(void* p)
{
    if (!g_Memory_14D40B538)
        g_Memory_14D40B538 = Init_140462930();
    g_Memory_14D40B538->methods->Free(g_Memory_14D40B538, p);
}
// The last argument allows retrying with an ephemeral port.
static DECOMP_NOINLINE void Open_140267610(int index, int port, int fallback, int, int, bool retry)
{
    Hosts hosts = {};
    Choices choices = {};
    Var* parent = g_Host_14173C928.parent;
    const char* name = g_Host_14173C928.flags & 0x1000 ? "FCVAR_NEVER_AS_STRING" : parent->text ? parent->text : "";
    String host = {};
    Set_14047FA30(&host, name, name ? strlen(name) + 1 : 0);
    Add_1401E2C00(&hosts);
    *hosts.data = {};
    name = host.size ? host.data : "";
    Set_14047FA30(hosts.data, name, name ? strlen(name) + 1 : 0);
    if (host.grow >= 0 && host.data)
        Release(host.data);
    Append_1401E1080(&choices, 1);
    *choices.data = 0;
    if (!g_Loaded_160697BF0)
    {
        g_Loaded_160697BF0 = true;
        Load_1402673D0(0, &g_Hosts_160697BF8, &g_Choices_160697C18);
    }
    for (int i = 0; i < g_Hosts_160697BF8.count; ++i)
    {
        String& source = g_Hosts_160697BF8.data[i];
        int n = hosts.count;
        Add_1401E2C00(&hosts);
        hosts.data[n] = {};
        name = source.size ? source.data : "";
        Set_14047FA30(&hosts.data[n], name, name ? strlen(name) + 1 : 0);
        int j = choices.count;
        Append_1401E1080(&choices, 1);
        choices.data[j] = g_Choices_160697C18.data[i];
    }
    Socket& socket = g_Sockets_160695908[index];
    if (!socket.port)
    {
        int bound = 0;
        for (int i = 0; i < hosts.count; ++i)
        {
            name = hosts.data[i].size ? hosts.data[i].data : "";
            bound = port ? port : fallback;
            byte id = choices.data[i];
            socket.handle = Bind_1402649E0(name, &bound);
            if (!socket.handle && retry)
            {
                bound = -1;
                socket.handle = Bind_1402649E0(name, &bound);
            }
            if (socket.handle)
            {
                g_Choice_14173F168->methods->Int(g_Choice_14173F168, id);
                break;
            }
        }
        if (socket.handle)
            g_Sockets_160695908[index].port = bound;
        else
            Error_140464C60("Failed to allocate a network port");
    }
    if (choices.grow >= 0 && choices.data)
        Release(choices.data);
    Clear_1401E2E60(&hosts);
    if (hosts.grow >= 0 && hosts.data)
        Release(hosts.data);
}
}
}

// @decomp va=0x140267b80 symbol=Refresh_140267B80 status=cleaned name=sub_140267b80 subsys=engine_core
extern "C" DECOMP_NOINLINE void Refresh_140267B80()
{
    Reset_1402672A0();
    g_Time_14B37C838 = 0;
    if (g_Enabled_14B37C52C)
    {
        Close_140267A50();
        Address& address = g_Default_160676D78;
        memset(address.ip, 0, sizeof(address.ip));
        address.port = 0;
        address.type = 0;
        address.flags = 0;
        if (!g_Offline_14B37BF87)
        {
            char name[512];
            Var* parent = g_Host_14173C928.parent;
            int never = g_Host_14173C928.flags & 0x1000;
            const char* value = never ? "FCVAR_NEVER_AS_STRING" : parent->text ? parent->text : "";
            if (Compare_1411C3A50(value, "localhost"))
            {
                value = never ? "FCVAR_NEVER_AS_STRING" : parent->text ? parent->text : "";
                Copy_1411BD6D0(name, value, sizeof(name));
                name[511] = 0;
            }
            else
            {
                HostName_141296F50(name, sizeof(name));
                name[511] = 0;
                Resolve_140264860(name, &address);
            }
            const char* text = Format_140479A80(&address, true);
            g_Address_141738488->methods->Text(g_Address_141738488, text);
        }
        Open_140267610(1, g_Server_141734E18->value, 37015, 0, 0, false);
        g_Server_141734E18->methods->Int(g_Server_141734E18, g_Sockets_160695908[1].port);
        Open_140267610(0, g_Client_141739778->value, 37005, 0, 0, true);
        Open_140267610(3, -1, -1, 0, 0, true);
    }
    else
        Close_140267A50();
}
} // namespace src_m2

// --- Merged from zqec_request52.cpp ---
namespace src_m3 {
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
    Buffer form;
    u32 handle;
    char url[2048];
    byte buffer[0x320];
    int total;
    bool connecting;
};
static_assert(sizeof(Search) == 0xf840, "Search stride");
struct ConVar { byte pad[88]; const char* text; };
struct Center { char name[100]; int ping; byte pad[76]; };
extern "C" {
extern int g_RegionFlags_14173D188, g_UrlFlags_14173D358, g_TokenFlags_1418708D8, g_UidFlags_141840588;
extern ConVar *g_Region_14173D198, *g_Url_14173D368, *g_Token_1418708E8, *g_Uid_141840598;
extern int g_Count_16068CCC0;
extern Center g_Centers_16068CD04[];
char* CopyText_1411BD6D0(char*, const char*, size_t);
void Format_14047CBE0(char*, int, const char*, ...);
double Time_140466C00();
void Reset_14047F070(Buffer*, int);
void Header_1402479E0(Buffer*);
bool WriteFormField_140328590(Buffer*, const char*, const char*);
void Print_14047EEA0(Buffer*, const char*, ...);
static DECOMP_NOINLINE u64 V_atoui64_14047C4B0(const char* text)
{
    u64 value = 0;
    if (text[0] == '0' && (text[1] == 'x' || text[1] == 'X'))
    {
        text += 2;
        for (;;)
        {
            u64 c = *text++;
            if (c >= '0' && c <= '9')
                value = (value << 4) + c - '0';
            else if (c >= 'a' && c <= 'f')
                value = (value << 4) + c - 'a' + 10;
            else if (c >= 'A' && c <= 'F')
                value = (value << 4) + c - 'A' + 10;
            else
                return value;
        }
    }
    if (text[0] == 39)
        return text[1];
    for (;;)
    {
        u64 c = *text++;
        if (c < '0' || c > '9')
            return value;
        value = value * 10 + c - '0';
    }
}}
static FORCEINLINE const char* Text(ConVar* var, int flags)
{
    if (flags & 0x1000)
        return "FCVAR_NEVER_AS_STRING";
    return var->text ? var->text : "";
}
}

// @decomp va=0x140248320 symbol=SearchRequest_140248320 status=cleaned name=sub_140248320 subsys=engine_core
extern "C" DECOMP_NOINLINE void SearchRequest_140248320(Search* search)
{
    char region[64];
    CopyText_1411BD6D0(region, Text(g_Region_14173D198, g_RegionFlags_14173D188), 64);
    region[63] = 0;
    for (char* p = region; *p; ++p)
        if (*p == ' ')
            *p = '+';
    char query[256] = {};
    Format_14047CBE0(query, 256, "emptyservers-client");
    float elapsed = float(Time_140466C00() - search->started);
    Format_14047CBE0(search->url, 2048, "%s%s?qt=%s&dc=%s&it=%i&searchT=%0.1f",
        Text(g_Url_14173D368, g_UrlFlags_14173D358), "emptyservers/", query, region, search->attempts, elapsed);
    Buffer* form = &search->form;
    form->flags |= 5;
    form->get = 0;
    form->put = 0;
    form->error = 0;
    form->offset = 0;
    form->maxPut = -1;
    Reset_14047F070(form, 0);
    Header_1402479E0(form);
    const char* token = Text(g_Token_1418708E8, g_TokenFlags_1418708D8);
    u64 uid = V_atoui64_14047C4B0(Text(g_Uid_141840598, g_UidFlags_141840588));
    WriteFormField_140328590(form, "securityToken", token);
    Print_14047EEA0(form, "--------------0xKhTmLbOuNdArY\r\n");
    Print_14047EEA0(form, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", "securityUID");
    Print_14047EEA0(form, "%llu\r\n", uid);
    if (g_Count_16068CCC0 > 0)
    {
        Center* center = g_Centers_16068CD04;
        int i = 0;
        do
        {
            i = _mm_cvtsi128_si32(_mm_cvtsi32_si128(i));
            char key[16], value[64];
            Format_14047CBE0(key, 16, "dcp%i", i);
            Format_14047CBE0(value, 64, "%s::%d", center->name, center->ping);
            WriteFormField_140328590(form, key, value);
            ++i;
            ++center;
        } while (i < g_Count_16068CCC0);
    }
    Print_14047EEA0(form, "--------------0xKhTmLbOuNdArY--\r\n\r\n\r\n");
    search->submit = true;
    search->retry = false;
}
} // namespace src_m3

// --- Merged from zqec_screen56.cpp ---
namespace src_m4 {
namespace
{
struct Buffer
{
    void* data;
    s64 capacity, grow, get, put;
    byte error, flags;
    int tab;
    s64 maximum, offset;
    void (*read)();
    void (*write)();
    unsigned state : 2;
};
struct Device
{
    struct Methods
    {
        void* slots[57];
        void (*Size)(Device*, int*, int*);
    }* methods;
};
struct FS
{
    struct Methods
    {
        void* pad;
        int (*Write)(FS*, void*, s64, void*);
        void* (*Open)(FS*, const char*, const char*, const char*, unsigned);
        void (*Close)(FS*, void*);
        void* pad2;
        int (*Tell)(FS*, void*);
    }* methods;
};
struct Manager { void* pad; FS fs; };
struct Memory
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Memory*, void*);
    }* methods;
};
struct Unused {};
extern "C"
{
extern Device* g_Device_14D40B378;
extern Manager* g_Manager_14171A598;
extern Memory* g_Memory_14D40B538;
extern int g_Quality_14171A08C;
void Read_1401F9930();
void Write_14047F000();
const char* Format_14047CD00(float, int, int);
void Copy_1411BD6D0(char*, const char*, int);
Memory* Init_140462930();
void EncodeImage(Buffer*, int, int, int);
static DECOMP_NOINLINE void Encode_14027FEA0(Unused, Buffer* buffer, int quality, int width, int height)
{
    EncodeImage(buffer, quality, width, height);
}
}
}

// @decomp va=0x1402801c0 symbol=Screenshot_1402801C0 status=cleaned name=sub_1402801c0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Screenshot_1402801C0(u64 width, const char* filename, int height)
{
    alignas(16) Buffer buffer;
    buffer.data = nullptr;
    buffer.capacity = 0;
    buffer.grow = 0;
    buffer.error = 0;
    buffer.flags = 0;
    buffer.get = 0;
    buffer.put = 0;
    buffer.tab = 0;
    buffer.offset = 0;
    buffer.maximum = 0;
    buffer.read = Read_1401F9930;
    buffer.write = Write_14047F000;
    buffer.state = 0;
    int quality = g_Quality_14171A08C;
    Device* device = (Device*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)g_Device_14D40B378));
    device->methods->Size(device, (int*)&width, &height);
    Encode_14027FEA0({}, &buffer, quality, int(width), height);
    int size = 0;
    void* file = g_Manager_14171A598->fs.methods->Open(&g_Manager_14171A598->fs, filename, "wb", nullptr, 0);
    if (file)
    {
        g_Manager_14171A598->fs.methods->Write(&g_Manager_14171A598->fs, buffer.data, buffer.put, file);
        size = _mm_cvtsi128_si32(_mm_cvtsi32_si128(g_Manager_14171A598->fs.methods->Tell(&g_Manager_14171A598->fs, file)));
        g_Manager_14171A598->fs.methods->Close(&g_Manager_14171A598->fs, file);
    }
    int w, h;
    g_Device_14D40B378->methods->Size(g_Device_14D40B378, &w, &h);
    char raw[64], compressed[64];
    const char* rawSize = Format_14047CD00(float(w * h * 3), 2, 0);
    _ReadWriteBarrier();
    Copy_1411BD6D0(raw, rawSize, 64);
    raw[63] = 0;
    const char* fileSize = Format_14047CD00(float(size), 2, 0);
    _ReadWriteBarrier();
    Copy_1411BD6D0(compressed, fileSize, 64);
    compressed[63] = 0;
    if (buffer.grow >= 0 && buffer.data)
    {
        if (!g_Memory_14D40B538)
            g_Memory_14D40B538 = Init_140462930();
        g_Memory_14D40B538->methods->Free(g_Memory_14D40B538, buffer.data);
    }
}
} // namespace src_m4

// --- Merged from zqec_search50.cpp ---
namespace src_m5 {
namespace
{
struct ConVar
{
    struct Methods
    {
        void* slots[16];
        void (*SetInt)(ConVar*, int);
    }* methods;
};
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
    byte pad5[4];
    bool connecting;
};
static_assert(sizeof(Search) == 0xf840, "Search stride");
struct Server { u64 pad; int state; byte pad2[0x25264e8-12]; Search searches[130]; };
struct Slot { u32 handle; byte pad[0x574]; };
struct Request { int state; u32 token; byte pad[0x490]; int flags; };
struct Entry { Request* object; int* state; };
extern "C" {
extern int g_Mode_14180A128;
extern ConVar *g_Clear_141872B18, *g_Reset_14173E758;
extern byte g_Search_14B37C530[452];
extern Server g_Server_16073AE00;
extern Slot g_Slots_14C064494[];
extern Entry g_Entries_14C113490[];
extern volatile long g_Sequence_14C05F53C;
void UpdatePartySearchStatus_140332360(void*);
double Time_140466C00();
char* CopyText_1411BD6D0(char*, const char*, size_t);
static DECOMP_NOINLINE void AbortSearch_14032A670(u32 handle)
{
    u32 index = handle & 0xffff;
    if (index <= 512 && g_Slots_14C064494[index].handle == handle)
    {
        Entry* entry = &g_Entries_14C113490[index];
        if (entry)
        {
            Request* request = entry->object;
            if (request->state != 3 && request->state != 0)
            {
                u16 low = u16(request->token);
                u32 seq = _InterlockedIncrement(&g_Sequence_14C05F53C);
                entry->object->token = (seq << 16) | low;
                entry->object->flags = 0;
                entry->object->state = 3;
            }
        }
    }
}
}
}

// @decomp va=0x1402495c0 symbol=RestartSearch_1402495C0 status=cleaned name=sub_1402495c0 subsys=engine_core
extern "C" DECOMP_NOINLINE void RestartSearch_1402495C0()
{
    if (g_Mode_14180A128 >= 2)
        return;
    g_Clear_141872B18->methods->SetInt(g_Clear_141872B18, 0);
    g_Reset_14173E758->methods->SetInt(g_Reset_14173E758, 0);
    memset(g_Search_14B37C530, 0, sizeof(g_Search_14B37C530));
    UpdatePartySearchStatus_140332360(g_Search_14B37C530);
    for (s64 i = 0, left = 130; left; --left, ++i)
    {
        Search& old = g_Server_16073AE00.searches[i];
        if (old.active)
        {
            old.cancelled = true;
            AbortSearch_14032A670(old.handle);
            old.active = false;
        }
    }
    if (g_Server_16073AE00.state >= 2)
        return;
    Search* search;
    char* name;
    int *attempts, *count;
    bool* retry;
    for (unsigned i = 0; i < 130; ++i)
    {
        if (!g_Server_16073AE00.searches[i].active)
        {
            search = &g_Server_16073AE00.searches[i];
            name = g_Server_16073AE00.searches[i].name;
            attempts = &g_Server_16073AE00.searches[i].attempts;
            count = &g_Server_16073AE00.searches[i].count;
            retry = &g_Server_16073AE00.searches[i].retry;
            goto start;
        }
    }
    // Cancelling all active requests above leaves a free slot.
    search = nullptr;
    name = (char*)offsetof(Search, name);
    attempts = (int*)offsetof(Search, attempts);
    count = (int*)offsetof(Search, count);
    retry = (bool*)offsetof(Search, retry);
start:
    search->active = true;
    search->cancelled = false;
    search->started = float(Time_140466C00());
    search->lastPing = -1.f;
    search->ping = false;
    search->token = 0;
    search->type = 2;
    search->count = 0;
    search->submit = false;
    search->status = 0;
    search->connecting = false;
    search->name[0] = 0;
    memset(search->buffer, 0, sizeof(search->buffer));
    CopyText_1411BD6D0(name, "", sizeof(search->name));
    name[31] = 0;
    *attempts = 0;
    *count = 0;
    *retry = true;
}
} // namespace src_m5

// --- Merged from zqec_segments72.cpp ---
namespace src_m6 {
struct Segment
{
    char* volatile base;
    size_t size;
    Segment* next;
    volatile unsigned flags;
};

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
    char pad[16];
    size_t checks, magic;
    Chunk* bins[66];
    Chunk* trees[32];
    size_t footprint;
    char control[40];
    Segment segment;
};
extern "C" __declspec(noreturn) void Fatal_1411BEAF0();

struct Region
{
    char* base;
    char* allocation;
    unsigned protection;
    size_t size;
    unsigned state, current, type;
};
extern "C" __declspec(dllimport) size_t VirtualQuery(void*, Region*, size_t);
extern "C" __declspec(dllimport) int VirtualFree(void*, size_t, unsigned);
extern "C" __declspec(noinline) int ReleaseMemory_1404662A0(Heap*, char* base, size_t size)
{
    Region region;
    while (size)
    {
        if (!VirtualQuery(base, &region, sizeof(region)) || region.base != base || region.allocation != base ||
            region.state != 0x1000 || region.size > size || !VirtualFree(base, 0, 0x8000))
            return -1;
        base += region.size;
        size -= region.size;
    }
    return 0;
}

// @decomp va=0x14046a5f0 symbol=ReleaseSegments_14046A5F0 status=cleaned name=sub_14046a5f0 subsys=engine_core
extern "C" size_t ReleaseSegments_14046A5F0(Heap* heap)
{
    size_t released = 0;
    int count = 0;
    Segment* prev = &heap->segment;
    Segment* segment = prev->next;
    while (segment)
    {
        unsigned segmentFlags = segment->flags;
        char* base = segment->base;
        size_t size = segment->size;
        Segment* nextSegment = segment->next;
        ++count;
        if ((segmentFlags & 9) == 1)
        {
            size_t low = size_t(base) & 15;
            Chunk* best = reinterpret_cast<Chunk*>(base + (low == 0 ? 0 : (-low & 15)));
            size_t length = best->head & ~size_t(7);
            // Leave space for the segment metadata at the end of the mapping.
            char* limit = reinterpret_cast<char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((long long)(base + size - 80))));

            char* end = reinterpret_cast<char*>(best) + length;
            if (!(best->head & 2) && end >= limit)
            {
                if (best == heap->victim)
                {
                    heap->victim = nullptr;
                    heap->victimSize = 0;
                }
                else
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
                }
                if (!size || !ReleaseMemory_1404662A0(heap, base, size))
                {
                    released += size;
                    heap->footprint -= size;
                    segment = prev;
                    segment->next = nextSegment;
                }
                else
                {
                    unsigned bin;
                    size_t scaled = length >> 8;
                    if (!scaled)
                        bin = 0;
                    else if (scaled > 65535)
                        bin = 31;
                    else
                    {
                        unsigned long bit;
                        _BitScanReverse(&bit, unsigned(scaled));
                        bin = 2 * bit + ((length >> (bit + 7)) & 1);
                    }
                    Chunk** root = &heap->trees[bin];
                    best->index = bin;
                    best->child[0] = best->child[1] = nullptr;
                    if (!(heap->treeMap & (1u << bin)))
                    {
                        heap->treeMap |= 1u << bin;
                        *root = best;
                        best->parent = reinterpret_cast<Chunk*>(root);
                        best->next = best->prev = best;
                    }
                    else
                    {
                        Chunk* node = *root;
                        size_t bits = length << (bin == 31 ? 0 : size_t(63) - ((bin >> 1) + 6));
                        for (;;)
                        {
                            if ((node->head & ~size_t(7)) != length)
                            {
                                Chunk** child = &node->child[bits >> 63];
                                bits <<= 1;
                                if (*child)
                                    node = *child;
                                else if (child >= heap->least)
                                {
                                    *child = best;
                                    best->parent = node;
                                    best->next = best->prev = best;
                                    break;
                                }
                                else
                                    Fatal_1411BEAF0();
                            }
                            else
                            {
                                if (node >= heap->least && node->next >= heap->least)
                                {
                                    Chunk* first = node->next;
                                    node->next = first->prev = best;
                                    best->prev = node;
                                    best->next = first;
                                    best->parent = nullptr;
                                    break;
                                }
                                Fatal_1411BEAF0();
                            }
                        }
                    }
                }
            }
        }
        prev = segment;
        segment = nextSegment;
    }
    heap->checks = count > 255 ? count : 255;
    return released;
}
} // namespace src_m6

// --- Merged from zqec_send23.cpp ---
namespace src_m7 {
// Engine networking: serializes send-table property definitions to a bit writer.

namespace
{
struct BitWriter
{
    unsigned* data;
    int bytes;
    int bits;
    int position;
    bool overflow;

};

struct SendTable;
struct Prop
{
    int type, bits;
    byte pad0[8];
    float low, high;
    byte pad1[16];
    int count;
    byte pad2[4];
    const char* exclude;
    byte pad3[8];
    const char* name;
    byte pad4[12];
    byte priority;
    unsigned flags;
    byte pad5[20];
    SendTable* child;
    byte pad6[16];
};
static_assert(sizeof(Prop) == 0x88, "Prop size");

struct SendTable
{
    Prop* props;
    int count;
    byte pad[0x4b8 - 12];
    const char* name;
};

extern "C" void WriteString_14046DE30(BitWriter*, const char*);
extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];
static FORCEINLINE void WriteIndex(BitWriter* writer, unsigned value, int bits)
{
    if (writer->position + bits > writer->bits)
    {
        writer->position = writer->bits;
        writer->overflow = true;
        return;
    }
    unsigned word = _mm_cvtsi128_si32(_mm_cvtsi32_si128(writer->position >> 5));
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

static DECOMP_NOINLINE void WriteCheckedBits_1401F9620(BitWriter* writer, unsigned value, int bits, bool = true, const char* = nullptr)
{
    WriteIndex(writer, value, bits);
}

static FORCEINLINE void WriteFloat(BitWriter* writer, float value)
{
    volatile float copy = value;
    WriteCheckedBits_1401F9620(writer, *reinterpret_cast<volatile unsigned*>(&copy), 32);
}
}

// @decomp va=0x14021c5f0 symbol=WriteSendTable_14021C5F0 status=cleaned name=WriteSendTable subsys=engine_core
extern "C" bool WriteSendTable_14021C5F0(SendTable* table, BitWriter* writer)
{
    WriteString_14046DE30(writer, table->name);
    WriteCheckedBits_1401F9620(writer, table->count, 10);
    for (int i = 0; i < table->count; ++i)
    {
        Prop& prop = table->props[i];
        WriteIndex(writer, prop.type, 5);
        WriteString_14046DE30(writer, prop.name);
        WriteIndex(writer, (u16)prop.flags, 16);
        WriteCheckedBits_1401F9620(writer, prop.priority, 8);
        if (prop.type == 10)
            WriteString_14046DE30(writer, prop.child->name);
        else if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(prop.flags >> 6)) & 1)
            WriteString_14046DE30(writer, prop.exclude);
        else if (prop.type == 5)
            WriteCheckedBits_1401F9620(writer, prop.count, 10);
        else
        {
            WriteFloat(writer, prop.low);
            WriteFloat(writer, prop.high);
            WriteCheckedBits_1401F9620(writer, prop.bits, 7);
        }
    }
    return !writer->overflow;
}
} // namespace src_m7
