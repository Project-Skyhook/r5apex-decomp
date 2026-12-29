// @decomp-ltcg
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace
{
extern "C" {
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

}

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

struct FileSystem
{
    struct Methods
    {
        void* reserved[14];
        bool (*Read)(FileSystem*, const char*, const char*, Buffer*, s64, s64, void*);
    }* table;
};

extern "C" FileSystem* g_FS_14D40B390;
struct EntryValue
{
    const char* key;
    int type;
    unsigned count;
    const char* name;
    EntryValue* next;
};
struct Root
{
    int type;
    unsigned count;
    union { EntryValue* first; EntryValue** entries; };
};
struct ManifestPool
{
    void* (*allocate)(ManifestPool*, size_t, size_t);
    void (*release)(ManifestPool*, Root*);
};
struct BankList
{
    char names[16][64];
    unsigned count;
};
extern "C" {
extern Allocator* g_Allocator_14D40B538;
Allocator* CreateGlobalMemAlloc_140462930();
bool NoGet_1401F9930(Buffer*, ptrdiff_t);
bool PutOverflow_14047F000(Buffer*, ptrdiff_t);
void FreeValue_140444890(Root*, void*);
extern ManifestPool g_Pool_14171C180;
void Error_140464C60(const char*, ...);
void Copy_1401F9C10(char*, const char*, size_t);
}
struct Token
{
    u32 offset;
    byte reserved[10];
    short type;
    byte payload[8];
};
struct Tokenizer
{
    Token* next;
    const char* name;
    byte* data;
    unsigned pos, strings, errors;
};
struct Document
{
    const char* name;
    byte* data;
    Token* tokens;
    unsigned index, count;
    ManifestPool* pool;
};
struct SystemInfo
{
    unsigned architecture, pageSize;
    byte details[40];
};
struct Span
{
    void* base;
    size_t reserved;
    byte flags, shift;
};
extern "C" {
extern size_t g_Page_167EDD928, g_Granularity_167ED8578;
extern void* g_MemoryFailure_167EDD920;
__declspec(dllimport) void GetSystemInfo(SystemInfo*);
__declspec(dllimport) void* VirtualAlloc(void*, size_t, unsigned, unsigned);
__declspec(dllimport) int VirtualFree(void*, size_t, unsigned);
void CommitSpan_140466450(Span*, void*, size_t, int);
void Describe_1401DBD00(char*, const char*, ...);
void ReportFailure_14045EA30(size_t, const char*);
bool ScanToken_1404454D0(Tokenizer*);
bool ReadObject_140446130(Document*, unsigned, EntryValue**);
bool ReadArray_140446580(Document*, unsigned, Root*);
bool ReadValue_140446C90(Document*, Root*);

static DECOMP_NOINLINE Root* ReadManifest_140446F20(const char* name, byte* data, int type, void*, unsigned** indices)
{
    // Parse small manifests on the stack and commit pages as the token array grows.
    Token local[0x1555];
    Token* begin = local;
    Token* end = local + 0x1555;
    Tokenizer stream = { local, name, data };
    Span span = {};
    size_t used = 0;
    while (ScanToken_1404454D0(&stream) || stream.next->type)
    {
        if (++stream.next != end)
            continue;
        if (begin == local)
        {
            if (!g_Page_167EDD928)
            {
                SystemInfo info;
                GetSystemInfo(&info);
                g_Page_167EDD928 = info.pageSize;
            }
            const size_t page = g_Granularity_167ED8578 = g_Page_167EDD928;
            span.reserved = (0x60000000u + page - 1) & ~(page - 1);
            span.base = VirtualAlloc(nullptr, span.reserved, 0x2000, 4);
            if (!span.base)
            {
                char message[512];
                Describe_1401DBD00(message, "%s failed for size %zu, type %u.", "Sys_VirtualSpan_Create", span.reserved, 0);
                if (!g_MemoryFailure_167EDD920)
                    ReportFailure_14045EA30(span.reserved, message);
            }
            unsigned long shift;
            _BitScanReverse(&shift, unsigned(page) | 1);
            span.shift = static_cast<byte>(shift);
            begin = static_cast<Token*>(span.base);
            used = (sizeof(local) + page - 1) & ~(page - 1);
            CommitSpan_140466450(&span, begin, used, 0);
            memmove(begin, local, sizeof(local));
            stream.next = begin + 0x1555;
        }
        if (size_t(stream.next - begin + 1) > used / sizeof(Token))
        {
            const size_t mask = g_Granularity_167ED8578 - 1;
            size_t required = (size_t(stream.next - begin + 1) * sizeof(Token) + mask) & ~mask;
            if (required > used)
                CommitSpan_140466450(&span, reinterpret_cast<byte*>(begin) + used, required - used, 0);
            used = required;
        }
        end = begin + used / sizeof(Token);
    }

    Root* root = nullptr;
    if (!stream.errors && stream.next + 1 != begin)
    {
        Document doc = {name, data, begin, 0, unsigned(stream.next + 1 - begin), &g_Pool_14171C180};
        root = static_cast<Root*>(g_Pool_14171C180.allocate(&g_Pool_14171C180, 16, 8));
        bool ok;
        if (type == 8)
        {
            root->type = 8;
            root->count = 1;
            ok = ReadObject_140446130(&doc, 0, &root->first);
        }
        else if (type == 0x1004)
            ok = ReadArray_140446580(&doc, 0, root);
        else
            ok = ReadValue_140446C90(&doc, root);
        if (!ok)
        {
            if (root)
                g_Pool_14171C180.release(&g_Pool_14171C180, root);
            root = nullptr;
        }
        else if (indices)
        {
            unsigned* offsets = static_cast<unsigned*>(g_Pool_14171C180.allocate(&g_Pool_14171C180, stream.strings * 4ull, 4));
            unsigned n = 0;
            for (unsigned i = 0; i < doc.count; ++i)
                if (begin[i].type == '"' || begin[i].type > 255)
                    offsets[n++] = begin[i].offset;
            *indices = offsets;
        }
    }
    if (begin != local && span.base)
        VirtualFree(span.base, 0, 0x8000);
    return root;
}
}

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_Allocator_14D40B538;
}
}

