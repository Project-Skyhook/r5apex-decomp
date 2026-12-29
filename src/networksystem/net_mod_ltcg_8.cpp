// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from zqnt_writeclasses.cpp ---
namespace src_m0 {
// Network: serializes server class descriptors to a bit writer.

namespace
{
template<class T> struct Entries
{
    T* entries;
    s64 capacity, growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_Allocator_14D40B538;
}

static FORCEINLINE s64 CalcCapacity(s64 current, s64 grow, s64 needed)
{
    if (grow)
    {
        s64 previous = needed - 1;
        return previous - previous % grow + grow;
    }
    if (!current)
        current = 1;
    while (current < needed)
        current *= 2;
    return current;
}

template<class T> static FORCEINLINE void Grow(Entries<T>& list, s64 extra)
{
    s64 grow = list.growSize;
    if (grow < 0)
        return;

    s64 increment = _mm_cvtsi128_si64(_mm_cvtsi64_si128(extra));
    s64 needed = list.capacity + increment;
    s64 capacity = CalcCapacity(list.capacity, grow, needed);
    if (capacity < needed)
    {
        if (!capacity && needed < 0)
            --capacity;
        else
            while (capacity < needed)
                capacity = (capacity + needed) / 2;
    }
    list.capacity = capacity;
    if (list.entries)
        list.entries = static_cast<T*>(Memory()->Realloc(list.entries, list.capacity * sizeof(T)));
    else
    {
        size_t bytes = list.capacity * sizeof(T);
        list.entries = static_cast<T*>(Memory()->Alloc(bytes));
    }
}

template<class T> static FORCEINLINE void Append(Entries<T>& list, const T& system)
{
    int index = list.count;
    u64 difference;
    _subborrow_u64(0, u64(s64(index + 1)), u64(list.capacity), &difference);
    s64 extra = s64(difference);
    if (extra > 0)
        Grow(list, extra);
    ++list.count;
    list.entries[index] = system;
}


struct ClassInfo { int index; char table[256], name[256]; };
struct Table { byte pad[0x4b8]; const char* name; };
struct ServerClass
{
    const char* name;
    Table* table;
    ServerClass* next;
    int index;
};
struct Writer
{
    unsigned* data;
    int bytes, bits, position;
    bool overflow;
};

extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];

// The range-check arguments are unused for fixed-width message fields.
extern "C" {
static DECOMP_NOINLINE void WriteCheckedBits_1401F9620(Writer* writer, unsigned value, int bits, bool checkRange = false, const char* field = nullptr)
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
}


struct Message;
struct Methods
{
    void* reserved[5];
    bool (*Write)(Message*, Writer*);
    void* gap[2];
    int (*Type)(Message*);
    const char* (*Name)(Message*);
};
struct Message
{
    Methods* methods;
    int group;
    bool reliable;
    void* channel;
    void* handler;
    bool local;
    Entries<ClassInfo> entries;
    int total;
};

extern "C" Methods g_ClassTable_14133F940;
extern "C" char* Strncpy_1411BD6D0(char*, const char*, size_t);

extern "C" void DestroyClasses_1402BD570(Message*);
}

// @decomp va=0x14030bed0 symbol=WriteServerClasses_14030BED0 status=cleaned name=WriteServerClasses subsys=network
extern "C" DECOMP_NOINLINE void WriteServerClasses_14030BED0(ServerClass* item, Writer* writer)
{
    __declspec(align(16)) Message msg;
    msg.reliable = true;
    msg.methods = &g_ClassTable_14133F940;
    msg.group = 0;
    msg.channel = nullptr;
    msg.entries.entries = nullptr;
    msg.entries.capacity = 0;
    msg.entries.growSize = 0;
    msg.entries.count = 0;
    msg.local = false;
    for (; item; item = item->next)
    {
        ClassInfo entry;
        entry.index = item->index;
        Strncpy_1411BD6D0(entry.table, item->table->name, 256);
        entry.table[255] = 0;
        Strncpy_1411BD6D0(entry.name, item->name, 256);
        entry.name[255] = 0;
        Append(msg.entries, entry);
    }
    msg.methods->Name(&msg);
    WriteCheckedBits_1401F9620(writer, msg.methods->Type(&msg), 7);
    if (!writer->overflow)
        msg.methods->Write(&msg, writer);
    DestroyClasses_1402BD570(&msg);
}

