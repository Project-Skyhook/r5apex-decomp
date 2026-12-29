#include "tier0/platform.h"
#include <intrin.h>

namespace W8AnimationD
{

struct EntityEntry
{
    void* ptr;              // +0x00
    u32 serial;             // +0x08
    u8 pad0C[0x14];
};
static_assert(sizeof(EntityEntry) == 0x20, "EntityEntry size");

extern "C" EntityEntry g_EntityList_141f33f58[];

static FORCEINLINE void* ResolveEnt(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    EntityEntry* e = &g_EntityList_141f33f58[static_cast<u16>(h)];
    if (e->serial != (h >> 16))
        return nullptr;
    return e->ptr;
}

// --- 0x1407f12f0, 0x1407f15d0, 0x1407f1760 ---
struct DirtyOwner
{
    u8 pad00[0x08];
    u32 handle08;           // +0x08
    u8 pad0C[0x2C];
    u32 flag38;             // +0x38
    u8 pad3C[0x1C];
    u32 bits58;             // +0x58
    u8 pad5C[0x6E5];
    u8 b741;                // +0x741
    u16 idx742;             // +0x742
};

struct DirtyNode
{
    u8 pad00[0x08];
    DirtyOwner* owner;      // +0x08
    u8 pad10[0x26];
    char queued36;          // +0x36
    u8 dirty37;             // +0x37
    u8 blocked38;           // +0x38
    u8 pad39;
    s16 slot3A;             // +0x3A
    u8 pad3C[0x04];
    u16 mask40;             // +0x40
};

extern "C" u8 g_DirtyBase_1422ea3e0[];
extern "C" short g_DirtyMask_142302a10;
extern "C" int g_DirtyExtraCount_142302a14;
extern "C" long g_DirtyCount_142302a18;
extern "C" u16 g_DirtyMasks_1422fa7e0[];
extern "C" u32 g_DirtyHandles_1422ea3e0[];
extern "C" u32 g_FlagTable_1424352b64[];
extern "C" long g_FlagCount_16447abe8;
extern "C" u16 g_FlagList_164476be8[];

// --- 0x1407ce580 ---
struct HandleList15
{
    u8 pad00[0x08];
    u32 listA[9];           // +0x08..+0x28
    u32 listB[6];           // +0x2C..+0x40
};

// --- 0x1407d6f10 ---
struct NameEntry30
{
    u8 pad00[0x18];
    const char* name;       // +0x18
    u8 pad20[0x10];
};
static_assert(sizeof(NameEntry30) == 0x30, "NameEntry30 size");

struct NameTable
{
    u8 pad00[0x788];
    NameEntry30* entries;   // +0x788
    u8 pad790[0x10];
    int count;              // +0x7A0
};

// --- 0x1407d06c0, 0x1407cf1d0 ---
struct HandleList3
{
    u8 pad00[0x44];
    u32 handles[3];         // +0x44..+0x4C
};

struct EntBox
{
    u8 pad00[0x08];
    u32 handle;             // +0x08
};

// --- 0x1407c0f60 ---
struct SlotOwner
{
    u8 pad00[0xA8];
    s16 curA8;              // +0xA8
    u8 padAA[0xE3E];
    u8 disabledEE8;         // +0xEE8
    u8 padEE9[0x5B3];
    int arr149C[9];         // +0x149C
    int arr14C0[9];         // +0x14C0
};

struct SlotItem
{
    u8 pad00[0x08];
    SlotOwner* owner;       // +0x08
    int idx;                // +0x10
    u32 pad14;
};
static_assert(sizeof(SlotItem) == 0x18, "SlotItem size");

struct SlotContainer
{
    SlotItem items[1];      // indexed at idx + 0xCB
};

extern "C" void NotifySlot_1407d7e40(SlotOwner* owner, int code);

// --- 0x1407d8850 ---
struct ParentNode
{
    u8 pad00[0x118];
    u32 parent;             // +0x118
};

} // namespace W8AnimationD
using namespace W8AnimationD;

// Returns true if target matches any resolved entity handle in listA[9] or listB[6].
// @decomp va=0x1407ce580 symbol=HasEntityInLists_7ce580 status=cleaned name=HasEntityInHandleLists subsys=animation
extern "C" DECOMP_NOINLINE bool HasEntityInLists_7ce580(HandleList15* self, void* target)
{
    if (!target)
        return false;

    for (int i = 0; i < 9; ++i)
    {
        void* e = (static_cast<u32>(i) < 9u) ? ResolveEnt(self->listA[i]) : nullptr;
        if (target == e)
            return true;
    }
    for (int i = 0; i < 6; ++i)
    {
        void* e = (static_cast<u32>(i) < 6u) ? ResolveEnt(self->listB[i]) : nullptr;
        if (target == e)
            return true;
    }
    return false;
}

// Linear search over NameTable entries comparing up to 32 bytes; returns index or -1.
// @decomp va=0x1407d6f10 symbol=FindNameIndex_7d6f10 status=cleaned name=FindNameIndex32 subsys=animation
extern "C" DECOMP_NOINLINE int FindNameIndex_7d6f10(NameTable* self, const char* target)
{
    int count = self->count;
    for (int i = 0; i < count; ++i)
    {
        const char* name = self->entries[i].name;
        s64 rem = 32;
        const char* p = target;
        bool eq = true;
        while (rem > 0)
        {
            u8 c1 = static_cast<u8>(name[p - target]);
            --rem;
            if (c1 != static_cast<u8>(*p))
            {
                eq = false;
                break;
            }
            if (c1 == 0)
                break;
            ++p;
        }
        if (eq)
            return i;
    }
    return -1;
}

