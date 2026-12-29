// @decomp-flags /d2SSAOptimizer-
// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace
{
extern "C" {
extern bool g_Loaded_14C198A98;
extern bool g_EnforceManifest_141718563;
extern byte g_Compressed_167140C30[];
extern u64 g_Size_14C198A90;

int Format_14047CBE0(char*, size_t, const char*, ...);
char* FormatString_256_14029A4D0(char*, const char*, ...);

void Error_140464C60(const char*, ...);
}
FORCEINLINE void FormatVersion(char* dest, u64 version)
{
    dest[0] = 0;
    if (!version)
        Format_14047CBE0(dest, 128, "INVALID-%d", int(version));
    else if (version <= 0xffff)
        Format_14047CBE0(dest, 128, "LEGACY-%d", int(version));
    else
        Format_14047CBE0(dest, 128, "DG-%016llX", version);
}
}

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
    if (pos + 1 <= b->offset || pos + 1 > b->offset + b->capacity)
        b->getOverflow(b, -1);
}

extern "C" ptrdiff_t PeekLineLength_14047E0E0(Buffer*);

static FORCEINLINE void Get(Buffer* b, void* output, ptrdiff_t size)
{
    if (size > 0 && CheckGet(b, size))
    {
        memcpy(output, b->data + (b->get - b->offset), size);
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
        Get(b, output, n - 1);
        output[n - 1] = 0;
    }
    else
    {
        Get(b, output, capacity - 1);
        output[capacity - 1] = 0;
        Skip(b, n, capacity);
    }
}

struct Field
{
    const char* name;
    int type;
    size_t offset;
    s64 count;
    size_t stride;
    size_t definition;
};

struct Definition
{
    const char* name;
    size_t base, size;
    Field* fields;
    size_t capacity;
    size_t count;
};

struct Entry
{
    Field* field;
    size_t offset;
    size_t index;
    size_t flags;
};

struct Key { size_t offset, index; };
struct Node
{
    size_t left, right, parent, color;
    Key key;
};
struct Tree
{
    bool (*less)(const Key&, const Key&);
    Node* nodes;
    size_t capacity, grow, root, count;
};
struct Schema
{
    Field fields[2000];
    size_t fieldCount;
    byte pad17708[0x20710 - 0x17708];
    unsigned scriptVersion;
    u64 version;
    size_t dataSize;
    byte pad20728[0x22530 - 0x20728];
    Definition definitions[40];
    size_t definitionCount;
    Entry entries[16000];
    size_t count;
    byte pad9fcc0[0xa26c0 - 0x9fcc0];
    byte names[0xa2f80 - 0xa26c0];
    Tree offsets;
};
static_assert(offsetof(Schema, offsets) == 0xa2f80, "Schema layout");
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};

extern "C" {
extern Schema g_Schema_1634F4630;
extern Allocator* g_Allocator_14D40B538;
Allocator* CreateGlobalMemAlloc_140462930();
void ClearOffsets_1403629A0(Tree*);
void ClearNames_140362D00(void*);
void PurgeTree_140362EA0(void*);
bool NoGet_1401F9930(Buffer*, ptrdiff_t);
bool PutOverflow_14047F000(Buffer*, ptrdiff_t);
bool EatComment_14047DD40(Buffer*);
bool ParseLine_14035E960(char*, Schema*, Buffer*, Definition*, size_t*, size_t*);
bool BuildIndexes_14035E6B0(Schema*, Definition*, size_t, Field**, size_t, size_t);
Node* TreeLinks_1403631E0(Tree*, size_t);
size_t AllocateNode_140363030(Tree*);
void Tree_InsertRebalance_1403633B0(Tree*, size_t);
}