extern "C" __declspec(dllexport) void WriteClassField(Writer* writer, unsigned value, int width)
{
    WriteCheckedBits_1401F9620(writer, value, width);
}
} // namespace src_m0

// --- Merged from zqnt_writers.cpp ---
namespace src_m1 {
// Network: WriteToBuffer serializers for pickup, signon state, and set-team messages.

namespace
{
struct Writer
{
    unsigned* data;
    int bytes, bits, position;
    bool overflow;
};

struct Claim
{
    byte header[32];
    int item, slot, tick, command;
};

struct Grant
{
    byte header[32];
    int item, handle, slot, tick, command;
    float position[3];
};

struct Signon
{
    byte header[32];
    int state, count;
    char name[64], mode[32];
    u64 id;
    char level[1];
};

struct SetTeam
{
    byte header[32];
    int team;
};


extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];

// The range-check arguments are unused for fixed-width message fields.
extern "C" {
static DECOMP_NOINLINE void WriteCheckedBits_1401F9620(Writer* writer, unsigned value, int bits, bool checkRange = false, const char* field = nullptr)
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
}

extern "C" void WriteSigned_14046D090(Writer*, int, int);
extern "C" void WritePosition_14046D870(Writer*, const float*);
extern "C" void WriteString_14046DE30(Writer*, const char*);
}

// @decomp va=0x140352690 symbol=ClaimPickup_Write status=cleaned name=CLC_ClaimClientSidePickup::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool ClaimPickup_Write(const Claim* msg, Writer* writer)
{
    WriteCheckedBits_1401F9620(writer, msg->item, 10);
    WriteCheckedBits_1401F9620(writer, msg->slot, 8);
    WriteSigned_14046D090(writer, msg->tick, 32);
    WriteSigned_14046D090(writer, msg->command, 32);
    return !writer->overflow;
}

// @decomp va=0x1403570d0 symbol=GrantPickup_Write status=cleaned name=SVC_GrantClientSidePickup::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool GrantPickup_Write(const Grant* msg, Writer* writer)
{
    WriteCheckedBits_1401F9620(writer, msg->item, 10);
    WriteSigned_14046D090(writer, msg->handle, 32);
    WriteCheckedBits_1401F9620(writer, msg->slot, 8);
    WriteSigned_14046D090(writer, msg->tick, 32);
    WriteSigned_14046D090(writer, msg->command, 32);
    WritePosition_14046D870(writer, msg->position);
    return !writer->overflow;
}

// @decomp va=0x140356770 symbol=SignonState_Write status=cleaned name=NET_SignonState::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool SignonState_Write(const Signon* msg, Writer* writer)
{
    WriteCheckedBits_1401F9620(writer, msg->state, 8);
    WriteSigned_14046D090(writer, msg->count, 32);
    WriteString_14046DE30(writer, msg->name);
    WriteString_14046DE30(writer, msg->mode);
    u64 id = msg->id;
    const volatile u32* words = reinterpret_cast<const u32*>(&id);
    WriteCheckedBits_1401F9620(writer, static_cast<u32>(id), 32);
    WriteCheckedBits_1401F9620(writer, words[1], 32);
    WriteString_14046DE30(writer, msg->level);
    return !writer->overflow;
}

// @decomp va=0x1403556c0 symbol=SetTeam_Write status=cleaned name=SVC_SetTeam::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool SetTeam_Write(const SetTeam* msg, Writer* writer)
{
    WriteCheckedBits_1401F9620(writer, msg->team, 7);
    return true;
}
} // namespace src_m1

