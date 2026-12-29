// Network: loads Huffman coding tables from net_prophuff.dat.
#include <malloc.h>
#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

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
struct Node { u64 weight; Node* left; Node* right; };
struct Frequency { unsigned index; u64 weight; };

extern "C" {
extern Node* g_Root_14C198A80;
extern void* g_Codes_14C198A88;
extern FileSystem* g_FS_14D40B390;
void DestroyTree_140350A20(Node*);
Node* BuildTree_140350610(Frequency*);
}

static FORCEINLINE void Release(void* memory)
{
    Memory()->Free(memory);
}
}

// @decomp va=0x140350a70 symbol=LoadPropHuffman_140350A70 status=cleaned name=LoadPropHuffman subsys=network
extern "C" DECOMP_NOINLINE void LoadPropHuffman_140350A70()
{
    u64 counts[2048] = {};
    Node* root = g_Root_14C198A80;
    if (root)
    {
        if (root->left)
        {
            DestroyTree_140350A20(root->left);
            DestroyTree_140350A20(root->right);
        }
        Release(root);
    }
    if (g_Codes_14C198A88)
        Release(g_Codes_14C198A88);

    Buffer buffer;
    buffer.data = nullptr;
    buffer.capacity = 0;
    buffer.grow = 0;
    buffer.flags = 8;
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
    if (fs->table->Read(fs, "net_prophuff.dat", nullptr, &buffer, 0, 0, nullptr))
    {
        if (buffer.maxPut - buffer.get >= sizeof(counts))
            memcpy(counts, buffer.data, sizeof(counts));
        auto* freq = static_cast<Frequency*>(_alloca(sizeof(Frequency) * 2048));
        auto* item = freq;
        for (unsigned i = 0; i < 2048; i += 8)
        {
            // The third weight anchors each batch of eight symbols.
            const auto* source = counts + i + 2;
            item[0].index = i;
            item[0].weight = source[-2];
            item[1].index = i + 1;
            item[1].weight = source[-1];
            item[2].index = i + 2;
            item[2].weight = source[0];
            item[3].index = i + 3;
            item[3].weight = source[1];
            item[4].index = i + 4;
            item[4].weight = source[2];
            item[5].index = i + 5;
            item[5].weight = source[3];
            item[6].index = i + 6;
            item[6].weight = source[4];
            item[7].index = i + 7;
            item[7].weight = source[5];
            item += 8;
        }
        g_Root_14C198A80 = BuildTree_140350610(freq);
    }
    if (buffer.grow >= 0 && buffer.data)
        Memory()->Free(buffer.data);
}