static FORCEINLINE void InsertOffset(Tree* tree, const Key& key)
{
    size_t current = tree->root;
    size_t parent = size_t(-1);
    bool left = false;
    while (current != size_t(-1))
    {
        parent = current;
        bool less = tree->less(key, tree->nodes[current].key);
        auto links = TreeLinks_1403631E0(tree, current);
        if (less)
        {
            current = links->left;
            left = true;
        }
        else
        {
            current = links->right;
            left = false;
        }
    }
    size_t index = AllocateNode_140363030(tree);
    auto& node = tree->nodes[index];
    node.parent = parent;
    node.left = node.right = size_t(-1);
    node.color = 0;
    if (parent == size_t(-1))
        tree->root = index;
    else if (left)
        tree->nodes[parent].left = index;
    else
        tree->nodes[parent].right = index;
    Tree_InsertRebalance_1403633B0(tree, index);
    ++tree->count;
    tree->nodes[index].key = key;
}

struct TextBuffer : Buffer
{
    ~TextBuffer()
    {
        if (grow >= 0 && data)
        {
            auto alloc = g_Allocator_14D40B538;
            if (!alloc)
                g_Allocator_14D40B538 = alloc = CreateGlobalMemAlloc_140462930();
            alloc->Free(data);
        }
    }
};

extern "C" {
static DECOMP_NOINLINE bool Parse_14035F1B0(char* source, size_t size, void*, Schema* schema, u64 version)
{
    memset(schema, 0, offsetof(Schema, pad9fcc0));
    ClearOffsets_1403629A0(&schema->offsets);
    auto root = schema->definitions;
    root->name = "";
    root->base = 0;
    schema->definitionCount = 1;
    ClearNames_140362D00(schema->names);
    PurgeTree_140362EA0(schema->names);
    Field fields[180];
    root->fields = fields;
    root->capacity = 180;
    schema->version = version;
    {
        TextBuffer buffer;
        buffer.data = reinterpret_cast<byte*>(source);
        buffer.capacity = size;
        buffer.grow = -1;
        buffer.get = 0;
        buffer.put = buffer.maxPut = size;
        buffer.error = 0;
        buffer.flags = 9;
        buffer.tabs = 0;
        buffer.offset = 0;
        buffer.getOverflow = NoGet_1401F9930;
        buffer.putOverflow = PutOverflow_14047F000;
        buffer.swap = buffer.bigEndian = 0;
        size_t position = 0, depth = 0;
        while (buffer.maxPut != buffer.get)
        {
            if ((buffer.flags & 1) && !buffer.error)
            {
                while (CheckGet(&buffer, 1))
                {
                    byte c = buffer.data[buffer.get - buffer.offset];
                    if ((c < 9 || c > 13) && c != ' ')
                        break;
                    ++buffer.get;
                }
            }
            if (buffer.maxPut == buffer.get)
                break;
            if (EatComment_14047DD40(&buffer))
                continue;
            if (buffer.maxPut == buffer.get)
                break;
            if (buffer.error)
            {
                Error_140464C60("Read buffer has gone invalid before buffer.GetLine()");
                return false;
            }
            char line[128];
            GetLine(&buffer, line, sizeof(line));
            if (buffer.error)
            {
                Error_140464C60("Read buffer has gone invalid inside of buffer.GetLine()");
                return false;
            }
            if (!*line)
                break;
            if (!ParseLine_14035E960(line, schema, &buffer, root, &position, &depth))
                return false;
        }
    }

    size_t count = root->count;
    if (schema->fieldCount + count > 2000)
        Error_140464C60("Hit PDATA_MAX_ITEMS_DEFS limit of %llu items.", size_t(2000));
    root->fields = schema->fields + schema->fieldCount;
    schema->fieldCount += count;
    root->capacity = count;
    memcpy(root->fields, fields, sizeof(Field) * count);
    schema->dataSize = root->size;
    if (root->size > 0x18000)
    {
        Error_140464C60("Datadef requires %llu bytes, max allowed by code is only %llu.\n", root->size, size_t(0x18000));
        return false;
    }
    Field* path[20];
    if (!BuildIndexes_14035E6B0(schema, root, 0, path, 0, 20))
    {
        Error_140464C60("Problem building datadef indexes.\n");
        return false;
    }
    for (size_t i = 0; i < schema->count; ++i)
        InsertOffset(&schema->offsets, {schema->entries[i].offset, i});
    if (!schema->scriptVersion)
    {
        if (schema->version > 0xffff)
        {
            Error_140464C60("No $SCRIPT_VERSION specified (in non-legacy pdef).");
            return false;
        }
        schema->scriptVersion = unsigned(schema->version);
    }
    return true;
}
}
}