// --- Merged from zqrd_clearnet.cpp ---
namespace src_m2 {
namespace
{
struct Record
{
    void* data[12];
    Record* prev;
    Record* next;
};
struct Block
{
    Block* next;
    ptrdiff_t count;
    Record records[1];
};
struct Iterator
{
    Block* block;
    ptrdiff_t index;
    FORCEINLINE Iterator(Block* b = nullptr, ptrdiff_t i = -1): block(b), index(i) {}
    FORCEINLINE bool operator==(const Iterator& rhs) const
    {
        return block == rhs.block && index == rhs.index;
    }
    FORCEINLINE bool Valid() const
    {
        return block && index >= 0 && index < block->count;
    }
    FORCEINLINE static Iterator First(Block* b)
    {
        return b ? Iterator(b, 0) : Iterator();
    }
    FORCEINLINE Iterator Next() const
    {
        if (!Valid())
            return Iterator();
        if (index + 1 < block->count)
            return Iterator(block, index + 1);
        return First(block->next);
    }
};
}

static DECOMP_NOINLINE bool IsRecordAfterIterator_1402A1720(void*, const Record* record, const Iterator& iterator)
{
    Block* block = iterator.block;
    if (!block || iterator.index < 0 || iterator.index >= block->count)
        return false;

    const Record* first = block->records;
    if (record >= first && record < first + block->count)
        return reinterpret_cast<intptr_t>(record) > reinterpret_cast<intptr_t>(block->records + iterator.index);

    for (block = block->next; block; block = block->next)
    {
        const Record* blockFirst = block->records;
        if (record >= blockFirst && record < blockFirst + block->count)
            return true;
    }
    return false;
}


namespace
{
struct Store
{
    Block* head;
    void* pad[2];
    Record* first;
    Record* last;
    Record* free;
    size_t count;
    size_t reserved;
    Iterator end;
};
}

extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" void Destroy_1401FB5B0(void*);

// @decomp va=0x1402c2f20 symbol=ClearStore_1402C2F20 status=cleaned name=ClearStore subsys=network
extern "C" DECOMP_NOINLINE void ClearStore_1402C2F20(Store* self)
{
    if (self->end == Iterator())
        return;
    for (Iterator it = Iterator::First(self->head); !(it == Iterator()); it = it.Next())
    {
        if (it.Valid())
        {
            Record* record = &it.block->records[it.index];
            if (record && !IsRecordAfterIterator_1402A1720(self, record, self->end) &&
                (record->prev != record || record->next == record))
            {
                if (record->data[4])
                    Delete_14117FCF0(record->data[4], 1);
                Destroy_1401FB5B0(&record->data[6]);
                record->prev = record;
                record->next = self->free;
                self->free = record;
            }
        }
        alignas(16) Iterator end = self->end;
        if (it == end)
            break;
    }
    self->first = nullptr;
    self->last = nullptr;
    self->count = 0;
}
} // namespace src_m2

// --- Merged from zqsl_draw.cpp ---
namespace src_m3 {
extern "C" __declspec(selectany) int _fltused = 0x9875;

namespace
{
struct Panel
{
    struct Methods { void* (*Handle)(Panel*); }* methods;
};
struct PanelManager
{
    struct Methods
    {
        void* slots[12];
        void (*GetSize)(PanelManager*, void*, int*, int*);
        void* slots1[6];
        void (*GetPosition)(PanelManager*, void*, int*, int*);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;

struct Vertex
{
    float x, y, z, u, v;
    FORCEINLINE void SetPosition(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
};
struct Format { u64 attributes; int stride, reserved; void* data; };
struct Context
{
    struct Methods
    {
        void* slot;
        void (*Release)(Context*);
        void* slots0[17];
        void (*Bind)(Context*, void*, int);
        void* slots1[63];
        Vertex* (*Begin)(Context*, int, Format*, int);
        void* slot1;
        void (*End)(Context*, int);
        void* slots2[10];
        void (*Draw)(Context*, Format*, int);
    }* methods;
};
struct Display
{
    struct Methods
    {
        void* slots[126];
        Context* (*GetContext)(Display*);
    }* methods;
};
extern "C" Display* g_Display_14D40B378;
struct Bindings;
extern "C" void NetworkBindings_Clear_1402C3F20(Bindings*);
extern "C" bool Less_1402C3F00(const void*, const void*);
struct Bindings
{
    decltype(&Less_1402C3F00) compare;
    void* nodes;
    u64 capacity;
    s64 growth;
    u16 root, count, freeHead, last;
    void* elements;

