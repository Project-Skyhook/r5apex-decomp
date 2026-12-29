#include "tier0/platform.h"
#include <intrin.h>

extern "C" char* TLS_FormatAppend_140437D00(const char* fmt, ...);
extern "C" void DumpFmt_14043BC70(void* ctx, const char* fmt, ...);

namespace RsonTreeUtils
{

struct IAllocator
{
    void* (*Alloc)(IAllocator* self, size_t size, size_t align);
    void (*Free)(IAllocator* self, void* ptr);
};

struct RsonStrHdr
{
    IAllocator* alloc;
    volatile long refCount;
    u32 len;
};

static __forceinline void RsonStrRelease(char* str)
{
    if (!str)
        return;
    RsonStrHdr* hdr = reinterpret_cast<RsonStrHdr*>(str - 0x10);
    if (_InterlockedExchangeAdd(&hdr->refCount, -1) == 1)
    {
        IAllocator* a = hdr->alloc;
        a->Free(a, hdr);
    }
}

struct RsonValue
{
    u32 type;
    u32 count;
    union {
        void* ptr;
        char* str;
        s64 i64;
        u64 u64v;
        double f64;
        struct RsonNode* node;
        RsonValue* values;
        struct RsonNode** nodes;
        char** strings;
    } data;
};

struct RsonNode
{
    char* key;
    RsonValue val;
    RsonNode* next;
};

// Releases the ref-counted key string of an RSON node and frees the node itself.
// @decomp va=0x1404453c0 symbol=RSON_FreeNode_1404453C0 status=cleaned name=RSON_FreeNode subsys=rendering
extern "C" void RSON_FreeNode_1404453C0(IAllocator* alloc, RsonNode* node)
{
    if (!node)
        return;
    RsonStrRelease(node->key);
    alloc->Free(alloc, node);
}

extern "C" void RSON_FormatValue_140444FE0(RsonValue* val, int depth);

// Formats up to 6 key/value pairs of an RSON object into the TLS scratch buffer, appending "..." if truncated.
// @decomp va=0x140444f50 symbol=RSON_FormatObject_140444F50 status=cleaned name=RSON_FormatObject subsys=rendering
extern "C" void RSON_FormatObject_140444F50(RsonNode* node, int depth)
{
    TLS_FormatAppend_140437D00("{");
    int count = 0;
    while (node && count < 6)
    {
        if (count > 0)
            TLS_FormatAppend_140437D00(", ");
        TLS_FormatAppend_140437D00("%s = ", node->key);
        RSON_FormatValue_140444FE0(&node->val, depth + 1);
        node = node->next;
        ++count;
    }
    if (node)
        TLS_FormatAppend_140437D00(", ...");
    TLS_FormatAppend_140437D00("}");
}

extern "C" void RSON_FreeValue_140444890(RsonValue* val, IAllocator* alloc);

// Reverses an RSON linked list in place and frees each node's value, key string, and storage.
// @decomp va=0x1404447e0 symbol=RSON_FreeNodeList_1404447E0 status=cleaned name=RSON_FreeNodeList subsys=rendering
extern "C" void RSON_FreeNodeList_1404447E0(RsonNode** head, IAllocator* alloc)
{
    RsonNode* cur = *head;
    if (!cur)
        return;

    RsonNode* rev = nullptr;
    do
    {
        RsonNode* next = cur->next;
        cur->next = rev;
        rev = cur;
        cur = next;
    } while (cur);

    while (rev)
    {
        RsonNode* node = rev;
        rev = rev->next;
        RSON_FreeValue_140444890(&node->val, alloc);
        RsonStrRelease(node->key);
        alloc->Free(alloc, node);
    }
    *head = nullptr;
}

// Formats a named 64-bit integer for diagnostic dumping, selecting decimal, decimal+hex, or hex-only by magnitude.
// @decomp va=0x140447dc0 symbol=DumpInt_140447DC0 status=cleaned name=DumpInt subsys=rendering
extern "C" void DumpInt_140447DC0(void* ctx, const char* name, s64 val)
{
    s64 absVal = val < 0 ? -val : val;
    if (absVal < 0xf4240)
    {
        if (static_cast<int>(val) >= -128 && static_cast<u32>(val) <= 255u)
            DumpFmt_14043BC70(ctx, "\t%s = %-10i\n", name, static_cast<int>(val));
        else
            DumpFmt_14043BC70(ctx, "\t%s = %-6i // 0x%08X\n", name, static_cast<int>(val), static_cast<int>(val));
    }
    else if (static_cast<u64>(val) <= 0xFFFFFFFFull)
    {
        DumpFmt_14043BC70(ctx, "\t%s = 0x%08X\n", name, static_cast<u32>(val));
    }
    else
    {
        DumpFmt_14043BC70(ctx, "\t%s = 0x%016llX\n", name, static_cast<u64>(val));
    }
}

} // namespace RsonTreeUtils
