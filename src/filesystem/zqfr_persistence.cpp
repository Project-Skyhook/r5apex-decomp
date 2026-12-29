// Persistence: reads and parses a versioned persistence schema definition.
// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace
{
struct Reader
{
    void* table;
    bool overflow;
};
extern "C" {
extern byte g_ReaderTable_141353F18[];
extern bool g_Loaded_14C198A98;
extern u64 g_Version_163514D48;
extern int g_Count_163597658;
extern bool g_Changed_141718563;
extern u64 g_Entries_167110C28;
extern u64 g_Capacity_167110C20;
extern byte g_Compressed_167140C30[];
extern u64 g_Size_14C198A90;

int Format_14047CBE0(char*, size_t, const char*, ...);
char* FormatString_256_14029A4D0(char*, const char*, ...);
void ReadBits_14047A470(Reader*, void*, int);
int Decompress_14114DFC0(char*, unsigned*, byte*, unsigned, int, int);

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
    byte swapFlags;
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
struct Allocator { void** methods; };

extern "C" {
extern Schema g_Schema_1634F4630;
extern Allocator* g_Allocator_14D40B538;
Allocator* CreateGlobalMemAlloc();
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
                g_Allocator_14D40B538 = alloc = CreateGlobalMemAlloc();
            reinterpret_cast<void (*)(Allocator*, void*)>(alloc->methods[5])(alloc, data);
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
        buffer.swapFlags = 0;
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
extern "C" DECOMP_NOINLINE __declspec(dllexport) bool ParsePersistenceSource(char* text, size_t length, Schema* schema, u64 version)
{
    return Parse_14035F1B0(text, length, nullptr, schema, version);
}

// @decomp va=0x140360c90 symbol=ReadPersistenceDefinition_140360C90 status=cleaned name=ReadPersistenceDefinition subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool ReadPersistenceDefinition_140360C90(Reader* reader, size_t length, u64 version)
{
    reader->table = g_ReaderTable_141353F18;
    if (g_Loaded_14C198A98)
    {
        if (version == g_Version_163514D48)
            return true;
        char incoming[128], current[128], message[256];
        FormatVersion(incoming, version);
        FormatVersion(current, g_Version_163514D48);
        FormatString_256_14029A4D0(message, "loaded version %s doesn't match incoming version %s", current, incoming);
        g_Loaded_14C198A98 = false;
        g_Count_163597658 = 0;
        g_Changed_141718563 = true;
        g_Entries_167110C28 = 0;
        g_Capacity_167110C20 = 0;
    }
    char source[0x28000];
    if (length > sizeof(source))
        return false;
    ReadBits_14047A470(reader, g_Compressed_167140C30, int(length * 8));
    if (reader->overflow)
        return false;
    g_Size_14C198A90 = length;
    unsigned size = sizeof(source);
    int result = Decompress_14114DFC0(source, &size, g_Compressed_167140C30, unsigned(length), 1, 0);
    if (result < 0)
        Error_140464C60("BZ2 error %d decompressing pdef source from server.\n", result);
    if (!Parse_14035F1B0(source, size, nullptr, &g_Schema_1634F4630, version))
        Error_140464C60("Error parsing persistent data definition file received from server.\n");
    g_Loaded_14C198A98 = true;
    return true;
}