    FORCEINLINE Bindings()
    {
        compare = Less_1402C3F00;
        _mm_storeu_si128(reinterpret_cast<__m128i*>(&nodes), _mm_setzero_si128());
        growth = 0;
        root = 0xffff;
        count = 0;
        freeHead = 0xffff;
        last = 0xffff;
        elements = nullptr;
    }
    FORCEINLINE ~Bindings() { NetworkBindings_Clear_1402C3F20(this); }
};
}

// @decomp va=0x1402c4310 symbol=DrawPanelTexture_1402C4310 status=cleaned name=DrawPanelTexture subsys=network
extern "C" DECOMP_NOINLINE void DrawPanelTexture_1402C4310(Panel* panel, void* material, int x, int y, int right, int bottom, int dx, int dy)
{
    Bindings bindings;
    int height;
    int width[2];
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    methods->GetSize(manager, panel->methods->Handle(panel), &width[0], &height);
    float scale = 1.0f;
    if (bottom > height)
    {
        scale = float(height - y) / float(bottom - y);
        bottom = height;
    }
    if (bottom > y)
    {
        {
            int left, top;
            manager = g_PanelManager_14D40B358;
            methods = manager->methods;
            methods->GetPosition(manager, panel->methods->Handle(panel), &left, &top);
            x += left;
            y += top;
        }
        {
            manager = g_PanelManager_14D40B358;
            methods = manager->methods;
            methods->GetPosition(manager, panel->methods->Handle(panel), &height, &width[0]);
            right += height + dx;
            bottom += width[0] + dy;
        }
        auto context = g_Display_14D40B378->methods->GetContext(g_Display_14D40B378);
        context = reinterpret_cast<Context*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(context))));
        context->methods->Bind(context, material, 0);
        Format format = { 0x2000001, 20, 0, nullptr };
        Vertex* vertices = context->methods->Begin(context, 4, &format, 9);
        if (vertices)
        {
            vertices[0].SetPosition(float(x + dx), float(y + dy), 0);
            vertices[0].u = 0;
            vertices[0].v = 0;
            vertices[1].SetPosition(float(right), float(y + dy), 0);
            vertices[1].u = 1;
            vertices[1].v = 0;
            vertices[2].SetPosition(float(right), float(bottom), 0);
            vertices[2].u = 1;
            vertices[2].v = scale;
            vertices[3].SetPosition(float(x + dx), float(bottom), 0);
            vertices[3].u = 0;
            vertices[3].v = scale;
            context->methods->End(context, 4);
            context->methods->Draw(context, &format, 0);
        }
        context->methods->Release(context);
    }
}
} // namespace src_m3

// --- Merged from zqsl_parsefield.cpp ---
namespace src_m4 {
namespace
{
struct Directory;
struct Structure;
struct Record { const char* name; size_t index; };
union Option { char text[8]; size_t value; };
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" int ToInt_1411ADD80(const char*);
extern "C" Record* FindNetRecord_14035D810(const char*, Directory*);
extern "C" Record* FindNetRecord_14035DA00(const char*, Directory*);
extern "C" bool AddPersistenceField_14035DF80(Directory*, Structure*, int, size_t, const char*, const char*);
extern "C" void Error_140464C60(const char*, ...);
extern "C" void ParseFields_14035DD40(const char*, char*, size_t, char*, size_t, char*, size_t, char*);

// The declaration parser uses fixed buffer sizes.
static DECOMP_NOINLINE void ParsePersistenceTypeDeclaration_14035DD40(
    const char* line, char* type, size_t typeSize, char* option, size_t optionSize,
    char* name, size_t nameSize, char* extent, size_t extentSize)
{
    ParseFields_14035DD40(line, type, 64, option, 8, name, 64, extent);
}

static FORCEINLINE const unsigned char* Cursor(const unsigned char* p)
{
    return reinterpret_cast<const unsigned char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)p)));
}

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

static FORCEINLINE int CompareType(const unsigned char* rhs, const unsigned char* lhs) {
    for (;;) {
        int left = lhs[0], right = rhs[0];
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
        left = lhs[1];
        right = rhs[1];
        lhs = Cursor(lhs + 2);
        rhs = Cursor(rhs + 2);
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
    }
}
}