// Parse a definition supplied directly by the caller without decompressing it.
extern "C" DECOMP_NOINLINE __declspec(dllexport) bool ParseLoadedPersistenceSource(char* text, size_t length, Schema* schema, u64 version)
{
    return Parse_14035F1B0(text, length, nullptr, schema, version);
}

namespace
{
struct FileSystem
{
    struct Methods
    {
        void* reserved[14];
        bool (*Read)(FileSystem*, const char*, const char*, Buffer*, s64, s64, void*);
    }* table;
};

struct Source
{
    char* bytes;
    ptrdiff_t capacity, grow;
    int count;
};
extern "C" FileSystem* g_FS_14D40B390;
extern "C" void UtlVec1_AddMultipleToTail(Source*, int);

struct EntryValue
{
    const char* key;
    int type;
    unsigned count;
    const char** versions;
    EntryValue* next;
};
struct Root
{
    int type;
    int count;
    EntryValue* first;
};
struct ManifestPool
{
    void* (*allocate)(ManifestPool*, size_t, size_t);
    void (*release)(ManifestPool*, Root*);
};
struct Versions { u64* list; size_t capacity, grow; int count; };
struct ConVar { byte pad[108]; int enabled; };
extern "C"
{
void LoadLatestDefinition_140360420(Source*, u64*, char*);

void FreeValue_140444890(Root*, void*);
extern ManifestPool g_Pool_14171C180;
int Compare_1411C3A50(const char*, const char*);
bool ReadVersionString_14035D4A0(u64*, const char*);
void Grow_1401EE690(Versions*, int);
extern Versions g_Versions_163597640;
extern ConVar* g_Cache_141875998;
extern Source g_Source_1634F4600;
extern u64 g_SavedVersion_1634F44F8;
extern int g_Updated_1634F44F0;
extern void* g_Lock_163597600;
__declspec(dllimport) void AcquireSRWLockExclusive(void**);
__declspec(dllimport) void ReleaseSRWLockExclusive(void**);
int Compress_14114DD10(byte*, unsigned*, char*, int, int, int, int);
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

extern "C" DECOMP_NOINLINE __declspec(dllexport) Root* ReadManifestSource(const char* name, byte* data, int type, unsigned** indices)
{
    return ReadManifest_140446F20(name, data, type, nullptr, indices);
}

// @decomp va=0x1403606e0 symbol=LoadPersistence_1403606E0 status=cleaned name=LoadPersistence subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void LoadPersistence_1403606E0()
{
    Source data;
    u64 current;
    union { u64 version; unsigned size; };
    version = 0;
    data.bytes = nullptr;
    data.capacity = 0;
    data.grow = 0;
    data.count = 0;
    char filename[260];
    filename[0] = 0;
    LoadLatestDefinition_140360420(&data, &version, filename);
    current = version;
    if (!Parse_14035F1B0(data.bytes, data.count, nullptr, &g_Schema_1634F4630, current))
        Error_140464C60("Error parsing persistent data definition file: \"%s\"\n", "persistent_player_data.pdef");
    // Version formatting starts after the manifest buffer has been released.
    union { Buffer buffer; char label[128]; };
    {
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
        buffer.putOverflow = PutOverflow_14047F000;
        buffer.swap = buffer.bigEndian = 0;

        FileSystem* fs = g_FS_14D40B390 + 1;
        if (!fs->table->Read(fs, "cfg/server/persistent_player_data_manifest.rson", nullptr, &buffer, 0, 0, nullptr))
            Error_140464C60("Could not load file 'cfg/server/persistent_player_data_manifest.rson'.\n");
        const char invalid[] = "Contents of persistent_player_data_manifest.rson should be an RSON object, with a single 'blessed_pdef_versions' key pointing at an array of strings.\n";
        const char* manifest = "persistent_player_data_manifest.rson";
        Root* root = ReadManifest_140446F20(manifest, buffer.data, 8, nullptr, nullptr);
        if (!root || root->type != 8)
            Error_140464C60(invalid);
        for (EntryValue* entry = root->first; entry; entry = entry->next)
        {
            const char* key = entry->key;
            if (!Compare_1411C3A50(key, "enforce_manifest") && entry->type == 16)
                g_EnforceManifest_141718563 = entry->versions != nullptr;
            else if (!Compare_1411C3A50(key, "blessed_pdef_versions") && entry->type == 0x1002)
            {
                for (unsigned i = 0; i != entry->count; ++i)
                {
                    const char* const* item = &entry->versions[i];
                    version = 0;
                    const char* text = *item;
                    bool valid = ReadVersionString_14035D4A0(&version, text);
                    u64 value = version;
                    if (!valid || !value)
                        Error_140464C60("Bad version string '%s' in '%s'.", text, manifest);
                    int index = g_Versions_163597640.count;
                    Grow_1401EE690(&g_Versions_163597640, 1);
                    g_Versions_163597640.list[index] = value;
                }
            }
            else
                Error_140464C60(invalid);
        }
        FreeValue_140444890(root, &g_Pool_14171C180);
        g_Pool_14171C180.release(&g_Pool_14171C180, root);
        if (buffer.grow >= 0 && buffer.data)
            Memory()->Free(buffer.data);
    }
    const Versions& values = g_Versions_163597640;
    if (!values.count || values.list[values.count - 1] != current)
    {
        char message[256];
        FormatVersion(label, current);
        FormatString_256_14029A4D0(message, "PDef version %s is not last item in 'blessed_pdef_versions' in persistent_player_data_manifest.rson. %s\n", label, "(this is always an error in non-DEV build.)\n");
        if (g_EnforceManifest_141718563)
            Error_140464C60("%s", message);
    }
    size = 0x28000;
    int result = Compress_14114DD10(g_Compressed_167140C30, &size, data.bytes, data.count, 1, 0, 0);
    if (result < 0)
        Error_140464C60("BZ2 error %d compressing pdef source from \"%s\".\n", result, "persistent_player_data.pdef");
    g_Size_14C198A90 = size;
    g_Loaded_14C198A98 = true;
    if (current > 65535 && g_Cache_141875998->enabled)
    {
        AcquireSRWLockExclusive(&g_Lock_163597600);
        int n = data.count;
        char* p = data.bytes;
        Source& saved = g_Source_1634F4600;
        saved.count = 0;
        if (n)
        {
            UtlVec1_AddMultipleToTail(&saved, n);
            ptrdiff_t tail = saved.count - n;
            if (tail > 0 && n > 0)
                memmove(saved.bytes + n, saved.bytes, tail);
            if (n > 0)
            {
                ptrdiff_t i = 0;
                do { saved.bytes[i] = p[i]; } while (++i < n);
            }
        }
        g_SavedVersion_1634F44F8 = current;
        g_Updated_1634F44F0 = 1;
        ReleaseSRWLockExclusive(&g_Lock_163597600);
    }
    data.count = 0;
    if (data.grow >= 0)
    {
        if (data.bytes)
        {
            Memory()->Free(data.bytes);
            data.bytes = nullptr;
        }
        data.capacity = 0;
    }
    if (data.grow >= 0 && data.bytes)
        Memory()->Free(data.bytes);
}
