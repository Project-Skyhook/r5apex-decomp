#include "tier0/index_bits.h"
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Entry
{
    u16 name;
    u16 reserved;
    u32 size;
    void* data;
    u8 pad[0x20];
};

struct Node
{
    int left, right, parent, tag;
    Entry entry;
};
struct Tree
{
    bool (*less)(const Entry*, const Entry*);
    Node* nodes;
    u64 capacity;
    s64 grow;
    int root, count, freeHead, last;
};
extern "C" Node* TreeLinks_140392C90(Tree*, int);

struct Zip
{
    byte reserved[12];
    u32 alignment;
    u8 pad10;
    bool legacy;
    byte pad12[6];
    Tree entries;
    byte pad48[0x58];
    bool compressed;
};

extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" int NextInorder_1403929E0(Tree*, int);
extern "C" void EnsureSymbols_14047FDC0();
extern "C" void* g_SymbolTable_14D40E7D0;
extern "C" const char* NameForSymbol_14033D690(void*, u16*);
}

// @decomp va=0x140392320 symbol=Zip_GetNext_140392320 status=cleaned name=CZip::vfunc_6 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int Zip_GetNext_140392320(Zip* zip, int index, char* name, int capacity, u32* __restrict size)
{
    if (index == -1)
    {
        index = zip->entries.root;
        while (TreeLinks_140392C90(&zip->entries, index)->left != -1)
            index = TreeLinks_140392C90(&zip->entries, index)->left;
    }
    else
        index = NextInorder_1403929E0(&zip->entries, index);
    index = static_cast<int>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<unsigned>(index))));
    if (index == -1)
        return -1;
    {
        Entry& entry = zip->entries.nodes[index].entry;
        u16 symbol = entry.name;
        EnsureSymbols_14047FDC0();
        const char* text = NameForSymbol_14033D690(g_SymbolTable_14D40E7D0, &symbol);
        strncpy(name, text, capacity);
        if (capacity > 0)
            name[capacity - 1] = 0;
        *size = entry.size;
    }
    return index;
}

// @decomp va=0x140392400 symbol=Zip_GetSize_140392400 status=cleaned name=CZip::GetSize subsys=files_and_rpak
extern "C" DECOMP_NOINLINE u32 Zip_GetSize_140392400(Zip* zip)
{
    u32 bytes = 0;
    u32 directory = 0;
    int index = zip->entries.root;
    while (TreeLinks_140392C90(&zip->entries, index)->left != -1)
        index = TreeLinks_140392C90(&zip->entries, index)->left;
    while (index != -1)
    {
        Entry& entry = zip->entries.nodes[index].entry;
        if (entry.size)
        {
            u16 symbol = entry.name;
            EnsureSymbols_14047FDC0();
            bytes += 30 + strlen(NameForSymbol_14033D690(g_SymbolTable_14D40E7D0, &symbol));
            symbol = entry.name;
            EnsureSymbols_14047FDC0();
            directory += 46 + strlen(NameForSymbol_14033D690(g_SymbolTable_14D40E7D0, &symbol));
            if (zip->alignment)
            {
                u32 aligned = (bytes + zip->alignment) & -zip->alignment;
                directory += aligned - bytes;
                bytes = aligned;
            }
            bytes += entry.size;
        }
        index = NextInorder_1403929E0(&zip->entries, index);
    }

    bytes += directory;
    char comment[32] = {};
    int version = zip->legacy ? '1' : zip->compressed ? '3' : '2';
    Format_14047CBE0(comment, sizeof(comment), "XZP%c %d", version, zip->alignment);
    return IndexOps::ThroughSimd(bytes) + sizeof(comment) + 22;
}