// @decomp va=0x14035e300 symbol=ParsePersistenceField_14035E300 status=cleaned name=ParsePersistenceField subsys=network
extern "C" DECOMP_NOINLINE bool ParsePersistenceField_14035E300(const char* line, Directory* dir, Structure* owner)
{
    char type[64], name[64], extent[64];
    Option option;
    ParsePersistenceTypeDeclaration_14035DD40(line, type, 64, option.text, 8, name, 64, extent, 64);
    if (!type[0] || !name[0])
    {
        Error_140464C60("Couldn't parse var type and/or name from line: %s\n", line);
        return false;
    }
    int kind;
    size_t subtype;
    if (!CompareType((const byte*)"bool", (const byte*)type))
    {
        subtype = option.value;
        kind = 0;
    }
    else if (!CompareType((const byte*)"int", (const byte*)type))
    {
        subtype = option.value;
        kind = 1;
    }
    else if (!CompareType((const byte*)"float", (const byte*)type))
    {
        subtype = option.value;
        kind = 2;
    }
    else if (!Compare_140466D30(type, "string"))
    {
        int size = ToInt_1411ADD80(option.text);
        if (size <= 0)
        {
            if (*option.text)
                Error_140464C60("Cannot define a string with size argument of \"%s\".", option.text);
            else
                Error_140464C60("String defs require a size argument (ex: \"string{32}\".\n");
            goto invalid;
        }
        kind = 3;
        subtype = size;
    }
    else if (Record* record = FindNetRecord_14035D810(type, dir))
    {
        kind = 4;
        subtype = record->index;
    }
    else if (Record* other = FindNetRecord_14035DA00(type, dir))
    {
        kind = 5;
        subtype = other->index;
    }
    else
    {
invalid:
        Error_140464C60("Unrecognized type '%s' or invalid argument for var '%s', line:\n  %s\n", type, name, line);
        return false;
    }
    return AddPersistenceField_14035DF80(dir, owner, kind, subtype, name, extent) != false;
}
} // namespace src_m4

// --- Merged from zqsl_server.cpp ---
namespace src_m5 {
// Network: serializes an SVC_ServerInfo message to a bit writer.

namespace
{
struct Writer
{
    unsigned* data;
    int bytes, bits, position;
    bool overflow;
};

extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];

// The range-check arguments are unused for fixed-width message fields.
extern "C" {
static DECOMP_NOINLINE void WriteCheckedBits_1401F9620(Writer* writer, unsigned value, int bits, bool checkRange = false, const char* field = nullptr)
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
}

extern "C" void WriteSigned_14046D090(Writer*, int, int);

extern "C" bool WriteString_14046DE30(Writer*, const char*);
extern "C" bool WriteBits_14046D130(Writer*, const void*, size_t);


static FORCEINLINE void WriteFlag(Writer* writer, bool value)
{
    if (writer->position + 1 > writer->bits)
        writer->overflow = true;
    if (!writer->overflow)
    {
        byte& target = reinterpret_cast<byte*>(writer->data)[static_cast<s64>(writer->position) >> 3];
        if (value)
            target |= 1 << (writer->position & 7);
        else
            target &= ~(1 << (writer->position & 7));
        ++writer->position;
    }
}

static FORCEINLINE void WriteFirstFlag(Writer* writer, bool value)
{
    if (writer->position + 1 > writer->bits)
        writer->overflow = true;
    if (!writer->overflow)
    {
        auto* data = reinterpret_cast<byte*>(writer->data);
        s64 index = static_cast<s64>(writer->position) >> 3;
        unsigned current = *(index + data);
        if (value)
            current |= 1u << (writer->position & 7);
        else
            current &= ~(1u << (writer->position & 7));
        data[_mm_cvtsi128_si64(_mm_cvtsi64_si128(index))] = byte(current);
        ++writer->position;
    }
}

struct ServerInfo
{
    byte header[32];
    int protocol, serverCount;
    bool dedicated;
    int gameType;
    char platform;
    int checksum, maxClients, maxClasses, playerSlot;
    float tickInterval;
    const char* strings[8];
};

struct Setting
{
    byte reserved[0x6c];
    int value;
};

extern "C" Setting* g_TestPayload_141875678;
}