extern "C" DECOMP_NOINLINE __declspec(dllexport) Root* ReadBankManifestSource(const char* name, byte* data, int type, unsigned** indices)
{
    return ReadManifest_140446F20(name, data, type, nullptr, indices);
}

extern "C" __declspec(dllexport) bool BankKeyEquals(const char* key, const char* name)
{
    return Compare_140466D30(key, name) == 0;
}

static FORCEINLINE unsigned ParseBankNames(BankList* self, Root* root)
{
    const char* error;
    if (root->type != 0x1008)
    {
        error = "Error loading Miles Bank list from 'scripts/audio/banks.rson': Data should be an array of objects.\n";
        goto failed;
    }
    if (root->count > 16)
    {
        Error_140464C60("Error loading Miles Bank list from 'scripts/audio/banks.rson': Too many banks -- code limit is %d.\n", 16);
        return 0;
    }
    for (unsigned i = 0; i < root->count; ++i)
    {
        bool found = false;
        for (EntryValue* entry = root->entries[i]; entry; entry = entry->next)
        {
            const char* key = entry->key;
            if (Compare_140466D30(key, "name"))
            {
                Error_140464C60("Error loading Miles Bank list from 'scripts/audio/banks.rson': Only valid key is 'name', not '%s'.\n", key);
                return 0;
            }
            if (found)
                goto invalid;
            if (entry->type != 2)
            {
                error = "Error loading Miles Bank list from 'scripts/audio/banks.rson': 'name' must be a single string.\n";
                goto failed;
            }
            Copy_1401F9C10(self->names[i], entry->name, 64);
            found = true;
        }
        if (!found)
        {
        invalid:
            error = "Error loading Miles Bank list from 'scripts/audio/banks.rson': Each bank must have exactly one name.\n";
            goto failed;
        }
    }
    return root->count;
failed:
    Error_140464C60(error);
    return 0;
}

// @decomp va=0x140bbfdf0 symbol=CSOM_InitializeBankList status=cleaned name=CSOM_InitializeBankList subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void CSOM_InitializeBankList(BankList* self)
{
    Buffer buffer;
    buffer.data = nullptr;
    buffer.capacity = 0;
    buffer.grow = 0;
    buffer.flags = 0;
    buffer.get = 0;
    buffer.put = 0;
    buffer.error = 0;
    buffer.tabs = 0;
    buffer.offset = 0;
    buffer.maxPut = 0;
    buffer.getOverflow = NoGet_1401F9930;
    static_cast<volatile Buffer*>(&buffer)->putOverflow = PutOverflow_14047F000;
    buffer.swap = buffer.bigEndian = 0;

    FileSystem* fs = g_FS_14D40B390 + 1;
    const char* path = "scripts/audio/banks.rson";
    if (!fs->table->Read(fs, path, nullptr, &buffer, 0, 0, nullptr))
    {
        Error_140464C60("Could not load file 'scripts/audio/banks.rson'.\n");
        self->count = 0;
    }
    else
    {
        Root* root = ReadManifest_140446F20(path, buffer.data, 0x1004, nullptr, nullptr);
        self->count = ParseBankNames(self, root);
        FreeValue_140444890(root, &g_Pool_14171C180);
        g_Pool_14171C180.release(&g_Pool_14171C180, root);

        buffer.get = 0;
        buffer.put = 0;
        buffer.offset = 0;
        buffer.maxPut = 0;
        buffer.error = 0;
        if (buffer.grow >= 0)
        {
            if (buffer.data)
            {
                Memory()->Free(buffer.data);
                buffer.data = nullptr;
            }
            buffer.capacity = 0;
        }
    }
    if (buffer.grow >= 0 && buffer.data)
        Memory()->Free(buffer.data);
}
