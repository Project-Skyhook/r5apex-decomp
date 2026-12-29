// @decomp-flags /d2SSAOptimizer-
// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"

// --- Merged from zqec_free75.cpp ---
namespace src_m0 {
struct Segment
{
    char* base;
    size_t size;
    Segment* next;
    unsigned flags;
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
    Chunk* top;
    size_t trim;
    size_t checks, magic;
    Chunk* bins[66];
    Chunk* trees[32];
    size_t footprint;
    size_t peak;
    unsigned flags;
    char padding[4];
    char lock[24];
    Segment segment;
};
extern "C" __declspec(noreturn) void Fatal_1411BEAF0();

extern "C" size_t g_Magic_167F4F510;
static FORCEINLINE Chunk* Offset(Chunk* p, size_t bytes)
{
    return reinterpret_cast<Chunk*>(reinterpret_cast<char*>(p) + bytes);
}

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
extern "C" __declspec(noinline) int FreeMapping_1404662A0(Heap*, char* base, size_t size)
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

extern "C" size_t g_PageSize_167F4F518;
extern "C" int Init_1404696E0();
extern "C" void Enter_1401E2FB0(void*);
extern "C" void Leave_1401E30A0(void*);
extern "C" size_t ReleaseSegments_14046A5F0(Heap*);
extern "C" int Trim_14046A980(Heap*);

static FORCEINLINE void Unlink(Heap* heap, Chunk* old, size_t oldSize)
{
    if ((oldSize >> 3) < 32)
    {
        unsigned index = unsigned(oldSize >> 3);
        Chunk* first = old->next;
        Chunk* last = old->prev;
        if (first == last)
            heap->smallMap &= ~(1u << index);
        else
        {
            Chunk* header = reinterpret_cast<Chunk*>(&heap->bins[index << 1]);
            if ((first == header || first >= heap->least) && (last == header || last >= heap->least))
            {
                first->prev = last;
                last->next = first;
            }
            else
                Fatal_1411BEAF0();
        }
    }
    else
    {
        // Unlink the neighboring chunk from its size class.
        Chunk* parent = old->parent;
        Chunk* replacement = old->prev;
        if (replacement != old)
        {
            Chunk* next = old->next;
            if (next < heap->least)
                Fatal_1411BEAF0();
            next->prev = replacement;
            replacement->next = next;
        }
        else
        {
            Chunk** link;
            if ((replacement = *(link = &old->child[1])) || (replacement = *(link = &old->child[0])))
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
            Chunk** root = &heap->trees[old->index];
            if (old == *root)
            {
                *root = replacement;
                if (!replacement)
                    heap->treeMap &= ~(1u << old->index);
            }
            else if (parent >= heap->least)
            {
                if (parent->child[0] == old)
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
                    if (Chunk* left = old->child[0])
                    {
                        if (left < heap->least)
                            Fatal_1411BEAF0();
                        replacement->child[0] = left;
                        left->parent = replacement;
                    }
                    if (Chunk* right = old->child[1])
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
}

static FORCEINLINE void FreeBlock(void* memory)
{
    if (!memory)
        return;
    Chunk* p = reinterpret_cast<Chunk*>(static_cast<char*>(memory) - 16);
    // The chunk footer identifies the heap that owns this allocation.
    Heap* heap = reinterpret_cast<Heap*>(Offset(p, p->head & ~size_t(7))->prevSize ^ g_Magic_167F4F510);
    if (heap->magic != g_Magic_167F4F510)
        Fatal_1411BEAF0();
    if ((!g_PageSize_167F4F518 && Init_1404696E0()) || (heap->flags & 2))
        Enter_1401E2FB0(heap->lock);

    if (p < heap->least || !(p->head & 2))
        goto bad;
    {
        size_t size = p->head & ~size_t(7);
        Chunk* next = Offset(p, size);
        // Merge adjacent free chunks before updating the bins.
        if (!(p->head & 1))
        {
            size_t prevSize = p->prevSize;
            if (prevSize & 1)
            {
                prevSize &= ~size_t(1);
                size += prevSize + 32;
                if (!size || !FreeMapping_1404662A0(heap, reinterpret_cast<char*>(p) - prevSize, size))
                    heap->footprint -= size;
                goto done;
            }
            p = Offset(p, -prevSize);
            size += prevSize;
            if (p < heap->least)
                goto bad;
            if (p != heap->victim)
                Unlink(heap, p, prevSize);
            else if ((next->head & 3) == 3)
            {
                heap->victimSize = size;
                next->head &= ~size_t(1);
                p->head = size | 1;
                size_t start = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<intptr_t>(p)));
                reinterpret_cast<Chunk*>(start + size)->prevSize = size;
                goto done;
            }
        }
        if (p >= next || !(next->head & 1))
            goto bad;
        if (!(next->head & 2))
        {
            if (next == heap->top)
            {
                size_t total = heap->topSize += size;
                heap->top = p;
                p->head = total | 1;
                if (p == heap->victim)
                {
                    heap->victim = nullptr;
                    heap->victimSize = 0;
                }
                if (total > heap->trim)
                    Trim_14046A980(heap);
                goto done;
            }
            if (next == heap->victim)
            {
                size_t total = heap->victimSize += size;
                heap->victim = p;
                p->head = total | 1;
                Offset(p, total)->prevSize = total;
                goto done;
            }
            size_t nextSize = next->head & ~size_t(7);
            size += nextSize;
            Unlink(heap, next, nextSize);
            p->head = size | 1;
            Offset(p, size)->prevSize = size;
            if (p == heap->victim)
            {
                heap->victimSize = size;
                goto done;
            }
        }
        else
        {
            next->head &= ~size_t(1);
            p->head = size | 1;
            Offset(p, size)->prevSize = size;
        }
        if ((size >> 3) < 32)
        {
            unsigned index = unsigned(size >> 3);
            Chunk* header = reinterpret_cast<Chunk*>(&heap->bins[index << 1]);
            Chunk* first = header;
            if (!(heap->smallMap & (1u << index)))
                heap->smallMap |= 1u << index;
            else
            {
                first = header->next;
                if (first >= heap->least)
                    goto insert;
                Fatal_1411BEAF0();
            }
        insert:
            header->next = p;
            first->prev = p;
            p->next = first;
            p->prev = header;
        }
        else
        {
            unsigned bin;
            size_t scaled = size >> 8;
            if (!scaled)
                bin = 0;
            else if (scaled > 65535)
                bin = 31;
            else
            {
                unsigned long bit;
                _BitScanReverse(&bit, unsigned(scaled));
                bin = 2 * bit + ((size >> (bit + 7)) & 1);
            }
            Chunk** root = &heap->trees[bin];
            p->index = bin;
            p->child[0] = p->child[1] = nullptr;
            Chunk* parent;
            Chunk* first;
            Chunk* last;
            if (!(heap->treeMap & (1u << bin)))
            {
                heap->treeMap |= 1u << bin;
                *root = p;
                parent = reinterpret_cast<Chunk*>(root);
                first = last = p;
            }
            else
            {
                Chunk* node = *root;
                size_t bits = size << (bin == 31 ? 0 : size_t(63) - ((bin >> 1) + 6));
                while ((node->head & ~size_t(7)) != size)
                {
                    parent = node;
                    Chunk** child = &node->child[bits >> 63];
                    bits <<= 1;
                    node = *child;
                    if (!node)
                    {
                        if (child < heap->least)
                            Fatal_1411BEAF0();
                        *child = p;
                        last = first = p;
                        goto linked;
                    }
                }
                first = node->next;
                if (node < heap->least || first < heap->least)
                    Fatal_1411BEAF0();
                node->next = first->prev = p;
                last = node;
                parent = nullptr;
            }
        linked:
            p->parent = parent;
            p->prev = last;
            p->next = first;
            if (!--heap->checks)
                ReleaseSegments_14046A5F0(heap);
        }

    }
done:
    if (heap->flags & 2)
        Leave_1401E30A0(heap->lock);
    return;
bad:
    Fatal_1411BEAF0();
}

// @decomp va=0x14046b8b0 symbol=FreeBlock_14046B8B0 status=cleaned name=sub_14046b8b0 subsys=engine_core
extern "C" void FreeBlock_14046B8B0(void* memory)
{
    FreeBlock(memory);
}

// @decomp va=0x14046c4c0 symbol=SpaceFree_14046C4C0 status=cleaned name=sub_14046c4c0 subsys=engine_core
extern "C" void SpaceFree_14046C4C0(Heap*, void* memory)
{
    FreeBlock(memory);
}
} // namespace src_m0

// --- Merged from zqec_string42.cpp ---
namespace src_m1 {
namespace
{
struct Stream { char* cursor; char* output; const char* start; };
struct Reader { byte pad[48]; int error; size_t offset; };
struct Document;
struct Local
{
    Stream copy;
    Stream& original;
    ~Local() { original = copy; }
};
}
extern "C" const char g_escape_1413252B0[256];
extern "C" bool PushString_1401F30C0(Document*, char*, unsigned);

static DECOMP_NOINLINE void Encode_1401F3300(Stream& stream, unsigned code)
{
    if (code <= 0x7f)
        *stream.output++ = char(code);
    else
    {
        if (code <= 0x7ff)
            *stream.output++ = char(0xc0 | (code >> 6));
        else
        {
            if (code <= 0xffff)
                *stream.output++ = char(0xe0 | (code >> 12));
            else
            {
                *stream.output++ = char(0xf0 | (code >> 18));
                *stream.output++ = char(0x80 | ((code >> 12) & 63));
            }
            *stream.output++ = char(0x80 | ((code >> 6) & 63));
        }
        *stream.output++ = char(0x80 | (code & 63));
    }
}

static FORCEINLINE void Error(Reader* reader, int code, size_t offset)
{
    reader->error = code;
    reader->offset = offset;
}

static FORCEINLINE unsigned Hex(Reader* reader, Stream& stream, size_t offset, unsigned& code)
{
    int error;
    code = 0;
    for (int i = 0; i < 4; ++i)
    {
        char c = *stream.cursor;
        code <<= 4;
        code += c;
        if (c >= '0' && c <= '9')
            code -= '0';
        else if (c >= 'A' && c <= 'F')
            code -= 'A' - 10;
        else if (c >= 'a' && c <= 'f')
            code -= 'a' - 10;
        else
        {
            reader->error = 8;
            reader->offset = offset;
            code = 0;
            error = reader->error;
            return error;
        }
        ++stream.cursor;
    }
    error = reader->error;
    return error;
}

static FORCEINLINE void ParseContents(Reader* reader, Stream& stream)
{
    for (;;)
    {
        char c = *stream.cursor;
        if (c == '\\')
        {
            size_t offset = stream.cursor - stream.start;
            char escape = stream.cursor[1];
            ++stream.cursor;
            char escaped = g_escape_1413252B0[(unsigned char)escape];
            if (escaped)
            {
                ++stream.cursor;
                *stream.output++ = escaped;
            }
            else if (escape == 'u')
            {
                ++stream.cursor;
                unsigned code;
                int err = Hex(reader, stream, offset, code);
                _ReadBarrier();
                if (err)
                    return;
                if (code >= 0xd800 && code <= 0xdbff)
                {
                    if (*stream.cursor != '\\' || *++stream.cursor != 'u')
                        return Error(reader, 9, offset);
                    ++stream.cursor;
                    unsigned low;
                    err = Hex(reader, stream, offset, low);
                    _ReadBarrier();
                    if (err)
                        return;
                    if (low < 0xdc00 || low > 0xdfff)
                        return Error(reader, 9, offset);
                    code = 0x10000 + (((code - 0xd800) << 10) | (low - 0xdc00));
                }
                Encode_1401F3300(stream, code);
            }
            else
                return Error(reader, 10, offset);
        }
        else if (c == '"')
        {
            ++stream.cursor;
            *stream.output++ = 0;
            return;
        }
        else if ((unsigned char)c < 0x20)
        {
            if (!c)
                return Error(reader, 11, stream.cursor - stream.start);
            return Error(reader, 10, stream.cursor - stream.start);
        }
        else
        {
            ++stream.cursor;
            *stream.output++ = c;
        }
    }
}

// @decomp va=0x1401f20f0 symbol=ParseString_1401F20F0 status=cleaned name=sub_1401f20f0 subsys=engine_core
extern "C" void ParseString_1401F20F0(Reader* reader, Stream* src, Document* doc, bool key)
{
    Local local = {*src, *src};
    Stream& stream = local.copy;
    ++stream.cursor;
    char* first = stream.output = stream.cursor;
    ParseContents(reader, stream);
    if (reader->error)
        return;
    unsigned length = unsigned(stream.output - first) - 1;
    if (!(key ? PushString_1401F30C0(doc, first, length) : PushString_1401F30C0(doc, first, length)))
        Error(reader, 16, stream.cursor - stream.start);
}
} // namespace src_m1