// @decomp va=0x140353e70 symbol=ServerInfo_Write_140353E70 status=cleaned name=SVC_ServerInfo::WriteToBuffer subsys=network
extern "C" DECOMP_NOINLINE bool ServerInfo_Write_140353E70(ServerInfo* msg, Writer* writer)
{
    WriteSigned_14046D090(writer, msg->protocol, 16);
    WriteSigned_14046D090(writer, msg->serverCount, 32);
    WriteFirstFlag(writer, msg->dedicated);
    WriteFlag(writer, false);
    WriteFlag(writer, false);
    WriteSigned_14046D090(writer, msg->gameType, 16);
    WriteSigned_14046D090(writer, msg->checksum, 32);
    WriteCheckedBits_1401F9620(writer, msg->maxClasses, 16);
    WriteCheckedBits_1401F9620(writer, msg->playerSlot, 8);
    WriteCheckedBits_1401F9620(writer, msg->maxClients, 8);
    float interval = msg->tickInterval;
    WriteBits_14046D130(writer, &interval, 32);
    WriteSigned_14046D090(writer, msg->platform, 8);
    WriteString_14046DE30(writer, msg->strings[0]);
    WriteString_14046DE30(writer, msg->strings[1]);
    WriteString_14046DE30(writer, msg->strings[2]);
    WriteString_14046DE30(writer, msg->strings[3]);
    WriteString_14046DE30(writer, msg->strings[4]);
    WriteString_14046DE30(writer, msg->strings[5]);
    WriteString_14046DE30(writer, msg->strings[6]);
    WriteString_14046DE30(writer, msg->strings[7]);

    if (g_TestPayload_141875678->value)
    {
        WriteCheckedBits_1401F9620(writer, 1, 8);
        for (int i = 0; i < 64000; ++i)
            WriteSigned_14046D090(writer, i, 32);
    }
    else
        WriteCheckedBits_1401F9620(writer, 0, 8);
    return !writer->overflow;
}
} // namespace src_m5

// --- Merged from zqsl_speech.cpp ---
namespace src_m6 {
namespace
{
struct ConVar { byte pad[0x6c]; int value; };
struct State
{
    byte reserved[0x58];
    char chat[256];
    int id;
    byte unused[0x18];
    unsigned duration;
    bool ready;
    byte tail[7];
};
struct Entry { int id; byte pad[0x574]; };
struct Response { byte pad[8]; int status; byte rest[20]; byte* data; };
struct Request { void* reserved; Response* response; };
struct Engine
{
    struct Table
    {
        byte pad[0xa18];
        void (*Label)(Engine*, const char*, int, int, char*, int, void*);
    }* table;
};
struct Field
{
    const char* name;
    int type;
    unsigned count;
    union { Field** list; const char* text; };
    Field* next;
};
struct Root { int type; unsigned count; Field* first; };
struct Pool
{
    void* allocate;
    void (*release)(Pool*, Root*);
};
extern "C" {
extern Pool g_Pool_14171C180;
extern State g_States_141873228[];
extern Entry g_Entries_14C064494[];
extern Request g_Requests_14C113490[];
extern ConVar* g_Limit_141873878;
extern ConVar* g_Report_1418739B8;
extern ConVar* g_Record_141873A58;
extern Engine* g_Engine_14D415040;
extern void* g_Lock_141873828;
extern bool g_Pending_14187321B;
extern unsigned g_AudioMS_141873210;
extern byte g_Active_14187321A;
extern const char* g_Platform_141302DD0;
__declspec(dllimport) void AcquireSRWLockExclusive(void*);
__declspec(dllimport) void ReleaseSRWLockExclusive(void*);
void SendStat_140234980(const char*, ...);
void Finish_14033BE40(State*);
void FreeValue_140444890(Root*, Pool*);
int Compare_1411BE9F4(const char*, const char*);
void Append_14034F5B0(char*, size_t, const char*, ...);
Root* ParseDocument(const char*, byte*, int, unsigned**);
}

static DECOMP_NOINLINE Root* ReadManifest_140446F20(const char* name, byte* data, int type, void*, unsigned** indices)
{
    return ParseDocument(name, data, type, indices);
}

static FORCEINLINE Field* Find(Field* f, const char* name)
{
    for (; f; f = f->next)
        if (!Compare_1411BE9F4(f->name, name))
            break;
    return f;
}
}

extern "C" __declspec(dllexport) Root* ParseSpeechDocument(const char* name, byte* data, int type, unsigned** indices)
{
    return ReadManifest_140446F20(name, data, type, nullptr, indices);
}

// @decomp va=0x14033bfb0 symbol=SpeechToText_ResponseParser_14033BFB0 status=cleaned name=SpeechToText_ResponseParser subsys=network
extern "C" DECOMP_NOINLINE bool SpeechToText_ResponseParser_14033BFB0(Request* request, unsigned slot)
{
    AcquireSRWLockExclusive(&g_Lock_141873828);
    State& state = g_States_141873228[slot];
    int id = state.id;
    unsigned index = _mm_cvtsi128_si32(_mm_cvtsi32_si128((u16)id));
    Request* expected;
    if (index > 512)
        expected = nullptr;
    else if (g_Entries_14C064494[index].id != id)
        expected = nullptr;
    else
        expected = &g_Requests_14C113490[index];
    if (expected != request)
        return true;

    bool success = false, spoken = false;
    if (request->response->status != 200)
    {
        if (g_Active_14187321A < g_Limit_141873878->value && g_Report_1418739B8->value)
        {
            SendStat_140234980("speechtotext.stats_highres.%s.errors.%i:1|c\n", g_Platform_141302DD0, request->response->status);
            ++g_Active_14187321A;
            g_Pending_14187321B = true;
        }
    }
    else
    {
        Root* root = ReadManifest_140446F20("speechToTextParser", request->response->data, 4, nullptr, nullptr);
        if (root)
        {
            success = true;
            Field* results = root->type == 8 ? Find(root->first, "results") : nullptr;
            if (results && results->type == 0x1008 && results->count > 0)
            {
                for (size_t i = 0; i < results->count; ++i)
                {
                    Field* alternatives = Find(results->list[i], "alternatives");
                    if (!alternatives || alternatives->type != 0x1008 || alternatives->count <= 0)
                        continue;
                    Field* text = Find(alternatives->list[0], "transcript");
                    if (!text || text->type != 2)
                        continue;
                    if (!spoken)
                    {
                        char label[32];
                        g_Engine_14D415040->table->Label(g_Engine_14D415040, "#HUD_CHAT_VOIP", 0, 0, label, sizeof(label), nullptr);
                        Append_14034F5B0(state.chat, sizeof(state.chat), "%s ", label);
                        spoken = true;
                    }
                    Append_14034F5B0(state.chat, sizeof(state.chat), "%s", text->text);
                }
            }
            FreeValue_140444890(root, &g_Pool_14171C180);
            g_Pool_14171C180.release(&g_Pool_14171C180, root);
            if (g_Record_141873A58->value)
            {
                g_AudioMS_141873210 += state.duration;
                g_Pending_14187321B = true;
            }
        }
        else if (g_Active_14187321A < g_Limit_141873878->value && g_Report_1418739B8->value)
        {
            SendStat_140234980("speechtotext.stats_highres.%s.errors.parse:1|c\n", g_Platform_141302DD0);
            ++g_Active_14187321A;
            g_Pending_14187321B = true;
        }
    }
    if (spoken)
        state.ready = true;
    else
        Finish_14033BE40(&state);
    ReleaseSRWLockExclusive(&g_Lock_141873828);
    return success;
}
} // namespace src_m6

// --- Merged from zqsl_tree72.cpp ---
namespace src_m7 {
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

extern "C" bool LessShort_140269030(const void*, const void*);
struct Node
{
    u16 left, right, parent, color;
    int id;
    bool (*less)(const void*, const void*);
    void* memory;
    s64 capacity, grow;
    u32 rootAndCount, indices;
    void* elements;
    u64 reserved;
};
static FORCEINLINE Node* NodePointer(Node& node)
{
    return reinterpret_cast<Node*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(&node))));
}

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

// @decomp va=0x1402ce360 symbol=AllocateTreeRecord_1402CE360 status=cleaned name=AllocateTreeRecord subsys=network
extern "C" DECOMP_NOINLINE u16 AllocateTreeRecord_1402CE360(Tree* tree)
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
    node.less = LessShort_140269030;
    NodePointer(node)->memory = 0;
    node.capacity = 0;
    NodePointer(node)->grow = 0;
    node.elements = static_cast<volatile Node&>(node).memory;
    node.rootAndCount = 0xffff;
    node.indices = ~0u;
    tree->nodes = tree->memory;
    return index;
}
} // namespace src_m7
